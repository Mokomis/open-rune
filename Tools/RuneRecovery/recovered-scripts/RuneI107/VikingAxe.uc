//=============================================================================
// VikingAxe.
//=============================================================================
class VikingAxe expands axe;

//=============================================================================
//
// Powerup: Friendly
//
//=============================================================================
function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DesiredColorAdjust.Z = 140;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.Y = 80;
	DesiredColorAdjust.Z = 80;
}

function PowerupEnded()
{
	Super.PowerupEnded();
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
}


simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelEmpathyAxe', self);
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
	if(bPoweredUp && Pawn(Victim) != None && Level.NetMode == NM_StandAlone)
	{	// Make non-boss scriptpawns friendly towards you (only in Single-player)
		Pawn(Victim).PowerupFriend(Pawn(Owner));
		Spawn(class'EmpathyFlash',,,Location,);
		return 0;
	}

	return(Super.CalculateDamage(Victim));
}


