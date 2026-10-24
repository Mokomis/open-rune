//=============================================================================
// VikingAxe.
//=============================================================================
class VikingAxe expands axe;

var Shield StoredShield; // Stores the current shield while the magic shield is out

//=============================================================================
//
// Powerup: Shield
//
// This function is called when the weapon is initially powered up
//=============================================================================
function PowerupInit()
{
	local Pawn PawnOwner;
	local Shield shield;

	Super.PowerupInit();

	StoredShield = None;
	PawnOwner = Pawn(Owner);
	if (PawnOwner!=None)
	{
		if (PawnOwner.Shield != None)
		{	// Powerup up existing shield
			StoredShield = PawnOwner.Shield;
			StoredShield.bHidden = true;
			StoredShield.bSweepable = false;
			PawnOwner.DetachActorFromJoint(PawnOwner.JointNamed(PawnOwner.ShieldJoint));
		}

		// Give a magic shield
		shield = Spawn(class'MagicShield',,,PawnOwner.Location);
		PawnOwner.AddInventory( shield );
		PawnOwner.AttachActorToJoint(shield, PawnOwner.JointNamed(PawnOwner.ShieldJoint));
		PawnOwner.Shield = shield;
		Shield.GotoState('Active');
	}
}

function PowerupEnded()
{
	local Pawn PawnOwner;
	local Shield shield;

	Super.PowerupEnded();

	PawnOwner = Pawn(Owner);
	if (PawnOwner!=None)
	{
		shield = PawnOwner.Shield;
		if (shield.IsA('MagicShield'))
		{
			PawnOwner.DropShield();
			shield.Destroy();
			PawnOwner.Shield = None;
		}

		// Restore stored shield
		if(StoredShield != None)
		{
			PawnOwner.Shield = StoredShield;			
			PawnOwner.Shield.bHidden = false;
			PawnOwner.Shield.bSweepable = true;
			PawnOwner.AttachActorToJoint(PawnOwner.Shield, PawnOwner.JointNamed(PawnOwner.ShieldJoint));
			StoredShield = None;
		}
	}
}

/* RC: Changed to Magic Shield
//=============================================================================
//
// Powerup: Friendly
//
//=============================================================================
function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DesiredColorAdjust.Z = 140;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.Y = 80;
	DesiredColorAdjust.Z = 80;
}

function PowerupEnded()
{
	Super.PowerupEnded();
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
}


simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelEmpathyAxe', self);
	if (ES != None)
	{
		AttachActorToJoint(ES, 0);
	}
}

simulated function RemovePowerupEffect()
{
	local actor A;
	// Remove Effect skeleton
	A = DetachActorFromJoint(0);
	A.Destroy();
}


function int CalculateDamage(actor Victim)
{
	if(bPoweredUp && Pawn(Victim) != None && Level.NetMode == NM_StandAlone)
	{	// Make non-boss scriptpawns friendly towards you (only in Single-player)
		Pawn(Victim).PowerupFriend(Pawn(Owner));
		Spawn(class'EmpathyFlash',,,Location,);
		return 0;
	}

	return(Super.CalculateDamage(Victim));
}
*/

