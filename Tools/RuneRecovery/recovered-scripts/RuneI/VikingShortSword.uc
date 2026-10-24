//=============================================================================
// VikingShortSword.
//=============================================================================
class VikingShortSword expands sword;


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
		ES.DrawScale = 0.6; // Scale effect for VikingShortSword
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

/* RC: Changed to Vampire Attack
var Shield StoredShield; // Stores the current shield while the magic shield is out

//=============================================================================
//
// Powerup: Shield
//
// This function is called when the weapon is initially powered up
//=============================================================================
function PowerupInit()
{
	local Pawn PawnOwner;
	local Shield shield;

	Super.PowerupInit();

	StoredShield = None;
	PawnOwner = Pawn(Owner);
	if (PawnOwner!=None)
	{
		if (PawnOwner.Shield != None)
		{	// Powerup up existing shield
			StoredShield = PawnOwner.Shield;
			StoredShield.bHidden = true;
			StoredShield.bSweepable = false;
			PawnOwner.DetachActorFromJoint(PawnOwner.JointNamed(PawnOwner.ShieldJoint));
		}

		// Give a magic shield
		shield = Spawn(class'MagicShield',,,PawnOwner.Location);
		PawnOwner.AddInventory( shield );
		PawnOwner.AttachActorToJoint(shield, PawnOwner.JointNamed(PawnOwner.ShieldJoint));
		PawnOwner.Shield = shield;
		Shield.GotoState('Active');
	}
}

function PowerupEnded()
{
	local Pawn PawnOwner;
	local Shield shield;

	Super.PowerupEnded();

	PawnOwner = Pawn(Owner);
	if (PawnOwner!=None)
	{
		shield = PawnOwner.Shield;
		if (shield.IsA('MagicShield'))
		{
			PawnOwner.DropShield();
			shield.Destroy();
			PawnOwner.Shield = None;
		}

		// Restore stored shield
		if(StoredShield != None)
		{
			PawnOwner.Shield = StoredShield;			
			PawnOwner.Shield.bHidden = false;
			PawnOwner.Shield.bSweepable = true;
			PawnOwner.AttachActorToJoint(PawnOwner.Shield, PawnOwner.JointNamed(PawnOwner.ShieldJoint));
			StoredShield = None;
		}
	}
}
*/

