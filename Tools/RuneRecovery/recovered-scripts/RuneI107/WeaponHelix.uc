//=============================================================================
// WeaponHelix.
//=============================================================================
class WeaponHelix expands ParticleSystem;

var float ElapsedTime;

var float MaxDeviation;	//Affects speed of the helix-travel..
var float CircleRadius;	//Affects how wide the helix is..
var float HalfLength;	//Affects how far back and forth the helix travels..
var float Multiplier;	//Affects distance between particles..


// init function
simulated function SystemInit()
{
	local int i;
	local float f;

	ElapsedTime = RandRange(0.0, 5.0);
	for (i=0; i<ParticleCount; i++)
	{
		ParticleArray[i].Valid = True;
		ParticleArray[i].Velocity = vect(0,0,0);
		ParticleArray[i].Alpha = vect(1,1,1)*AlphaStart;
		ParticleArray[i].LifeSpan = 0;
		ParticleArray[i].TextureIndex = 0;
		ParticleArray[i].Style = Style;

		if (bRelativeToSystem)
			ParticleArray[i].Location = vect(0,0,0);
		else
			ParticleArray[i].Location = Location;

		// small sparks
		f = ScaleMax;
		ParticleArray[i].ScaleStartX = f;
		ParticleArray[i].ScaleStartY = f;
		ParticleArray[i].XScale = f;
		ParticleArray[i].YScale = f;
	}
	
	IsLoaded=true;
}

simulated function SystemTick(float DeltaTime)
{
	local int i;
	local vector X,Y,Z;

	ElapsedTime += DeltaTime;
	
	if(AttachParent.IsA('EffectSkeleton'))
		GetAxes(rotator(AttachParent.GetJointPos(3) - AttachParent.GetJointPos(2)), X, Y, Z);
	
	for (i=0; i<ParticleCount; i++)
	{
	    ParticleArray[i].Location = Location + 
	    	(X * (Sin((ElapsedTime/2 + (i*Multiplier))) * HalfLength))
	    	+ (Y * (Cos((ElapsedTime + (i*Multiplier))  * MaxDeviation) * CircleRadius))
	    	+ (Z * (Sin((ElapsedTime + (i*Multiplier))  * MaxDeviation) * CircleRadius));
	}
}



