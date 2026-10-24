//=============================================================================
// StoneGuard.
//=============================================================================
class StoneGuard expands ScriptPawn;

//------------------------------------------------
//
// AttitudeToCreature
//
//------------------------------------------------
function eAttitude AttitudeToCreature(Pawn Other)
{
	if(Other.IsA('Goblin'))
		return ATTITUDE_Hate;
	else
		return Super.AttitudeToCreature(Other);
}

//================================================
//
// AfterSpawningInventory
//
// Used to spawn additional chained weapon
//================================================
function AfterSpawningInventory()
{
	Weapon = Spawn(class'zombieclaw');
	Weapon.SetOwner(self);
	AttachActorToJoint(Weapon, JointNamed(WeaponJoint));	// Attach to left hand
	Weapon.GotoState('Active');
}

//================================================
//
// CanPickup
//
// Let's pawn dictate what it can pick up
//================================================
function bool CanPickup(Inventory item)
{
	if(item.IsA('Weapon') && Weapon == None)
	{
		return(item.IsA('ZombieClaw'));
	}
}

function PlayWaiting(optional float tween)
{
	PlayAnim('base', 1.0, 0.1);
}

function PlayMoving(optional float tween)
{
	PlayAnim('base', 1.0, 0.1);
}

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return(MATTER_STONE);
}

//============================================================
//
// DamageBodyPart
//
// StoneGuards are immortal
//============================================================

function bool DamageBodyPart(int Damage, Pawn EventInstigator, vector HitLocation, vector Momentum, name DamageType, int bodypart)
{
	return(false);
}

