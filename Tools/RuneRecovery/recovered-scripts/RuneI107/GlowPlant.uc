//=============================================================================
// GlowPlant.
//=============================================================================
class GlowPlant extends Plants;

var actor sparks;
var() bool bNoSparks;

simulated function PreBeginPlay()
{
	if(!bNoSparks)
	{
		sparks = spawn(class'GlowplantSparks',self,,Location);
		sparks.RemoteRole = ROLE_None;
	}

//	AttachActorToJoint(sparks, 2);
}

function Destroyed()
{
	if (sparks!=None)
	{
//		DetachActorFromJoint(2);
		sparks.Destroy();
	}
	Super.Destroyed();
}


