//=============================================================================
// RustyMace.
//=============================================================================
class RustyMace expands Hammer;

var(Sounds) Sound PoweredUpFireSound;
//=============================================================================
//
// PowerupInit
//
//=============================================================================

function PowerupInit()
{
	Super.PowerupInit();

	DesiredColorAdjust.Z = 128;
}

//=============================================================================
//
// PowerupEndingPulseOn
//
//=============================================================================

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.Z = 0;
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
	DesiredColorAdjust.Z = 128;
}

//=============================================================================
//
// PowerupEnded
//
//=============================================================================

function PowerupEnded()
{
	Super.PowerupEnded();

	DesiredColorAdjust.Z = 0;
}	

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelBlast', self);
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

//=============================================================================
//
// Powerup: BlastRadius
//
// This function is called when the weapon is initially powered up
//=============================================================================

function WeaponFire(int SwingCount)
{
	local BlastRadius B;
	local vector loc;

	if (bPoweredUp && (SwingCount == 0 || SwingCount == 2))
	{
		loc = Owner.Location - vect(0, 0, 10);
		B = Spawn(class'BlastRadius',,, loc, rotator(vect(0,0,1)));
		B.Instigator = Pawn(Owner);
		PlaySound(PoweredUpFireSound, SLOT_Interface);
	}
}


