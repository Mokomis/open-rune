#pragma once

#include "RenderDevice/RenderDevice.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"
#include "CommandBufferManager.h"
#include "BufferManager.h"
#include "Render/VisibleRuneClash.h"
#include "DescriptorSetManager.h"
#include "FramebufferManager.h"
#include "RenderPassManager.h"
#include "SamplerManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "UploadManager.h"
#include "Math/vec.h"
#include "Math/mat.h"

class CachedTexture;

class CrestWater;
class HexagonNpuUpscaler;

class VulkanRenderDevice : public RenderDevice
{
    friend class DescriptorSetManager;
public:
    VkFormat SceneColorFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
	VulkanRenderDevice(Widget* viewport);
	~VulkanRenderDevice();

	void Flush(bool AllowPrecache) override;
	bool Exec(std::string Cmd, OutputDevice& Ar) override;
	void Lock(vec4 FlashScale, vec4 FlashFog, vec4 ScreenClear, uint8_t* HitData, int* HitSize) override;
	void Unlock(bool Blit) override;
	void DrawComplexSurface(SceneNode* Frame, SurfaceInfo& Surface, SurfaceFacet& Facet) override;
	bool UsesPixelMeshLighting() const override { return (WorldFeatures & 256) != 0; }
	void SetLightingCamera(const vec3& camera) override { Buffers->ShadowLighting->CameraPosition = vec4(camera, (WorldFeatures & 512) ? 1.0f : 0.0f); }
    void SetContactShadow(int slot, const vec4& centerRadius, const vec4& normalStrength) override {
        if(slot<0 || slot>=8) return;
        Buffers->ShadowLighting->ContactCenters[slot]=centerRadius;
        Buffers->ShadowLighting->ContactPlanes[slot]=normalStrength;
    }
    bool BeginLightShadow(SceneNode*, const vec3&, const vec3&, float, int slot = 0) override;
    void EndLightShadow(bool more = false) override;
    void SetLightShadowStrength(int slot,float strength) override {
        if(slot>=0 && slot<RuneShadows::Capacity)Buffers->ShadowLighting->Shadows[slot].LightPosition.w=std::clamp(strength,0.f,1.f);
    }
    void KeepLightShadow(int slot, const mat4& worldToShadow, const vec3& light, const vec3& camera, float strength) override {
        if (!(WorldFeatures & 512) || slot < 0 || slot >= RuneShadows::Capacity) return;
        Buffers->ShadowLighting->Shadows[slot].WorldToShadow = worldToShadow;
        Buffers->ShadowLighting->Shadows[slot].LightPosition = vec4(light, std::clamp(strength, 0.f, 1.f));
        Buffers->ShadowLighting->CameraPosition = vec4(camera, 1.0f);
    }
    bool DrawStaticBspShadowNodes(UModel* model, const uint32_t* nodeIndices, size_t count) override;
    bool IsShadowPass() const override { return DrawingShadow; }
    void PrepareApproximateWater(float, float) override;
    bool UsesModernWater() const override;
    void PrepareModernWater(float, float, const vec4&, const vec4&, const vec4&) override;
    void SetWaterRipple(int slot, const vec4& ripple) override {
        if(slot<0 || slot>=8) return;
        Buffers->ShadowLighting->WaterRipples[slot]=ripple;
    }
    void SetWaterView(bool submerged, float time) override { WaterSubmerged=submerged; WaterViewTime=time; }
    void SetWaterMainView(const mat4& view) override { WaterViewToWorld=mat3::inverse(mat3(view)); }
    mat3 WaterViewToWorld=mat3(mat4::identity());
    void PrepareWaterSky(TextureInfo*) override;
    bool UsesCrestWater() const override {return Crest!=nullptr && UsesModernWater();}
    void CaptureCrestBackground() override;
    std::unique_ptr<CrestWater> Crest;
    bool WaterSubmerged=false;
    bool TaaHistoryValid=false;
    ShadowLightingPacket CpuShadowLighting{};
    MeshLightPacket LastMeshLightPacket{};
    int LastMeshLightIndex=-1;
    RuneClashPresentation::FlashLight ActiveFlashLights[2]{};
    int ActiveFlashLightCount=0;
    std::unordered_map<uint64_t, std::array<vec4, 6>> StaticSurfaceEnvCache;
    float WaterViewTime=0;
    bool ReuseWaterReflection(float, float, const vec3&) override;
    void InvalidateWaterReflection() override { CachedWaterValid=false; }
    bool BeginWaterReflection(SceneNode*, float, float) override;
    void EndWaterReflection() override;
    bool IsWaterReflection() const override { return WaterReflectionActive; }
    static constexpr int WaterSize = 512;
    std::unique_ptr<VulkanImage> WaterImage;
    std::unique_ptr<VulkanImageView> WaterView;
    static constexpr int ShadowSize = RuneShadows::TileSize;
    std::unique_ptr<VulkanImage> ShadowImage;
    std::unique_ptr<VulkanImageView> ShadowView;
    std::unique_ptr<VulkanSampler> ShadowSampler;
    bool UniformShadowData = false;
    void DrawGouraudPolygon(SceneNode* Frame, TextureInfo& Info, const GouraudVertex* Pts, int NumPts, uint32_t PolyFlags) override;
	void DrawGouraudTriangles(SceneNode* Frame, TextureInfo& Info, const GouraudVertex* Pts, int NumVerts, uint32_t PolyFlags) override;
	void DrawTile(SceneNode* Frame, TextureInfo& Info, float X, float Y, float XL, float YL, float U, float V, float UL, float VL, float Z, vec4 Color, vec4 Fog, uint32_t PolyFlags) override;
	void Draw3DLine(SceneNode* Frame, vec4 Color, uint32_t LineFlags, vec3 OrigP, vec3 OrigQ) override;
	void Draw2DLine(SceneNode* Frame, vec4 Color, uint32_t LineFlags, vec3 P1, vec3 P2) override;
	void Draw2DPoint(SceneNode* Frame, vec4 Color, uint32_t LineFlags, float X1, float Y1, float X2, float Y2, float Z) override;
	void ClearZ() override;
	void PushHit(const uint8_t* Data, int Count) override;
	void PopHit(int Count, bool bForce) override;
	void ReadPixels(TextureColor* Pixels) override;
	void EndFlash() override;
	void SetSceneNode(SceneNode* Frame) override;
	void PrecacheTexture(TextureInfo& Info, uint32_t PolyFlags) override;

