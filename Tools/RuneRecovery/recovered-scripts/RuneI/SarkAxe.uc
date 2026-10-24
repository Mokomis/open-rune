//=============================================================================
// SarkAxe.
//=============================================================================
class SarkAxe expands Sark;


//============================================================
//
// PostBeginPlay
//
//============================================================

function PostBeginPlay()
{
	local actor f;

	Super.PostBeginPlay();

	f = Spawn(Class'SarkEyeAxe');
	AttachActorToJoint(f, JointNamed('head'));
}

//============================================================
//
// PainSkin
//
// returns the pain skin for a given polygroup
//============================================================
function Texture PainSkin(int BodyPart)
{
	return None;
}

//============================================================
//
// BodyPartForPolyGroup
//
//============================================================
function int BodyPartForPolyGroup(int polygroup)
{
	switch(polygroup)
	{
		case 1: case 14:		return BODYPART_LLEG1;
		case 2: case 7:			return BODYPART_RLEG1;
		case 5:					return BODYPART_HEAD;
		case 6: case 8:			return BODYPART_RARM1;
		case 11: case 13:		return BODYPART_LARM1;
		case 3: case 4: case 9:
		case 10: case 12:		return BODYPART_TORSO;
	}

	return BODYPART_BODY;
}

//============================================================
//
// ApplyGoreCap
//
//============================================================
function ApplyGoreCap(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_HEAD:
			SkelGroupSkins[10] = Texture'runefx.gore_bone';
			SkelGroupFlags[10] = SkelGroupFlags[10] & ~POLYFLAG_INVISIBLE;
			break;
	}
}

//================================================
//
// SeveredLimbClass
//
//================================================
function class<Actor> SeveredLimbClass(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_LARM1:
		case BODYPART_RARM1:
			return class'AxeSarkArm';
		case BODYPART_HEAD:
			return class'SarkAxeHead';
	}

	return None;
}


