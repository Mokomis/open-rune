//=============================================================================
// LokiEffect.
//=============================================================================
class LokiEffect expands ParticleSystem;

simulated function PostBeginPlay()
{
	local vector rotVect;
	local float Force;
	Super.PostBeginPlay();
	
	rotVect = vector(Rotation);

	if(Owner.IsA('LokiBust'))
	{
		Force = 10 * Owner.DrawScale;
		ScaleMax = 0.2 * Owner.DrawScale;
		ScaleMin = ScaleMax;
		GravityScale = 0.001 * Owner.DrawScale;	
	}
	else
	{
		Force = 50;
	}
	
	bDirectional = false;
	
	VelocityMax = (vect(0,0,1) cross rotVect - vect(0,0,1)) * Force; 
	VelocityMin = (rotVect cross vect(0,0,1) - vect(0,0,1)) * Force; 
}

