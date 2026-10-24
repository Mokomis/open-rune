//=============================================================================
// Axe.
//=============================================================================
class Axe expands Weapon
	abstract;


var vector S1, S2;	//temp

//=============================================================================
//
// SpawnHitEffect
//
// Spawns an effect based upon what was struck
//=============================================================================
function SpawnHitEffect(vector HitLoc, vector HitNorm, int LowMask, int HighMask, Actor HitActor)
{	
	local int i,j;
	local EMatterType matter;
	local vector start, end;
	local texture tex;

	// Determine what kind of matter was hit
	if ((HitActor.Skeletal != None) && (LowMask!=0 || HighMask!=0))
	{
		for (j=0; j<HitActor.NumJoints(); j++)
		{
			if (((j <  32) && ((LowMask  & (1 <<  j      )) != 0)) ||
				((j >= 32) && (j < 64) && ((HighMask & (1 << (j - 32))) != 0)) )
			{	// Joint j was hit
				matter = HitActor.MatterForJoint(j);
				break;
			}
		}
	}
	else if(HitActor.IsA('LevelInfo'))
	{
		matter = HitActor.MatterTrace(HitLoc, Owner.Location, WeaponSweepExtent);

		//TEST: Wall marks (need graphics)
		//Spawn(class'WallMark',self,,HitLoc, rotator(HitNorm));
	}
	else
	{
		matter = HitActor.MatterForJoint(0);
	}

	PlayHitMatterSound(matter);

	// Create effects
	switch(matter)
	{
		case MATTER_FLESH:
			if(HitActor.IsA('Sark') || HitActor.IsA('SarkRagnar'))
				Spawn(class'SarkBloodMist',,, HitLoc, rotator(HitNorm)); // Sark blood
			else
				Spawn(class'BloodMist',,, HitLoc, rotator(HitNorm));

			if(BloodTexture != None && !Region.Zone.bWaterZone && !class'GameInfo'.Default.bVeryLowGore)
			{
				SkelGroupSkins[1] = BloodTexture;
			}
			break;
		case MATTER_WOOD:
			Spawn(class'HitWood',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_STONE:
			Spawn(class'HitStone',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_METAL:
			Spawn(class'HitMetal',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_EARTH:
			Spawn(class'GroundDust',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_BREAKABLEWOOD:
			break;
		case MATTER_BREAKABLESTONE:
			break;
		case MATTER_WEAPON:
			Spawn(class'HitWeapon',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_SHIELD:
			break;
		case MATTER_ICE:
			Spawn(class'HitIce',,, HitLoc, rotator(HitNorm));
			break;
		case MATTER_WATER:
			break;
	}
}


//=============================================================================
//
// StickInWall
//
//=============================================================================
function bool StickInWall( EMatterType matter)
{
	local rotator r;
	local vector X,Y,Z;
	local float WeaponLength;

	if (matter!=MATTER_WOOD && matter!=MATTER_ICE &&
		matter!=MATTER_EARTH && matter!=MATTER_SNOW &&
		matter!=MATTER_FLESH && matter!=MATTER_BREAKABLEWOOD)
		return false;

	// Coax any orientation into good range
	r = Rotation;
	r.Roll = Clamp(r.Roll, 24000, 32000);
	//slog("Roll="$R.Roll@"[24000..32000]");

	r.Roll += 8192;
	// Determine if it would be sticking into wall
	GetAxes(r, X,Y,Z);
	r.Roll -= 8192;

	WeaponLength = VSize(GetJointPos(SweepJoint2)-GetJointPos(SweepJoint1));
	S1 = Location;
	S2 = Location + Y*WeaponLength;

	if (!FastTrace(Location + Y*WeaponLength, Location))
	{	// Stuck in wall
		SetRotation(r);
		return true;
	}

	return false;
}

simulated function Debug(Canvas canvas, int mode)
{
	Super.Debug(canvas, mode);

	Canvas.DrawLine3D(S1, S2, 155, 155, 0);
}

