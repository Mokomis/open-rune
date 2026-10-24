//=============================================================================
// BloodWaterSurface.
//=============================================================================
class BloodWaterSurface expands Effects;

var float ExpandSpeed;
var float GlowSpeed;

auto state Expanding
{
	function Tick(float DeltaTime)
	{
		DrawScale += DeltaTime * ExpandSpeed;
		ScaleGlow -= DeltaTime * GlowSpeed;
		if (ScaleGlow < 0)
			Destroy();
	}
	
begin:
}



