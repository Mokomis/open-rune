//=============================================================================
// ProtectionSphere.
//=============================================================================
class ProtectionSphere expands Effects;

var() float GlowHigh;
var() float DecayPerSecond;

function bool JointDamaged(int Damage, Pawn EventInstigator, vector HitLoc, vector Momentum, name DamageType, int joint)
{
	local rotator rot;

	rot = rotator(HitLoc - Location);
	Spawn(class'ProtSphereDamage',,,HitLoc,rot);
	return false;	// end swipe
}

/*
function Tick(float DeltaTime)
{
	if (ScaleGlow > 0)
	{
		ScaleGlow -= DeltaTime * DecayPerSecond;
		if (ScaleGlow < 0)
		{
			ScaleGlow = 0;
			bHidden=true;
		}
	}
}
*/

