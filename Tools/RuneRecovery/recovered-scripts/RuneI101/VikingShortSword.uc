//=============================================================================
// VikingShortSword.
//=============================================================================
class VikingShortSword expands sword;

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

	PawnOwner = Pawn(Owner);
	if (PawnOwner!=None)
	{
		if (PawnOwner.Shield != None)
		{	// Powerup up existing shield
			PawnOwner.Shield.DrawScale=2.0;
			PawnOwner.Shield.Style = STY_Translucent;
			PawnOwner.Shield.bBreakable=false;
		}
		else
		{	// Give a magic shield
			shield = Spawn(class'MagicShield',,,PawnOwner.Location);
			PawnOwner.AddInventory( shield );
			PawnOwner.AttachActorToJoint(shield, PawnOwner.JointNamed(PawnOwner.ShieldJoint));
			PawnOwner.Shield = shield;
			Shield.GotoState('Active');
		}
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
		else
		{
			shield.DrawScale = shield.Default.DrawScale;
			shield.Style = shield.Default.Style;
			shield.bBreakable = shield.Default.bBreakable;
		}
	}
}