	void SetHitLocation();

	bool SupportsTextureFormat(TextureFormat Format) override;
	void UpdateTextureRect(TextureInfo& Info, int U, int V, int UL, int VL) override;

	std::shared_ptr<VulkanDevice> Device;

	std::unique_ptr<CommandBufferManager> Commands;

	std::unique_ptr<SamplerManager> Samplers;
	std::unique_ptr<TextureManager> Textures;
	std::unique_ptr<BufferManager> Buffers;
	std::unique_ptr<ShaderManager> Shaders;
	std::unique_ptr<UploadManager> Uploads;

	std::unique_ptr<DescriptorSetManager> DescriptorSets;
	std::unique_ptr<RenderPassManager> RenderPasses;
	std::unique_ptr<FramebufferManager> Framebuffers;
	std::unique_ptr<HexagonNpuUpscaler> HexagonNpu;
	int NpuFrameIndex = 0;

	int VkDeviceIndex = 0;
	bool SupportsBindless = true;
	bool PreferMailbox = false;
	bool OmitsHitOutput() const { return OmitHitThisFrame || WaterReflectionActive; }
	int SceneStoreMode = 0;
	bool InPassResolveEnabled() const { return InPassResolve; }
	bool OmitUnusedHitEnabled() const { return OmitUnusedHit; }
	bool UsesInPassResolve() const { return InPassResolve && Textures->Scene && Textures->Scene->SceneSamples != VK_SAMPLE_COUNT_1_BIT; }

