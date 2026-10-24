//=============================================================================
// MechRocketSmoke.
//=============================================================================
class MechRocketSmoke expands ParticleSystem;

simulated function PostBeginPlay()
{
	Super.PostBeginPlay();	
	OriginOffset = vector(Rotation) * 20;
}

