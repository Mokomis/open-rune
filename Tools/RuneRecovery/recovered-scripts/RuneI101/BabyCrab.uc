//=============================================================================
// BabyCrab.
//=============================================================================
class BabyCrab expands GiantCrab;

var() bool bLowDamageCrab;

//================================================
//
// AfterSpawningInventory
//
// Sets the babycrab to low damage if necessary
// This is only used on the first level so that players aren't
// immediately destroyed by the crabs while they are getting their
// bearing and getting used to the game.
//================================================

function AfterSpawningInventory()
{
	local Inventory inv;

	Super.AfterSpawningInventory();

	if(bLowDamageCrab)
	{
		for(inv = Inventory; inv != None; inv = inv.Inventory)
		{
			if(inv.IsA('Weapon'))
				Weapon(inv).Damage /= 3;
		}
	}
}

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_FLESH;
}


//============================================================
//
// BodyPartSeverable
//
//============================================================
function bool BodyPartSeverable(int BodyPart)
{
	return false;
}


//============================================================
//
// LimbPassThrough
//
// Determines what damage is passed through to body
//============================================================
function int LimbPassThrough(int BodyPart, int Blunt, int Sever)
{
	return Blunt+Sever;
}


//================================================
//
// SeveredLimbClass
//
//================================================
function class<Actor> SeveredLimbClass(int BodyPart)
{	// Just gibs
	return None;
}

//============================================================
//
// DamageBodyPart
//
//============================================================
function bool DamageBodyPart(int Damage, Pawn EventInstigator, vector HitLocation, vector Momentum, name DamageType, int bodypart)
{
	return Super.DamageBodyPart(Damage, EventInstigator, HitLocation, Momentum, DamageType, BodyPart);
}


function PlayMoving(optional float tween)
{
	LoopAnim('moveforward', 4.0, 0.1);
}

function CrabAttack()
{
	local float choice;

	choice = FRand();
	if (choice < 0.3 && !BodyPartMissing(BODYPART_LARM1))
		PlayAnim('attackl', 1.5, 0.1);
	else if (choice < 0.6 && !BodyPartMissing(BODYPART_RARM1))
		PlayAnim('attackr', 1.5, 0.1);
	else
		PlayAnim('attackb', 1.5, 0.1);
}

function CrabWalking(vector src, vector dst, rotator rot)
{
	local vector X,Y,Z;
	local vector dir;
	local float XdotDir;

	dir = Normal(dst - src);
	GetAxes(Rotation, X,Y,Z);
	XdotDir = X dot dir;

	if (XdotDir < -0.8)
	{
		LoopAnim('movebackward', 4.0, 0.1);
	}
	else if (XdotDir > 0.8)
	{
		LoopAnim('moveforward', 4.0, 0.1);
	}
	else if ((X cross dir).Z < 0)
	{	// Moving left
		LoopAnim('moveleft', 4.0, 0.1);
	}
	else
	{	// Moving right
		LoopAnim('moveright', 4.0, 0.1);
	}
}


