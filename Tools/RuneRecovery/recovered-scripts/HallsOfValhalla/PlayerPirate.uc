//=============================================================================
// PlayerPirate.
//=============================================================================
class PlayerPirate extends RunePlayer;

#exec TEXTURE IMPORT NAME=pi_head FILE=Textures\pi_head.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_Body FILE=Textures\pi_Body.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_Arms FILE=Textures\pi_Arms.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_Legs FILE=Textures\pi_Legs.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_HeadPain FILE=Textures\pi_HeadPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_BodyPain FILE=Textures\pi_BodyPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_ArmsPain FILE=Textures\pi_ArmsPain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=pi_LegsPain FILE=Textures\pi_LegsPain.PCX FLAGS=2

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
			SkelGroupSkins[8] = Texture'pi_bodypain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[7] = Texture'pi_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[9] = Texture'pi_armspain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[4] = Texture'pi_armspain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[2] = Texture'pi_legspain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[6] = Texture'pi_legspain';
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
		case 9: 							return BODYPART_LARM1;
		case 4:								return BODYPART_RARM1;
		case 2:								return BODYPART_LLEG1;
		case 6:								return BODYPART_RLEG1;
		case 1: case 3: case 5:
		case 8: case 10: case 11:			return BODYPART_TORSO;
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
			SkelGroupSkins[10] = Texture'runefx.gore_bone';
			SkelGroupFlags[10] = SkelGroupFlags[10] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[5] = Texture'runefx.gore_bone';
			SkelGroupFlags[5] = SkelGroupFlags[5] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[11] = Texture'runefx.gore_bone';
			SkelGroupFlags[11] = SkelGroupFlags[11] & ~POLYFLAG_INVISIBLE;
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
			return class'PirateArm';
		case BODYPART_HEAD:
			return class'PirateHead';
	}

	return None;
}


