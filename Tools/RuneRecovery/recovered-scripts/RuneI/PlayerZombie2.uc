//=============================================================================
// PlayerZombie2.
//=============================================================================
class PlayerZombie2 extends RunePlayer;

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_EARTH;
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
		case 1:	case 3:			return BODYPART_RARM1;
		case 2:					return BODYPART_RLEG1;
		case 4:					return BODYPART_TORSO;
		case 5:					return BODYPART_HEAD;
		case 6:					return BODYPART_LLEG1;
		case 7:	case 8:			return BODYPART_LARM1;
	}
	return BODYPART_BODY;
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
			return class'ZombieLArm';
		case BODYPART_RARM1:
			return class'ZombieRArm';
		case BODYPART_HEAD:
			return class'ZombieHead';
	}

	return None;
}


