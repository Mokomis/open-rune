//=============================================================================
// PlayerValkyrie.
//=============================================================================
class PlayerValkyrie expands RunePlayer;

#exec SKELETAL IMPORT NAME=Valkyrie FILE=Models\Valkyrie.scm
#exec SKELETAL ORIGIN NAME=Valkyrie X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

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
			SkelGroupSkins[1] = Texture'ValkyrieV_bodypain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[2] = Texture'ValkyrieV_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[5] = Texture'ValkyrieV_armlegpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[6] = Texture'ValkyrieV_armlegpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[10] = Texture'ValkyrieV_armlegpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[8] = Texture'ValkyrieV_armlegpain';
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
			return class'ValkyrieArm';
		case BODYPART_RARM1:
			return class'ValkyrieArm';
		case BODYPART_HEAD:
			return class'ValkyrieHead';
			break;
	}

	return None;
}

