//=============================================================================
// PlayerSarkHammer.
//=============================================================================
class PlayerSarkHammer expands RunePlayer;

//============================================================
//
// BodyPartForPolyGroup
//
//============================================================
function int BodyPartForPolyGroup(int polygroup)
{
	switch(polygroup)
	{
		case 8: case 9:				return BODYPART_LLEG1;
		case 4: case 5:				return BODYPART_RLEG1;
		case 11:					return BODYPART_HEAD;
		case 3: case 6:				return BODYPART_RARM1;
		case 7: case 10:			return BODYPART_LARM1;
		case 1: case 2: case 12:	return BODYPART_TORSO;
	}

	return BODYPART_BODY;
}


//============================================================
//
// BodyPartSeverable
//
//============================================================
function bool BodyPartSeverable(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_HEAD:
			return true;
	}
	return false;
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
			SkelGroupSkins[1] = Texture'runefx.gore_bone';
			SkelGroupFlags[1] = SkelGroupFlags[1] & ~POLYFLAG_INVISIBLE;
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
			return class'SarkHammerArm';
		case BODYPART_HEAD:
			return class'SarkHammerHead';
	}
	return None;
	return None;
}


