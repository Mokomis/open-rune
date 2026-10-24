//=============================================================================
// SnowBeastTrial.
//=============================================================================
class SnowBeastTrial expands SnowBeast;

/*	DESCRIPTION:
		Encountered in the trial pit, is bigger than snowbeast.  Ledges
		will exist and other ways of getting above him.  Best strategy
		is to jump from above and land on his back bash him with the
		trial pit mace.
		
		trial pit mace is the preferred weapon for killing him.

		TODO:
			allow landing on his back
*/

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
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'creatures.snowbeasttp_bodypain';
			SkelGroupSkins[8] = Texture'creatures.snowbeasttp_bodypain';
			SkelGroupSkins[4] = Texture'creatures.snowbeasttp_bodypain';//teeth
			SkelGroupSkins[5] = Texture'creatures.snowbeasttp_bodypain';
			break;
		case BODYPART_TORSO:
			SkelGroupSkins[3] = Texture'creatures.snowbeasttp_bodypain';
			SkelGroupSkins[6] = Texture'creatures.snowbeasttp_bodypain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[10] = Texture'creatures.snowbeasttp_armlegpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[9] = Texture'creatures.snowbeasttp_armlegpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[7] = Texture'creatures.snowbeasttp_armlegpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[2] = Texture'creatures.snowbeasttp_armlegpain';
			break;
	}
	return None;
}


