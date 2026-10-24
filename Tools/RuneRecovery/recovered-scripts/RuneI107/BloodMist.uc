//=============================================================================
// BloodMist.
//=============================================================================
class BloodMist expands GroundDust;

function PreBeginPlay()
{
	Super.PreBeginPlay();

	if(class'GameInfo'.Default.bVeryLowGore)
	{
		Destroy();
	}
}

