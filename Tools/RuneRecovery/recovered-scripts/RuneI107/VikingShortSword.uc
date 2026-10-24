//=============================================================================
// VikingShortSword.
//=============================================================================
class VikingShortSword expands sword;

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


