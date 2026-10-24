//=============================================================================
// MechRocketEffect.
//=============================================================================
class MechRocketEffect expands ParticleSystem;

simulated function PostBeginPlay()
{
	Super.PostBeginPlay();	
	VelocityMax = -(vector(Rotation) * 50);
}

