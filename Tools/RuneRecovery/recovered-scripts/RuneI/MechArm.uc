//=============================================================================
// MechArm.
//=============================================================================
class MechArm expands LimbWeapon;

function EMatterType MatterForJoint(int joint)
{
	return MATTER_WEAPON;
}

function SpawnBloodSpray(vector HitLoc, vector HitNorm, EMatterType matter)
{
}

