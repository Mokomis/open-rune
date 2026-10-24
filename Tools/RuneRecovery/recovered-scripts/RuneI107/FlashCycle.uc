//=============================================================================
// FlashCycle.
// Bright flash that fades up and down
//=============================================================================
class FlashCycle expands Effects;

var() float GlowLow;
var() float GlowHigh;

function PreBeginPlay()
{
	RotationRate=rotator(VRand())*5000;
	ScaleGlow=GlowHigh;
}

function Tick(float DeltaTime)
{
	ScaleGlow = RandRange(GlowLow, GlowHigh);
}

