#pragma once

#include <cstddef>
#include <surrealgpu/vulkanobjects.h>
#include "Math/mat.h"
#include "Render/ShadowSettings.h"

class VulkanRenderDevice;

struct SceneVertex
{
	uint32_t Flags;
	vec3 Position;
	vec2 TexCoord;
	vec2 TexCoord2;
	vec2 TexCoord3;
	vec2 TexCoord4;
	vec4 Color;
	ivec4 TextureBinds;
	vec3 Normal;
};

// std430: explicit vec4 lanes keep the host and shader layouts identical.
struct MeshLightPacket
{
	vec4 AmbientScale;
	ivec4 Meta;
	struct { vec4 PositionRadius; vec4 Color; } Lights[8];
    vec4 SurfaceOrigin, SurfaceU, SurfaceV; // xyz mapping; w lanes hold surface normal
    vec4 Material; // specular strength, exponent, metal response, physical-lighting toggle
    ivec4 MaterialMaps; // normal/roughness descriptor, enabled
    vec4 ViewCamera;
    vec4 SurfaceTangent; // xyz geometric texture tangent, w conservative contact mask
    vec4 SurfaceBitangent; // xyz geometric texture bitangent, w basis valid
    vec4 Environment[6]; // directional radiance; first w enables the probe
};
static_assert(sizeof(MeshLightPacket) == 512, "Mesh light buffer layout");

// Only mat4/vec4 members: identical std140 uniform and std430 storage layouts.
struct ShadowLightingPacket
{
    struct { mat4 WorldToShadow; vec4 LightPosition; } Shadows[RuneShadows::Capacity];
    vec4 CameraPosition; // w: remastered mode
    mat4 WaterWorldToClip;
    vec4 WaterParameters; // time, plane height, valid reflection, reserved
    vec4 ContactCenters[8]; // xyz ground hit, w inverse squared footprint radius
    vec4 ContactPlanes[8]; // xyz ground normal, w strength (zero disables)
    vec4 WaterRipples[8]; // xy world origin, z birth time, w strength (zero disables)
    vec4 DynamicLightPosRadius[16]; // xyz world pos, w inverse squared radius
    vec4 DynamicLightColor[16]; // rgb linear color, w unused
    vec4 DynamicLightMeta; // x = active dynamic light count (0..16)
};
static_assert(sizeof(ShadowLightingPacket) == 80*RuneShadows::Capacity+1008, "Shadow uniform layout");
static_assert(offsetof(ShadowLightingPacket, CameraPosition) == 80*RuneShadows::Capacity, "Shadow camera offset");
static_assert(offsetof(ShadowLightingPacket, WaterWorldToClip) == 80*RuneShadows::Capacity+16, "Water transform offset");
static_assert(offsetof(ShadowLightingPacket, WaterParameters) == 80*RuneShadows::Capacity+80, "Water parameters offset");
static_assert(offsetof(ShadowLightingPacket, ContactCenters) == 80*RuneShadows::Capacity+96, "Contact centers offset");
static_assert(offsetof(ShadowLightingPacket, ContactPlanes) == 80*RuneShadows::Capacity+224, "Contact planes offset");
static_assert(offsetof(ShadowLightingPacket, WaterRipples) == 80*RuneShadows::Capacity+352, "Water ripples offset");
static_assert(offsetof(ShadowLightingPacket, DynamicLightPosRadius) == 80*RuneShadows::Capacity+480, "Dynamic light pos offset");
static_assert(offsetof(ShadowLightingPacket, DynamicLightColor) == 80*RuneShadows::Capacity+736, "Dynamic light color offset");
static_assert(offsetof(ShadowLightingPacket, DynamicLightMeta) == 80*RuneShadows::Capacity+992, "Dynamic light meta offset");

struct ScenePushConstants
{
	mat4 objectToProjection;
	mat4 objectToView;
	vec4 nearClip;
	uint32_t hitIndex;
	uint32_t padding1, padding2, padding3;
};

struct PresentPushConstants
{
	float Contrast;
	float Saturation;
	float Brightness;
	float HdrScale;
	vec4 GammaCorrection;
	vec4 TextureRow0 = vec4(1, 0, 0, 0);
	vec4 TextureRow1 = vec4(0, 1, 0, 0);
	vec4 SourceSize;
	int Upscale = 0;
	float AdaptiveSharpness = 0.0f;
	float ShadowLift = 0.0f;
	float AmbientOcclusion = 0.0f;
	int AmbientSamples = 0;
	float TaaBlend = 0.0f;
	float SmaaStrength = 0.0f;
	int HalfResAo = 0;
    alignas(16) vec4 Underwater = vec4(0.0f); // time, blend, aces, godrays

};

static_assert(offsetof(PresentPushConstants, Underwater)==112 && sizeof(PresentPushConstants)==128, "Present push layout must fit Vulkan's minimum limit");

struct PresentEffectsUBO
{
	mat4 ReprojectMatrix;
	mat4 InvViewProj;
	mat4 ViewProj;
	vec4 CameraPosAndTime;
	vec4 EffectStrengths; // x=volumetricFog, y=ssgi, z=ssr, w=rayQuerySupported
	vec4 LightPosRadius[8]; // xyz=world pos, w=invRadiusSq (0=unused)
	vec4 LightColorStr[8];  // rgb=color, w=intensity
	vec4 SunDirColor;       // xyz=sun dir, w=outdoor sun shaft strength
	vec4 JitterAndMeta;     // xy=jitterUV, z=movingActorCount, w=historyValid
	vec4 ActorBox[16];      // minU, minV, maxU, maxV
	vec4 ActorVelDepth[16]; // velU (prevU-currU), velV (prevV-currV), linearDepthMin, linearDepthMax
};
static_assert(sizeof(PresentEffectsUBO) == 1024, "PresentEffectsUBO std140 layout");

struct BloomPushConstants
{
	float SampleWeights[8];
	float Intensity = 1.0f;
	float Threshold = 1.0f;
};

class ShaderManager
{
public:
	ShaderManager(VulkanRenderDevice* renderer);
	~ShaderManager();

	struct SceneShaders
	{
		std::vector<uint32_t> VertexShader;
		std::vector<uint32_t> FragmentShader;
		std::vector<uint32_t> FragmentShaderAlphaTest;
        std::vector<uint32_t> FragmentShaderCoverage;
	} Scene, SceneNoHit, Water, WaterNoHit, CrestSurface, CrestSurfaceNoHit;
    std::vector<uint32_t> ShadowVertex, ShadowFragment;

	struct
	{
		std::vector<uint32_t> VertexShader;
		std::vector<uint32_t> FragmentPresentShader[48];
		std::vector<uint32_t> FragmentSsaoShader[2];
		std::vector<uint32_t> FragmentSgsr2Shader[2];
	} Postprocess;

	struct
	{
		std::vector<uint32_t> Extract;
		std::vector<uint32_t> Combine;
		std::vector<uint32_t> BlurVertical;
		std::vector<uint32_t> BlurHorizontal;
	} Bloom;

	static std::string LoadShaderCode(const std::string& filename, const std::string& defines = {});

private:
	VulkanRenderDevice* renderer = nullptr;
};
