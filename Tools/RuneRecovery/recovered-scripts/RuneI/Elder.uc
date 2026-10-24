//=============================================================================
// Elder.
//=============================================================================
class Elder expands Viking;

//============================================================
//
// PainSkin
//
// returns the pain skin for a given polygroup
//============================================================
function Texture PainSkin(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_TORSO:
			SkelGroupSkins[6] = Texture'players.ragnareld_armrobepain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'players.ragnareld_cowlfootpain';
			SkelGroupSkins[7] = Texture'players.ragnareld_cowlfootpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[4] = Texture'players.ragnareld_armrobepain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[5] = Texture'players.ragnareld_armrobepain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[2] = Texture'players.ragnareld_cowlfootpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[3] = Texture'players.ragnareld_cowlfootpain';
			break;
	}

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
		case 7:								return BODYPART_HEAD;
		case 4: 							return BODYPART_LARM1;
		case 5: 							return BODYPART_RARM1;
		case 2:								return BODYPART_LLEG1;
		case 3:								return BODYPART_RLEG1;
		case 1: case 6: case 8:				return BODYPART_TORSO;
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
			SkelGroupSkins[8] = Texture'runefx.gore_bone';
			SkelGroupFlags[8] = SkelGroupFlags[8] & ~POLYFLAG_INVISIBLE;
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
			return class'ElderArm';
		case BODYPART_HEAD:
			return class'ElderHead';
	}

	return None;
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
		case BODYPART_LARM1:
		case BODYPART_RARM1:
		case BODYPART_HEAD:
			return true;
	}
	return false;
}


