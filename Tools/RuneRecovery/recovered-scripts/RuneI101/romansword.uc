//=============================================================================
// RomanSword.
//=============================================================================
class RomanSword expands Sword;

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
	ES = Spawn(class'EffectSkelFlameSword', self);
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
				dam *= 2;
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

