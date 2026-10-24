//=============================================================================
// PlayerGladiator2.
//=============================================================================
class PlayerGladiator2 expands PlayerGladiator;

#exec TEXTURE IMPORT NAME=g2_head FILE=Textures\g2_head.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_torso FILE=Textures\g2_torso.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_arm FILE=Textures\g2_arm.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_leg FILE=Textures\g2_leg.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_headpain FILE=Textures\g2_headpain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_torsopain FILE=Textures\g2_torsopain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_armpain FILE=Textures\g2_armpain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=g2_legpain FILE=Textures\g2_legpain.PCX FLAGS=2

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
			SkelGroupSkins[3] = Texture'g2_torsopain';
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[4] = Texture'g2_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[8] = Texture'g2_armpain';
			SkelGroupSkins[5] = Texture'g2_legpain';
			SkelGroupSkins[6] = Texture'g2_legpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[9] = Texture'g2_armpain';
			SkelGroupSkins[10] = Texture'g2_armpain';
			break;
		case BODYPART_LLEG1:
		case BODYPART_RLEG1:
			SkelGroupSkins[2] = Texture'g2_legpain';
			break;
	}

	return None;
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
			return class'Gladiator2Arm';
		case BODYPART_HEAD:
			return class'Gladiator2Head';
			break;
	}

	return None;
}

