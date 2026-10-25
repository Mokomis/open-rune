#include "Precomp.h"
#include "GameApp.h"
#include "Utils/File.h"
#include "RenderDevice/VisualComparison.h"
#include "RuneCombat.h"
#include <jni.h>
#include <SDL2/SDL_system.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeSetEnhanced(JNIEnv*, jclass, jboolean enabled)
{
	VisualComparison::RequestedMode.store(enabled ? 1 : 0);
}

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeNewFight(JNIEnv*, jclass)
{
	RuneCombat::Request(5);
}

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeSetWorldFeatures(JNIEnv*, jclass, jint settings)
{
    VisualComparison::RequestedWorldFeatures.store(settings & 15);
}
extern "C" JNIEXPORT jint JNICALL Java_org_runeclassic_port_MainActivity_nativeGetWorldFeatures(JNIEnv*, jclass)
{
    return VisualComparison::AppliedWorldFeatures.load();
}

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeSetClarity(JNIEnv*, jclass, jint settings)
{
	VisualComparison::RequestedClarity.store(settings);
}

extern "C" JNIEXPORT jint JNICALL Java_org_runeclassic_port_MainActivity_nativeGetClarity(JNIEnv*, jclass)
{
	return VisualComparison::AppliedClarity.load();
}

extern "C" JNIEXPORT jboolean JNICALL Java_org_runeclassic_port_MainActivity_nativeCombatReady(JNIEnv*, jclass)
{
	return RuneCombat::Ready.load();
}

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeSessionAction(JNIEnv*, jclass, jint action)
{
	if (action>=1 && action<=4) RuneCombat::Request(action);
}
extern "C" JNIEXPORT jint JNICALL Java_org_runeclassic_port_MainActivity_nativeSessionResult(JNIEnv*, jclass)
{
	return RuneCombat::SessionResult.exchange(0);
}

extern "C" JNIEXPORT jint JNICALL Java_org_runeclassic_port_MainActivity_nativeGetVisualMode(JNIEnv*, jclass)
{
	return VisualComparison::AppliedMode.load();
}

extern "C" JNIEXPORT jfloat JNICALL Java_org_runeclassic_port_MainActivity_nativeGetEngineFps(JNIEnv*, jclass)
{
	return VisualComparison::EngineFps.load();
}

extern "C" JNIEXPORT void JNICALL Java_org_runeclassic_port_MainActivity_nativeSetUpscaled(JNIEnv*, jclass, jboolean enabled)
{
	VisualComparison::RequestedUpscale.store(enabled ? 1 : 0);
}
extern "C" JNIEXPORT jint JNICALL Java_org_runeclassic_port_MainActivity_nativeGetUpscaleMode(JNIEnv*, jclass)
{
	return VisualComparison::AppliedUpscale.load();
}

extern "C" __attribute__((visibility("default"))) int SDL_main(int argc,char** argv)
{
	const char* storage=SDL_AndroidGetInternalStoragePath();
	if(!storage) return 1;
	std::string files=storage;
	int log=open((files+"/native-run.log").c_str(),O_WRONLY|O_CREAT|O_TRUNC,0600);
	if(log>=0){dup2(log,STDOUT_FILENO);dup2(log,STDERR_FILENO);close(log);}
	setvbuf(stdout,nullptr,_IOLBF,0);
	try
	{
		std::string config=files+"/config";
		Directory::create(config+"/SurrealEngine");
		setenv("SURREALENGINE_CONFIG_DIR",config.c_str(),1);
		setenv("SURREALENGINE_RESOURCE_DIR",files.c_str(),1);
		setenv("SURREALWIDGETS_DISPLAY_BACKEND","SDL2",1);
		Array<std::string> args;
		setenv("SURREAL_ANDROID_FRAME_PACING", "1", 1);
		for(int i=1;i<argc;i++) {
			args.push_back(argv[i]);
			if (args.back() == "--frame-pacing=0") setenv("SURREAL_ANDROID_FRAME_PACING", "0", 1);
		}
		GameApp app;
		return app.main(std::move(args));
	}
	catch(const std::exception& e){std::cerr << "ANDROID_LAUNCH_FAILED: " << e.what() << '\n';return 1;}
}
