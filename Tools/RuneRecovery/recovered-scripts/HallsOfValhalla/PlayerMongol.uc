//=============================================================================
// PlayerMongol.
//=============================================================================
class PlayerMongol expands RunePlayer;

#exec SKELETAL IMPORT NAME=Mongol FILE=Models\Mongol.scm
#exec SKELETAL ORIGIN NAME=Mongol X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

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
			SkelGroupSkins[8] = Texture'Mongolmongol_bodypain';
			SkelGroupSkins[9] = Texture'Mongolmongol_bodypain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'Mongolmongol_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[3] = Texture'Mongolmongol_armlegpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[6] = Texture'Mongolmongol_armlegpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[4] = Texture'Mongolmongol_armlegpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[7] = Texture'Mongolmongol_armlegpain';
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
		case 1:	case 13:			return BODYPART_HEAD;
		case 3:						return BODYPART_LARM1;
		case 6:						return BODYPART_RARM1;
		case 4:						return BODYPART_LLEG1;
		case 7:						return BODYPART_RLEG1;
		case 10: case 11: case 12:		// Gore caps
		case 2: case 5: case 9: case 8:		return BODYPART_TORSO;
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
			SkelGroupSkins[12] = Texture'runefx.gore_bone';
			SkelGroupFlags[12] = SkelGroupFlags[12] & ~POLYFLAG_INVISIBLE;
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[10] = Texture'runefx.gore_bone';
			SkelGroupFlags[10] = SkelGroupFlags[10] & ~POLYFLAG_INVISIBLE;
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
			return class'MongolArm';
		case BODYPART_HEAD:
			return class'MongolHead';
			break;
	}
	return None;
}