	void RunBloomPass();
	void BloomStep(VulkanCommandBuffer* cmdbuffer, VulkanPipeline* pipeline, VulkanDescriptorSet* input, VulkanFramebuffer* output, int width, int height, const BloomPushConstants &pushconstants);
	static float ComputeBlurGaussian(float n, float theta);
	static void ComputeBlurSamples(int sampleCount, float blurAmount, float* sampleWeights);

	void DrawPresentTexture(int width, int height);
	PresentPushConstants GetPresentPushConstants();
	void SetTaaViewProj(const mat4& currVP, const vec2& jitterUV = vec2(0.0f)) override;
	void SetOutdoorSkyVisible(bool visible) override { OutdoorSkyVisible = visible; }
	mat4 TaaPrevViewProj = mat4::identity();
	mat4 TaaCurrViewProj = mat4::identity();
	mat4 TaaInvViewProj = mat4::identity();
	mat4 TaaReproject = mat4::identity();
	vec2 TaaJitterUV = vec2(0.0f);
	int SgsrPingPong = 0;
	std::unordered_map<UActor*, vec3> PrevActorPos;
	bool OutdoorSkyVisible = false;
	bool RayQuerySupported = false;

	struct
	{
		int ComplexSurfaces = 0;
		int GouraudPolygons = 0;
		int Tiles = 0;
		int DrawCalls = 0;
		int Uploads = 0;
		int RectUploads = 0;
	} Stats;

	int GetSettingsMultisample()
	{
		switch (AntialiasMode)
		{
		default:
		case 0: return 0;
		case 1: return 2;
		case 2: return 4;
		}
	}

private:
	std::unordered_map<uint64_t, vec4> MaterialCache;
    vec4 GetMaterialResponse(TextureInfo*);
    vec3 CurrentLightingCamera;
    void CreateWaterImage();
    void CreateWaterTargets();
    void BeginWaterPass(bool continuation);
    bool WaterReflectionActive=false, WaterInitialized=false;
    bool StableCrestSurface = false;
    bool CachedWaterValid=false;
    int CachedWaterFeatures=0;
    float CachedWaterTime=0, CachedWaterHeight=0;
    mat4 CachedWaterProjection;
    vec3 CachedWaterCamera;
    uint64_t WaterRenderCount=0,WaterReuseCount=0;
    VkSampleCountFlagBits WaterSamples=VK_SAMPLE_COUNT_1_BIT;
    std::unique_ptr<VulkanImage> WaterColor,WaterDepth,WaterHit;
    std::unique_ptr<VulkanImageView> WaterColorView,WaterDepthView,WaterHitView;
    std::unique_ptr<VulkanFramebuffer> WaterFramebuffer;
    void CreateShadowImage();
    void CreateShadowPass();
    void StartScenePass();
	void BeginSceneSegment(bool continuation);
	void BeginSceneRenderPass(VulkanCommandBuffer* commands, VulkanRenderPass* pass, VkSubpassContents contents);
	void EndSceneSegment(bool final = false);
	void BindSceneBuffers(VulkanCommandBuffer* commands);
	std::unique_ptr<VulkanCommandBuffer> RecordedScene;
	int AmbientOcclusionMode() const { return IsOrtho ? 0 : (WorldFeatures >> 14) & 3; }
	int SceneStoreOverride = -1;
	bool QualifiedSceneStores = false;
	bool SceneContinuation = false;
	bool ProfileSceneStores = false;
	uint64_t RecordedSceneSegments = 0;
	uint64_t DiscardedSceneColor = 0;
	uint64_t DiscardedSceneDepth = 0;
	bool ScenePassDeferred = false;
	bool ScenePassActive = false;
    vec4 DeferredScreenClear;
    void ResumeScenePass();
    void BeginShadowPass(bool continuation);
    void DrawShadowPolygon(TextureInfo&, const GouraudVertex*, int, uint32_t);
    bool DrawingShadow = false, ShadowInitialized = false, ShadowAtlasCleared = false, BetweenShadows = false;
    bool GroupShadowPasses = false;
    bool CullShadowReceivers = true;
    int ShadowSlot = 0;
    std::unique_ptr<VulkanRenderPass> ShadowPass, ShadowPassContinue;
    std::unique_ptr<VulkanFramebuffer> ShadowFramebuffer;
    PipelineState ShadowPipeline;
    struct StaticBspShadowRange { uint32_t baseVertex = 0; uint32_t vertexCount = 0; };
    struct StaticBspShadowState {
        UModel* model = nullptr;
        size_t nodeCount = 0;
        std::unique_ptr<VulkanBuffer> vertexBuffer;
        std::vector<StaticBspShadowRange> ranges;
    } StaticBspShadow;
    struct StaticBspSurfaceEntry {
        uint32_t vertexCount = 0;
        uint64_t geomHash = 0;
        vec3 boundsMin = vec3(0.0f);
        vec3 boundsMax = vec3(0.0f);
        vec3 tangent = vec3(0.0f);
        vec3 bitangent = vec3(0.0f);
        bool hasTangent = false;
        std::vector<vec3> worldPts;
        std::vector<vec2> texCoord;
        std::vector<vec2> texCoord2;
        std::vector<vec2> texCoord3;
        std::vector<vec2> texCoord4;
    };
    std::unordered_map<uint64_t, StaticBspSurfaceEntry> StaticBspSurfaceCache;
    void RenderHalfResSsao(const PresentPushConstants& pushconstants);
    void ClearTextureCache();
	void RunValidationProbe();
    void RunModernWaterProbe();
    void RunMaterialLightingProbe();
	void RunShadowBudgetProbe();
	void PrepareResolveTarget(VulkanCommandBuffer* commands, bool continuation);
	bool InPassResolve = false;
	bool OmitUnusedHit = false;
	bool OmitHitThisFrame = false;
	bool DiscardUnusedHit = false;
	bool DiscardHitThisFrame = false;
	void BlitSceneToPostprocess();

