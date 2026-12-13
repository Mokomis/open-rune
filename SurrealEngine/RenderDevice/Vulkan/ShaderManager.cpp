
#include "Precomp.h"
#include "ShaderManager.h"
#include "FileResource.h"
#include "crest/CrestSampling.h"
#include "VulkanRenderDevice.h"
#include "ShaderOptimizationDefaults.h"
#include "Utils/CommandLine.h"
#include "Utils/Logger.h"
#include <surrealgpu/vulkanbuilders.h>

ShaderManager::ShaderManager(VulkanRenderDevice* renderer) : renderer(renderer)
{
	GLSLCompiler::Init();
    // Permit packed arithmetic for bounded lighting values. Geometry and shadow
    // coordinates remain high precision; the reference path supports A/B checks.
    bool fullPrecisionLighting=commandline->GetArgInt("","--render-full-precision-lighting",0)!=0;
    bool earlyDepth=commandline->GetArgInt("","--render-opaque-early-depth",1)!=0;
    bool cullLighting=commandline->GetArgInt("","--render-cull-lighting",1)!=0;
    bool heightFog=commandline->GetArgInt("","--render-height-fog",1)!=0;
    bool rimLighting=commandline->GetArgInt("","--render-rim-light",1)!=0;
    bool waterSSR=commandline->GetArgInt("","--render-ssr",1)!=0;
    bool fastShadows=commandline->GetArgInt("","--render-fast-shadows",UsesMobileFastShadows(*renderer->Device)?1:0)!=0;
    bool clipDistance=renderer->Device->EnabledFeatures.Features.shaderClipDistance != VK_FALSE && !commandline->HasArg("","--render-disable-clip-distance");
    LogMessage("RUNE_LIGHTING_CULL enabled="+std::to_string(cullLighting));
    LogMessage("RUNE_OPAQUE_EARLY_DEPTH enabled="+std::to_string(earlyDepth));
    LogMessage("RUNE_LIGHTING_PRECISION relaxed="+std::to_string(!fullPrecisionLighting));
    LogMessage("RUNE_FAST_SHADOWS enabled="+std::to_string(fastShadows));
    LogMessage("RUNE_SHADER_CLIP_DISTANCE enabled="+std::to_string(clipDistance));

	auto compileScene = [&](SceneShaders& shaders, bool noHit, bool water = false, bool crest = false)
	{
		std::string defines = renderer->SupportsBindless
			? "#extension GL_EXT_nonuniform_qualifier : enable\n"
			: "#define NO_BINDLESS\n";
		defines += fullPrecisionLighting ? "#define LIGHTP highp\n" : "#define LIGHTP mediump\n";
        if(cullLighting) defines += "#define CULL_LIGHTING\n";
        if(heightFog) defines += "#define HEIGHT_FOG\n";
        if(rimLighting) defines += "#define RIM_LIGHTING\n";
        if(waterSSR) defines += "#define WATER_SSR\n";
        if(fastShadows) defines += "#define MOBILE_FAST_SHADOWS\n";
        if(clipDistance) defines += "#define USE_CLIP_DISTANCE\n";
        if(renderer->UniformShadowData)defines+="#define UNIFORM_SHADOW_DATA\n";
        if(commandline->GetArgInt("","--render-shadow-receivers",1)!=0) defines += "#define SHADOW_RECEIVER_BOUNDS\n";
		if (noHit) defines += "#define NO_HIT_OUTPUT\n";
        if (water) defines += "#define WATER_SURFACE\n";
        if(water && crest) {
            defines+="#define CREST_WATER\n"+CrestSamplingGLSL();
            if(commandline->GetArgInt("","--crest-specialized",1)!=0)defines+="#define CREST_WATER_ONLY\n";
            if(commandline->HasArg("","--crest-debug-water"))defines+="#define CREST_WATER_DEBUG\n";
        }
		shaders.VertexShader = GLSLCompiler().Type(ShaderType::Vertex)
			.AddSource("shaders/Scene.vert", LoadShaderCode("shaders/Scene.vert", defines)).Compile(renderer->Device.get());
		shaders.FragmentShader = GLSLCompiler().Type(ShaderType::Fragment)
			.AddSource("shaders/Scene.frag", LoadShaderCode("shaders/Scene.frag", "#define CREST_FRAGMENT\n"+defines + (earlyDepth ? "#define NO_DISCARD\n" : ""))).Compile(renderer->Device.get());
		shaders.FragmentShaderCoverage = GLSLCompiler().Type(ShaderType::Fragment)
			.AddSource("shaders/Scene.frag", LoadShaderCode("shaders/Scene.frag", "#define CREST_FRAGMENT\n"+defines)).Compile(renderer->Device.get());
		shaders.FragmentShaderAlphaTest = GLSLCompiler().Type(ShaderType::Fragment)
			.AddSource("shaders/Scene.frag", LoadShaderCode("shaders/Scene.frag", "#define CREST_FRAGMENT\n"+defines + "#define ALPHATEST\n")).Compile(renderer->Device.get());
	};
	compileScene(Scene, false);
	compileScene(SceneNoHit, true);
    compileScene(Water, false, true);
    compileScene(WaterNoHit, true, true);
    if(renderer->Crest != nullptr) {
        compileScene(CrestSurface,false,true,true);
        compileScene(CrestSurfaceNoHit,true,true,true);
    }
    ShadowVertex = GLSLCompiler().Type(ShaderType::Vertex).AddSource("shaders/Shadow.vert", LoadShaderCode("shaders/Shadow.vert")).Compile(renderer->Device.get());
    ShadowFragment = GLSLCompiler().Type(ShaderType::Fragment).AddSource("shaders/Shadow.frag", LoadShaderCode("shaders/Shadow.frag", renderer->SupportsBindless ? "#extension GL_EXT_nonuniform_qualifier : enable\n" : "#define NO_BINDLESS\n")).Compile(renderer->Device.get());

	Postprocess.VertexShader = GLSLCompiler()
		.Type(ShaderType::Vertex)
		.AddSource("shaders/PPStep.vert", LoadShaderCode("shaders/PPStep.vert"))
		.Compile(renderer->Device.get());

	static const char* transferFunctions[2] = { nullptr, "HDR_MODE" };
	static const char* gammaModes[2] = { "GAMMA_MODE_D3D9", "GAMMA_MODE_XOPENGL" };
	static const char* colorModes[4] = { nullptr, "COLOR_CORRECT_MODE0", "COLOR_CORRECT_MODE1", "COLOR_CORRECT_MODE2" };
	for (int i = 0; i < 48; i++)
	{
		std::string defines;
		if (i >= 16) defines += "#define AMBIENT_OCCLUSION\n";
		if (i >= 32) defines += "#define DEPTH_MULTISAMPLED\n";
		if (transferFunctions[i & 1]) defines += std::string("#define ") + transferFunctions[i & 1] + "\r\n";
		if (gammaModes[(i >> 1) & 1]) defines += std::string("#define ") + gammaModes[(i >> 1) & 1] + "\r\n";
		if (colorModes[(i >> 2) & 3]) defines += std::string("#define ") + colorModes[(i >> 2) & 3] + "\r\n";

		Postprocess.FragmentPresentShader[i] = GLSLCompiler()
			.Type(ShaderType::Fragment)
			.AddSource("shaders/Present.frag", LoadShaderCode("shaders/Present.frag", defines))
			.Compile(renderer->Device.get());
	}

	Postprocess.FragmentSsaoShader[0] = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/Ssao.frag", LoadShaderCode("shaders/Ssao.frag"))
		.Compile(renderer->Device.get());

	Postprocess.FragmentSsaoShader[1] = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/Ssao.frag", LoadShaderCode("shaders/Ssao.frag", "#define DEPTH_MULTISAMPLED\n"))
		.Compile(renderer->Device.get());

	Postprocess.FragmentSgsr2Shader[0] = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/Sgsr2Resolve.frag", LoadShaderCode("shaders/Sgsr2Resolve.frag"))
		.Compile(renderer->Device.get());

	Postprocess.FragmentSgsr2Shader[1] = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/Sgsr2Resolve.frag", LoadShaderCode("shaders/Sgsr2Resolve.frag", "#define DEPTH_MULTISAMPLED\n"))
		.Compile(renderer->Device.get());

	Bloom.Extract = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/BloomExtract.frag", LoadShaderCode("shaders/BloomExtract.frag"))
		.Compile(renderer->Device.get());

	Bloom.Combine = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/BloomCombine.frag", LoadShaderCode("shaders/BloomCombine.frag"))
		.Compile(renderer->Device.get());

	Bloom.BlurVertical = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/BlurVertical.frag", LoadShaderCode("shaders/Blur.frag", "#define BLUR_VERTICAL"))
		.Compile(renderer->Device.get());

	Bloom.BlurHorizontal = GLSLCompiler()
		.Type(ShaderType::Fragment)
		.AddSource("shaders/BlurHorizontal.frag", LoadShaderCode("shaders/Blur.frag", "#define BLUR_HORIZONTAL"))
		.Compile(renderer->Device.get());
}

ShaderManager::~ShaderManager()
{
	GLSLCompiler::Deinit();
}

std::string ShaderManager::LoadShaderCode(const std::string& filename, const std::string& defines)
{
	const char* shaderversion = R"(
		#version 450
		#extension GL_ARB_separate_shader_objects : enable
	)";
	return shaderversion + defines + "\r\n#line 1\r\n" + FileResource::readAllText(filename);
}
