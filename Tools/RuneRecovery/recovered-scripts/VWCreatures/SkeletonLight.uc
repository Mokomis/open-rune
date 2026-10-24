//=============================================================================
// SkeletonLight.
//=============================================================================
class SkeletonLight expands SpawnableLight;

var float BrightnessFade;
var float HueFade;
var float SaturationFade;

auto state Active
{
Begin:
	sleep(0.8);
	GotoState('FadeOut');
}

state FadeOut
{
	function Tick(float DeltaTime)
	{
		LightBrightness = LightBrightness - (BrightnessFade * DeltaTime);
		if(LightBrightness <= 5)
			Destroy();
	}
}

