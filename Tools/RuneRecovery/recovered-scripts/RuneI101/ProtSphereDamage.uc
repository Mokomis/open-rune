//=============================================================================
// ProtSphereDamage.
//=============================================================================
class ProtSphereDamage expands Effects;

var() float DecayPerSecond;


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

