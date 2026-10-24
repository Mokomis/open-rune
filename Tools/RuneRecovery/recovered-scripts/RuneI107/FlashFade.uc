//=============================================================================
// FlashFade.
// Bright flash that quickly fades out
//=============================================================================
class FlashFade expands Effects;

var() float GlowHigh;
var() float DecayPerSecond;

function PreBeginPlay()
{
	RotationRate=rotator(VRand())*5000;
	ScaleGlow=GlowHigh;
}

function Tick(float DeltaTime)
{
	if (ScaleGlow > 0)
	{
		ScaleGlow -= DeltaTime * DecayPerSecond;
		if (ScaleGlow < 0)
		{
			ScaleGlow = 0;
			Destroy();
		}
	}
}