	struct VertexReserveInfo
	{
		SceneVertex* vptr;
		uint32_t* iptr;
		uint32_t vpos;
	};

	VertexReserveInfo ReserveVertices(size_t vcount, size_t icount)
	{
		// If buffers are full, flush and wait for room.
		if (SceneVertexPos + vcount > (size_t)BufferManager::SceneVertexBufferSize || SceneIndexPos + icount > (size_t)BufferManager::SceneIndexBufferSize)
		{
			// If the request is larger than our buffers we can't draw this.
			if (vcount > (size_t)BufferManager::SceneVertexBufferSize || icount > (size_t)BufferManager::SceneIndexBufferSize)
				return { nullptr, nullptr, 0 };

			FlushDrawBatchAndWait();
		}

		return { Buffers->SceneVertices + SceneVertexPos, Buffers->SceneIndexes + SceneIndexPos, (uint32_t)SceneVertexPos };
	}

	void FlushDrawBatchAndWait();

	void UseVertices(size_t vcount, size_t icount)
	{
		SceneVertexPos += vcount;
		SceneIndexPos += icount;
	}

	VkViewport viewportdesc = {};

	bool UsePrecache = true;
	vec4 FlashScale;
	vec4 FlashFog;
	SceneNode* CurrentFrame = nullptr;
	float Aspect = 0.0f;
	float RProjZ = 0.0f;
	float RFX2 = 0.0f;
	float RFY2 = 0.0f;

	bool IsLocked = false;
	bool OverlapFrames = false;
	std::unique_ptr<BufferManager> AlternateBuffers;

