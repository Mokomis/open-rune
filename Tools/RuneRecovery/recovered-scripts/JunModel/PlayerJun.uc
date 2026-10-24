//=============================================================================
// PlayerJun.
//=============================================================================
class PlayerJun expands RunePlayer;

#exec SKELETAL IMPORT NAME=Jun FILE=..\junmodel\models\jun.scm
#exec SKELETAL ORIGIN NAME=Jun X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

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
			SkelGroupSkins[6] = Texture'junmodel.junjun_chestpain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[5] = Texture'junmodel.junjun_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[2] = Texture'junmodel.junjun_armpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[4] = Texture'junmodel.junjun_armpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[3] = Texture'junmodel.junjun_armpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[1] = Texture'junmodel.junjun_armpain';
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
		case 5:					return BODYPART_HEAD;
		case 2:						return BODYPART_LARM1;
		case 4:						return BODYPART_RARM1;
		case 3:						return BODYPART_LLEG1;
		case 1:						return BODYPART_RLEG1;
		case 7:						// Gore caps
		case 6:						return BODYPART_TORSO;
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
	{	// no gore caps exist for arms
//		case BODYPART_LARM1:
//			SkelGroupSkins[8] = Texture'runefx.gore_bone';
//			SkelGroupFlags[8] = SkelGroupFlags[8] & ~POLYFLAG_INVISIBLE;
//			break;
//		case BODYPART_RARM1:
//			SkelGroupSkins[7] = Texture'runefx.gore_bone';
//			SkelGroupFlags[7] = SkelGroupFlags[7] & ~POLYFLAG_INVISIBLE;
//			break;
		case BODYPART_HEAD:
			SkelGroupSkins[7] = Texture'runefx.gore_bone';
			SkelGroupFlags[7] = SkelGroupFlags[7] & ~POLYFLAG_INVISIBLE;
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
			return class'JunModel.JunArm';
		case BODYPART_RARM1:
			return class'JunModel.JunArm';
		case BODYPART_HEAD:
			return class'JunModel.JunHead';
			break;
	}

	return None;
}

