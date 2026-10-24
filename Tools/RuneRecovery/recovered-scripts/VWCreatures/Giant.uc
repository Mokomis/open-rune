//=============================================================================
// Giant.
//=============================================================================
class Giant expands Viking;

// Giant
#exec SKELETAL IMPORT NAME=Giant FILE=Meshes\Giant.scm
#exec SKELETAL ORIGIN NAME=Giant X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

#exec TEXTURE IMPORT NAME=Giantfg_neckgore FILE=Textures\Giantfg_neckgore.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=Giantfg_armlegpain FILE=Textures\Giantfg_armlegpain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=Giantfg_torsopain FILE=Textures\Giantfg_torsopain.PCX FLAGS=2
#exec TEXTURE IMPORT NAME=Giantfg_headpain FILE=Textures\Giantfg_headpain.PCX FLAGS=2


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
			SkelGroupSkins[5] = Texture'VWCreatures.Giantfg_headpain';
			break;
		case BODYPART_TORSO:
			SkelGroupSkins[1] = Texture'VWCreatures.Giantfg_neckgore';
			SkelGroupSkins[2] = Texture'VWCreatures.Giantfg_armlegpain';
			SkelGroupSkins[3] = Texture'VWCreatures.Giantfg_torsopain';
			SkelGroupSkins[4] = Texture'VWCreatures.Giantfg_headpain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[9] = Texture'VWCreatures.Giantfg_armlegpain';
			SkelGroupSkins[11] = Texture'VWCreatures.Giantfg_armlegpain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[6] = Texture'VWCreatures.Giantfg_armlegpain';
			SkelGroupSkins[8] = Texture'VWCreatures.Giantfg_armlegpain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[10] = Texture'VWCreatures.Giantfg_armlegpain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[7] = Texture'VWCreatures.Giantfg_armlegpain';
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
		case 5:								return BODYPART_HEAD;
		case 9: case 11:					return BODYPART_LARM1;
		case 8: case 6:						return BODYPART_RARM1;
		case 10:							return BODYPART_LLEG1;
		case 7:								return BODYPART_RLEG1;
		case 1: case 2: case 3: case 4:		return BODYPART_TORSO;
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
		case BODYPART_RARM1:
			break;
		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'runefx.gore_bone';			
			SkelGroupFlags[1] = SkelGroupFlags[1] & ~POLYFLAG_INVISIBLE;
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
			return class'FrostGiantArm';
		case BODYPART_HEAD:
			return class'FrostGiantHead';
	}

	return None;
}

//============================================================
//
// CanPickup
//
// Let's pawn dictate what it can pick up
//============================================================
function bool CanPickup(Inventory item)
{
	if (Health <= 0)
		return false;

	if (item.IsA('Weapon') && (BodyPartHealth[BODYPART_RARM1] > 0) && (Weapon == None))
	{
		return (item.IsA('axe') || item.IsA('hammer') || item.IsA('Sword') || item.IsA('Torch'));
	}
	else if (item.IsA('Shield') && (BodyPartHealth[BODYPART_LARM1] > 0) && (Shield == None))
	{
		return false;
	}
	return(false);
}

//================================================
//
// Fighting
//
//================================================
State Fighting
{
ignores EnemyAcquired;

	// Determine AttackAction based upon enemy movement and position
	function Timer()
	{
	}

Fight:
	if ( !ValidEnemy() )
		Goto('BackFromSubState');

	GetEnemyProximity();
	
	// Attack if close enough
	if(Weapon != None && InMeleeRange(Enemy) || (EnemyMovement == MOVE_CLOSER && EnemyDist < MeleeRange * 2.5))
	{
		WeaponActivate();
		Weapon.EnableSwipeTrail();

		PlayAnim(Weapon.A_AttackA, 1.0, 0.1);
		FinishAnim();

		if(Weapon.A_AttackB != 'None' && FRand() < 0.75)
		{
			ClearSwipeArray();
			PlayAnim(Weapon.A_AttackB, 1.0, 0.01);
			FinishAnim();

			if(Weapon.A_AttackC != 'None' && FRand() < 0.5)
			{
				ClearSwipeArray();
				PlayAnim(Weapon.A_AttackC, 1.0, 0.01);
				FinishAnim();
				
				WeaponDeactivate();

				if(Weapon.A_AttackCReturn != 'None')
				{
					PlayAnim(Weapon.A_AttackCReturn, 1.0, 0.1);
					FinishAnim();
				}
			}
			else
			{ // B-Return
				WeaponDeactivate();

				if(Weapon.A_AttackBReturn != 'None')
				{
					PlayAnim(Weapon.A_AttackBReturn, 1.0, 0.1);
					FinishAnim();
				}
			}
		}
		else
		{ // A-Return
			WeaponDeactivate();

			if(Weapon.A_AttackAReturn != 'None')
			{
				PlayAnim(Weapon.A_AttackAReturn, 1.0, 0.1);
				FinishAnim();
			}
		}

		Weapon.DisableSwipeTrail();		
		Sleep(TimeBetweenAttacks);
	}
	if(InCombatRange(Enemy))
	{
		Sleep(0.05);
		Goto('Begin');
	}

}