	void SetPipeline(PipelineState* pipeline);
	void SetTextureSet(VulkanDescriptorSet* set);
	ivec4 GetTextureIndexes(uint32_t PolyFlags, CachedTexture* tex, bool clamp = false);
	ivec4 GetTextureIndexes(uint32_t PolyFlags, CachedTexture* tex, CachedTexture* lightmap, CachedTexture* macrotex, CachedTexture* detailtex, int clampBase = 0, CachedTexture* shadow0 = nullptr, CachedTexture* shadow1 = nullptr, bool detailClamp = false);
	void DrawBatch(VulkanCommandBuffer* cmdbuffer);
	void SubmitFrame(bool present, int presentWidth, int presentHeight, bool presentFullscreen);

	vec4 ApplyInverseGamma(vec4 color);

	struct
	{
		size_t SceneIndexStart = 0;
		PipelineState* Pipeline = nullptr;
		VulkanDescriptorSet* TextureSet = nullptr;
		float BlendConstants[4] = {};
	} Batch;

	ScenePushConstants pushconstants = {};

	size_t SceneVertexPos = 0;
	size_t SceneIndexPos = 0;

	struct HitQuery
	{
		int Start = 0;
		int Count = 0;
	};

	uint8_t* HitData = nullptr;
	int* HitSize = nullptr;
	std::vector<uint8_t> HitQueryStack;
	std::vector<HitQuery> HitQueries;
	std::vector<uint8_t> HitBuffer;

	int ForceHitIndex = -1;
	HitQuery ForceHit;
};

inline void VulkanRenderDevice::SetPipeline(PipelineState* pipeline)
{
	if (pipeline != Batch.Pipeline)
	{
		DrawBatch(Commands->GetDrawCommands());
		Batch.Pipeline = pipeline;
	}
}

inline void VulkanRenderDevice::SetTextureSet(VulkanDescriptorSet* set)
{
	if (!SupportsBindless && set != Batch.TextureSet)
	{
		DrawBatch(Commands->GetDrawCommands());
		Batch.TextureSet = set;
	}
}

inline ivec4 VulkanRenderDevice::GetTextureIndexes(uint32_t PolyFlags, CachedTexture* tex, bool clamp)
{
	if (!SupportsBindless)
	{
		SetTextureSet(DescriptorSets->GetLegacyTextureSet(PolyFlags, tex, nullptr, nullptr, nullptr, clamp ? 1 : 0, nullptr, nullptr, false));
		return ivec4(0, 0, 0, 0);
	}
	return ivec4(DescriptorSets->GetTextureArrayIndex(PolyFlags, tex, clamp), 0, 0, 0);
}

inline ivec4 VulkanRenderDevice::GetTextureIndexes(uint32_t PolyFlags, CachedTexture* tex, CachedTexture* lightmap, CachedTexture* macrotex, CachedTexture* detailtex, int clampBase, CachedTexture* shadow0, CachedTexture* shadow1, bool detailClamp)
{
	if (DescriptorSets->IsTextureArrayFull())
	{
		FlushDrawBatchAndWait();
		Batch.TextureSet = nullptr;
		DescriptorSets->ClearCache();
		Textures->ClearAllBindlessIndexes();
	}

	if (!SupportsBindless)
	{
		SetTextureSet(DescriptorSets->GetLegacyTextureSet(PolyFlags, tex, lightmap, macrotex, detailtex, clampBase, shadow0, shadow1, detailClamp));
		return ivec4(0, 0, 0, 0);
	}

	ivec4 textureBinds;
	textureBinds.x = DescriptorSets->GetTextureArrayIndex(PolyFlags, tex, clampBase);
	textureBinds.y = DescriptorSets->GetTextureArrayIndex(0, macrotex);
	textureBinds.z = DescriptorSets->GetTextureArrayIndex(0, detailtex, detailtex && !macrotex);
	textureBinds.w = DescriptorSets->GetTextureArrayIndex(0, lightmap, true);
	return textureBinds;
}
