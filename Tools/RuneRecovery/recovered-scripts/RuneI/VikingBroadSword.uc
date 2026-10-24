//=============================================================================
// VikingBroadSword.
//=============================================================================
class VikingBroadSword expands sword;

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

/* Changed to Ally
function PowerupInit()
{
	Super.PowerupInit();
}	

function PowerupEnded()
{
	Super.PowerupEnded();
}	

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelVampire', self);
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
// Powerup: Vampiric
//
//=============================================================================

function int CalculateDamage(actor Victim)
{
	local int i;
	local VampireTrail vamp;
	local rotator r;
	local int dam;
	local int actualDam;

	dam = Super.CalculateDamage(Victim);

	if(Pawn(Victim)!=None && Pawn(Victim).Health < dam)
		actualDam = Pawn(Victim).Health;
	else
		actualDam = dam;

	if (ScriptPawn(Victim)!=None && ScriptPawn(Victim).bIsBoss)
		return dam;

	if(bPoweredUp && Victim.IsA('Pawn') && actualDam > 0)
	{
		for(i = 0; i < 5; i++)
		{
			vamp = Spawn(Class'VampireTrail',owner,, Victim.Location, Owner.Rotation);
			r = rotator(Victim.Location - Owner.Location);
			r.Yaw += -12000 + 4800 * i + (FRand() - 0.5) * 1000;
			vamp.Velocity = (350 + 100 * FRand()) * vector(r);
			vamp.Velocity.Z += 150 + 100 * FRand();

			r = rotator(vamp.Velocity);				
			
			// Compute acceleration for a smooth arch
			if(i < 2)
			{
				r.Yaw -= 8000 + FRand() * 2000;
			}
			else if(i > 2)
			{
				r.Yaw += 8000 + FRand() * 2000;
			}
			
			vamp.Acceleration = vector(r) * 1000;
			vamp.VampireDest = Pawn(Owner);
			vamp.HealthBoost = dam / 5;
			SetRotation(rotator(vamp.Velocity));
		}
	}

	return(dam);
}
*/

