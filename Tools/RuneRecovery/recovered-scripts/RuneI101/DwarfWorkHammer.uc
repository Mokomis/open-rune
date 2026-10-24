//=============================================================================
// DwarfWorkHammer.
//=============================================================================
class DwarfWorkHammer expands Hammer;

var(Sounds) Sound PoweredUpFireSound;

//=============================================================================
//
// WeaponFire
//
// Ground effect
//=============================================================================
function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;

	DesiredColorAdjust.X = 77;
	DesiredColorAdjust.Z = 110;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.Z = 110;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.X = 77;
	DesiredColorAdjust.Z = 0;
}

function PowerupEnded()
{
	Super.PowerupEnded();
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Z = 0;
}


simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelGroundHammer', self);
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
	local vector loc;
	local rotator rot;
	local GroundProjectile proj;

	if(!bPoweredUp)
		return;

	loc = Owner.Location;
	loc.Z -= Owner.CollisionHeight;
	proj = Spawn(class'GroundProjectile', Owner,, loc, Rotation);

	// Forward projectile
	if(proj != None)
	{
		proj.Velocity = vector(Owner.Rotation) * (450 + FRand() * 100);
		proj.TimeToExplode = 1.5 + FRand() * 0.5;
	}

	// Left projectile
	proj = Spawn(class'GroundProjectile', Owner,, loc, Rotation);
	if(proj != None)
	{
		rot = Owner.Rotation;
		rot.Yaw += 3000;
		proj.Velocity = vector(rot) * (450 + FRand() * 100);
		proj.TimeToExplode = 1.5 + FRand() * 0.5;
	}

	// Right projectile
	proj = Spawn(class'GroundProjectile', Owner,, loc, Rotation);
	if(proj != None)
	{
		rot = Owner.Rotation;
		rot.Yaw -= 3000;
		proj.Velocity = vector(rot) * (450 + FRand() * 100);
		proj.TimeToExplode = 1.5 + FRand() * 0.5;
	}
	PlaySound(PoweredUpFireSound, SLOT_Interface);
}

