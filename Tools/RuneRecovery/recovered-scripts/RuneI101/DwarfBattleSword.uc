//=============================================================================
// DwarfBattleSword.
//=============================================================================
class DwarfBattleSword expands sword;

var float EffectRadius;
var int RockCount;
var() float DropDelay;
var float ElapsedTime;
var bool bAvalanche;
var int testint;

//=============================================================================
//
// Powerup: Avalanche
//
//=============================================================================
function PowerupInit()
{
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DesiredColorAdjust.X = 44;
	DesiredColorAdjust.Y = 33;
	DesiredColorAdjust.Z = 15;
}

function PowerupEndingPulseOn()
{
	PlaySound(PoweredUpEndingSound, SLOT_None);
	DesiredFatness = 140;
	DesiredColorAdjust.X = 200;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.X = 0;
}


function PowerupEnded()
{
	Super.PowerupEnded();
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;

	bAvalanche = false;
}

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelAvalancheSword', self);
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
	if (bPoweredUp)
	{
		bAvalanche = true;
		ElapsedTime=DropDelay;
		RockCount = Default.RockCount;
	}
}

function Tick(float DeltaTime)
{
	local RockAvalanche R;
	local vector loc;
	local vector outward;
	local int angle;

	if (bPoweredUp && bAvalanche)
	{
		ElapsedTime += DeltaTime;

		if (ElapsedTime > DropDelay)
		{
			ElapsedTime -= DropDelay;

			// Drop a rock
			angle = RandRange(Owner.Rotation.Yaw-4096, Owner.Rotation.Yaw+4096);
			outward = vector(rot(0,1,0)*angle);
			loc = Owner.Location + outward*RandRange(0, 50);
			loc.Z += 3*Owner.CollisionRadius + FRand()*Owner.CollisionRadius;
			switch(Rand(3))
			{
			case 0:	R = spawn(class'RockAvalancheSmall',Owner,,loc);		break;
			case 1:	R = spawn(class'RockAvalancheMed',  Owner,,loc);		break;
			case 2:	R = spawn(class'RockAvalancheLarge',Owner,,loc);		break;
			}
			R.Velocity = outward * 500;
			R.Instigator = Pawn(Owner);

			if (--RockCount <= 0)
			{
				RockCount = Default.RockCount;
				bAvalanche = false;
			}
		}
	}
}

