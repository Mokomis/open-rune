//=============================================================================
// PlayerSnake.
//=============================================================================
class PlayerSnake expands RunePlayer;

#exec TEXTURE IMPORT NAME=lm_head FILE=Textures\lm_head.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_Body FILE=Textures\lm_Body.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_Arms FILE=Textures\lm_Arms.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_Legs FILE=Textures\lm_Legs.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_HeadPain FILE=Textures\lm_HeadPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_BodyPain FILE=Textures\lm_BodyPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_ArmsPain FILE=Textures\lm_ArmsPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=lm_LegsPain FILE=Textures\lm_LegsPain.PCX FLAGS=2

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
			SkelGroupSkins[4] = Texture'lm_BodyPain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'lm_HeadPain';
			SkelGroupSkins[2] = Texture'lm_HeadPain';
			SkelGroupSkins[3] = Texture'lm_HeadPain';
			SkelGroupSkins[7] = Texture'lm_HeadPain';
			SkelGroupSkins[14] = Texture'lm_HeadPain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[11] = Texture'lm_ArmsPain';
			SkelGroupSkins[13] = Texture'lm_ArmsPain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[10] = Texture'lm_ArmsPain';
			SkelGroupSkins[12] = Texture'lm_ArmsPain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[6] = Texture'lm_LegsPain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[5] = Texture'lm_LegsPain';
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
		case 1: case 2: case 3: case 14:	return BODYPART_HEAD;
		case 13:							return BODYPART_LARM1;
		case 12:							return BODYPART_RARM1;
		case 6:								return BODYPART_LLEG1;
		case 5:								return BODYPART_RLEG1;
		case 4: case 7: case 8: case 9:
		case 10: case 11: case 15:			return BODYPART_TORSO;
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
		case BODYPART_LARM1:
			SkelGroupSkins[9] = Texture'runefx.gore_bone';
			SkelGroupFlags[9] = SkelGroupFlags[9] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[8] = Texture'runefx.gore_bone';
			SkelGroupFlags[8] = SkelGroupFlags[8] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[15] = Texture'players.ragnarb_neckgore';
			SkelGroupFlags[15] = SkelGroupFlags[15] & ~POLYFLAG_INVISIBLE;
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
			return class'SnakeArm';
		case BODYPART_RARM1:
			return class'SnakeArm';
		case BODYPART_HEAD:
			return class'SnakeHead';
			break;
	}

	return None;
}


