//=============================================================================
// RomanSword.
//=============================================================================
class RomanSword expands Sword;

var(Sounds) Sound PoweredUpFireSound;
var float FireRadius;

//=============================================================================
//
// PowerupInit
//
//=============================================================================

function PowerupInit()
{
//	local int joint;
//	local actor glow;

	Super.PowerupInit();

	DesiredColorAdjust.X = 128;
	DesiredColorAdjust.Y = 70;

/*
	joint = JointNamed('offset');
	glow = Spawn(class'trialpitfire', self,, GetJointPos(joint));
	if(glow != None)
	{
		AttachActorToJoint(glow, joint);
	}
*/
}	

//=============================================================================
//
// PowerupEndingPulseOn
//
//=============================================================================

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

//=============================================================================
//
// PowerupEndingPulseOff
//
//=============================================================================

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.X = 128;
	DesiredColorAdjust.Y = 70;
}

//=============================================================================
//
// PowerupEnded
//
//=============================================================================

function PowerupEnded()
{
//	local int joint;
//	local actor glow;

	Super.PowerupEnded();

	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;

/*
	joint = JointNamed('offset');
	glow = DetachActorFromJoint(joint);
	if(glow != None)
		glow.Destroy();
*/
}	

//=============================================================================
//
// SpawnPowerupEffect
//
//=============================================================================
simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelFlameSword', self); // RC: Keeping original fire sword effect for Blaze
	if (ES != None)
	{
		AttachActorToJoint(ES, 0);
	}
}

//=============================================================================
//
// RemovePowerupEffect
//
//=============================================================================
simulated function RemovePowerupEffect()
{
	local actor A;
	// Remove Effect skeleton
	A = DetachActorFromJoint(0);
	A.Destroy();
}

//=============================================================================
//
// Powerup: BlastRadius
//
// This function is called when the weapon is initially powered up
//=============================================================================

function WeaponFire(int SwingCount)
{
	local FireRadius B;
	local vector loc;

	if (bPoweredUp && SwingCount == 0)
	{
		loc = Location;
		loc.Z -= 10;
		B = Spawn(class'FireRadius', Owner,, loc, rotator(vect(0,0,1)));
		B.Instigator = Pawn(Owner);
		PlaySound(PoweredUpFireSound, SLOT_Interface);
	}
}
/* RC: Changed to Blaze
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
*/

