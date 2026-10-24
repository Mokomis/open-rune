//=============================================================================
// DwarfWorkSword.
//=============================================================================
class DwarfWorkSword expands sword;

//=============================================================================
//
// Powerup: LightningSword
//
// This function is called when the weapon is initially powered up
//=============================================================================

function PowerupInit()
{
	DesiredColorAdjust.Y = 255;
	DesiredColorAdjust.Z = 255;
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;

/* Need changes to the bones in the sword
	local actor sigil;

	SwipeClass = PoweredUpSwipeClass;

	sigil = Spawn(class'SigilLightningSword', self);
	if(sigil != None)	
		AttachActorToJoint(sigil, 1);
*/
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
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
	Super.PowerupEnded();

/* Need changes to the bones in the sword first
	local actor a;

	// Lightning beam
	a = DetachActorFromJoint(1);	
	if(a != None)
		a.Destroy();

	// Lightning flash
	a = DetachActorFromJoint(2);	
	if(a != None)
		a.Destroy();
*/
}

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelLightningSword', self);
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

function WeaponFire(int SwingCount)
{
	local LightningPowerupBall b;
	local vector X, Y, Z;

	if(!bPoweredUp || SwingCount != 0)
		return;

	GetAxes(PlayerPawn(Owner).ViewRotation, X, Y, Z);

	b = Spawn(class'LightningPowerupBall', Owner,, Location + X * 15);	
	b.Velocity = X * 20 + Z * 35;
	
}

