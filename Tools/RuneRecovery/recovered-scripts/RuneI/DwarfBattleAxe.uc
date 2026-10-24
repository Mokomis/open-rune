//=============================================================================
// DwarfBattleAxe.
//=============================================================================
class DwarfBattleAxe expands axe;

//=============================================================================
//
// Powerup: Gib Damage
//
//=============================================================================
function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DesiredColorAdjust.X = 140;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.X = 140;
	DesiredColorAdjust.Y = 80;
	DesiredColorAdjust.Z = 80;
}

function PowerupEnded()
{
	Super.PowerupEnded();
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
}


simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelGibAxe', self);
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

	dam = Super.CalculateDamage(Victim);

	if(bPoweredUp && dam != 0)
	{
		if (ScriptPawn(Victim)!=None && ScriptPawn(Victim).bIsBoss)
			return dam;

		dam = 1000;
	}

	return(dam);
}


