//=============================================================================
// HandAxe.
//=============================================================================
class HandAxe expands Axe;

//=============================================================================
//
// Powerup: Spirit (translucent/unhittable)
//
// This function is called when the weapon is initially powered up
//=============================================================================
function PowerupInit()
{
	Super.PowerupInit();

	if (Pawn(Owner)!=None)
	{
		Pawn(Owner).bInvisible = true;
		Owner.Style = STY_Translucent;
//		Owner.SetCollision(true, false, false);		// This was causing ragnar to get stuck inside tables
		Owner.ScaleGlow = 0.2;	// also in viewcamera
		Owner.bSweepable = false;					// I Put this back in to account for missing collision
		Pawn(Owner).ReducedDamageType = 'conventional';
		Pawn(Owner).ReducedDamagePct = 1.0;
	}
}

function PowerupEnded()
{
	Super.PowerupEnded();

	if (Pawn(Owner)!=None)
	{
		Pawn(Owner).bInvisible = Pawn(Owner).Default.bInvisible;
		Owner.Style = Owner.Default.Style;
//		Owner.SetCollision(Owner.Default.bCollideActors, Owner.Default.bBlockActors, Owner.Default.bBlockPlayers);
		Owner.ScaleGlow = 1.0;
		Owner.bSweepable = Owner.Default.bSweepable;
		Pawn(Owner).ReducedDamageType = Pawn(Owner).Default.ReducedDamageType;
		Pawn(Owner).ReducedDamagePct = Pawn(Owner).Default.ReducedDamagePct;
	}
}


