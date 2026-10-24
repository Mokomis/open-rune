//=============================================================================
// PlayerValkyrieWren.
//=============================================================================
class PlayerValkyrieWren expands RunePlayer;

#exec TEXTURE IMPORT NAME=v2_head FILE=Textures\v2_head.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=v2_Body FILE=Textures\v2_Body.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=v2_Armleg FILE=Textures\v2_ArmLeg.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=v2_HeadPain FILE=Textures\v2_HeadPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=v2_BodyPain FILE=Textures\v2_BodyPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=v2_ArmLegPain FILE=Textures\v2_ArmLegPain.PCX FLAGS=2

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
			SkelGroupSkins[1] = Texture'V2_bodypain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[2] = Texture'V2_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[5] = Texture'V2_armlegpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[6] = Texture'V2_armlegpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[10] = Texture'V2_armlegpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[8] = Texture'V2_armlegpain';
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
		case 2:						return BODYPART_HEAD;
		case 5:						return BODYPART_LARM1;
		case 6:						return BODYPART_RARM1;
		case 10:					return BODYPART_LLEG1;
		case 8:						return BODYPART_RLEG1;
		case 4: case 7: case 11:		// Gore caps
		case 1:						return BODYPART_TORSO;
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
	{	// no gore caps exist
		case BODYPART_LARM1:
			SkelGroupSkins[7] = Texture'runefx.gore_bone';
			SkelGroupFlags[7] = SkelGroupFlags[8] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[4] = Texture'runefx.gore_bone';
			SkelGroupFlags[4] = SkelGroupFlags[7] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[11] = Texture'runefx.gore_bone';
			SkelGroupFlags[11] = SkelGroupFlags[4] & ~POLYFLAG_INVISIBLE;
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
			return class'WrenArm';
		case BODYPART_HEAD:
			return class'WrenHead';
			break;
	}
	return None;
}

