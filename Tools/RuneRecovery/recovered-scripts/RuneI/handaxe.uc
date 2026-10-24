//=============================================================================
// HandAxe.
//=============================================================================
class HandAxe expands Axe;

//=============================================================================
//
// Powerup: FireSword
//
// This function is called when the weapon is initially powered up
//=============================================================================

function PowerupInit()
{
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DamageType='fire';
	ThrownDamageType='fire';
}

function PowerupEndingPulseOn()
{
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
}

function PowerupEnded()
{
	local int i;
	local actor fire;
	
	Super.PowerupEnded();

	DamageType=Default.DamageType;
	ThrownDamageType=Default.ThrownDamageType;
}

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
//	ES = Spawn(class'EffectSkelFlameSword', self);
	ES = Spawn(class'EffectSkelTrialMace', self); // RC: Using Blaze effect on the hand axe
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
	local int dam;
	local bool bCollisionJoints;
	local int i;

	dam = Super.CalculateDamage(Victim);

	if(bPoweredUp)
	{
		if (Pawn(Victim)!=None)
		{
			if(Victim.IsA('ScriptPawn') && !ScriptPawn(Victim).bIsBoss)
			{
				Pawn(Victim).PowerupFire(Pawn(Owner));
				dam *= 1.25;
			}
		}
		else
		{
			for (i=0; i<Victim.NumJoints(); i++)
			{
				if ((Victim.JointFlags[i] & JOINT_FLAG_COLLISION)!=0)
				{
					bCollisionJoints = true;
					Victim.SetOnFire(Pawn(Owner), i);
				}
			}
			if (bCollisionJoints)
				return 0;
		}
	}

	return(dam);
}
/* RC: Changing Rune Power to Flame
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
*/

