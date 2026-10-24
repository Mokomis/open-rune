//=============================================================================
// MechRocketTrail.
//=============================================================================
class MechRocketTrail expands ParticleSystem;

simulated function PreBeginPlay()
{
	Super.PreBeginPlay();
	
	VelocityMax = -(vector(Rotation) * 75);
}

