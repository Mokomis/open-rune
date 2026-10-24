//=============================================================================
// PlayerDwarf.
//=============================================================================
class PlayerDwarf expands RunePlayer;

#exec SKELETAL IMPORT NAME=DwarfPlayer FILE=Models\DwarfPlayer.scm
#exec SKELETAL ORIGIN NAME=DwarfPlayer X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

//=============================================================================
//
// PostBeginPlay
//
// Scale up Dwarf Glow eyes
//=============================================================================

event PostBeginPlay()
{	
	Super(PlayerPawn).PostBeginPlay();

	Weapon = None;

	SetMovementMode();

	BloodLustEyes = Spawn(Class'SarkEyeRagnarRed');
	if(BloodLustEyes != None)
	{
		AttachActorToJoint(BloodLustEyes, JointNamed('head'));
		BloodLustEyes.bHidden = true;
		BloodLustEyes.DrawScale = 1.55;
	}
}

function PlayerRestart()
{
	// Add back on default attachments (eyes)
	BloodLustEyes = Spawn(Class'SarkEyeRagnarRed');
	if(BloodLustEyes != None)
	{
		AttachActorToJoint(BloodLustEyes, JointNamed('head'));
		BloodLustEyes.bHidden = true;
		BloodLustEyes.DrawScale = 1.55;
	}
}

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
			SkelGroupSkins[12] = Texture'DwarfPlayerw_bodypain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'DwarfPlayerw_bodypain'; // headpiece
			SkelGroupSkins[11] = Texture'DwarfPlayerw_facepain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[5] = Texture'DwarfPlayerw_armpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[4] = Texture'DwarfPlayerw_armpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[9] = Texture'DwarfPlayerw_legpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[8] = Texture'DwarfPlayerw_legpain';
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
		case 1:	case 11:			return BODYPART_HEAD;
		case 10:					return BODYPART_LARM1;
		case 2:						return BODYPART_RARM1;
		case 9:						return BODYPART_LLEG1;
		case 8:						return BODYPART_RLEG1;
		case 4: case 5: case 7:		// Gore caps
		case 12:						return BODYPART_TORSO;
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
		case BODYPART_RARM1:
			return class'WoodDwarfLArm';
		case BODYPART_HEAD:
			return class'WoodDwarfAHead';
			break;
	}

	return None;
}

