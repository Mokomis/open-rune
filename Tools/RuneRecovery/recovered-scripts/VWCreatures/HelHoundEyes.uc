//=============================================================================
// HelHoundEyes.
//=============================================================================
class HelHoundEyes extends Effects;

#exec SKELETAL IMPORT NAME=HoundEyes FILE=Meshes\HoundEyes.scm NOCENTER=1
#exec SKELETAL ORIGIN NAME=HoundEyes X=0 Y=0 Z=0 Pitch=0 Yaw=0 Roll=0

var class<Actor> EyeFlame;

function PostBeginPlay()
{
	local actor flame;

	// Right Eye Flame
	flame = Spawn(EyeFlame, self);
	AttachActorToJoint(flame, JointNamed('R_Eye'));

	// Left Eye Flame
	flame = Spawn(EyeFlame, self);
	AttachActorToJoint(flame, JointNamed('L_Eye'));

	Super.PostBeginPlay();
}

