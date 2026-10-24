//=============================================================================
// TrialPitMace.
//=============================================================================
class TrialPitMace expands Hammer;

//=============================================================================
//
// Powerup: Spirit (translucent/unhittable)
//
// This function is called when the weapon is initially powered up
//=============================================================================
function PowerupInit()
{
	Super.PowerupInit();

	if (Pawn(Owner)!=None)
	{
		Pawn(Owner).bInvisible = true;
		Owner.Style = STY_Translucent;
//		Owner.SetCollision(true, false, false);		// This was causing ragnar to get stuck inside tables
		Owner.ScaleGlow = 0.2;	// also in viewcamera
		Owner.bSweepable = false;					// I Put this back in to account for missing collision
		Pawn(Owner).ReducedDamageType = 'conventional';
		Pawn(Owner).ReducedDamagePct = 1.0;
	}
}

function PowerupEnded()
{
	Super.PowerupEnded();

	if (Pawn(Owner)!=None)
	{
		Pawn(Owner).bInvisible = Pawn(Owner).Default.bInvisible;
		Owner.Style = Owner.Default.Style;
//		Owner.SetCollision(Owner.Default.bCollideActors, Owner.Default.bBlockActors, Owner.Default.bBlockPlayers);
		Owner.ScaleGlow = 1.0;
		Owner.bSweepable = Owner.Default.bSweepable;
		Pawn(Owner).ReducedDamageType = Pawn(Owner).Default.ReducedDamageType;
		Pawn(Owner).ReducedDamagePct = Pawn(Owner).Default.ReducedDamagePct;
	}
}


/* RC: Changed to Invisibility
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
	ES = Spawn(class'EffectSkelTrialMace', self);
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
*/

/*
//=============================================================================
//
// Powerup: FireRadius
//
//=============================================================================

function WeaponFire(int SwingCount)
{
	local actor A;
	local int i;
	local bool bCollisionJoints;
	local ParticleSystem P;

	if (bPoweredUp)
	{
		// Spawn fire effects
		for (i=0; i<65535; i+=8192)
		{
			P = spawn(class'BlazeEffect',,,Owner.Location);
			P.Velocity = vector(rot(0,1,0)*i)*200;
		}

		foreach RadiusActors(class'actor', A, FireRadius, Owner.Location)
		{
			if (A == self || A==Owner || A.Owner==Owner)
				continue;

			if (A.bHidden)
				continue;

			if (ScriptPawn(A) != None && ScriptPawn(A).bIsBoss)
				continue;

			if (!FastTrace(Location, A.Location))
				continue;

			if (A.IsA('Pawn'))
			{
				// Set on fire
				Pawn(A).PowerupBlaze(Pawn(Owner));

				// Do some damage
				A.JointDamaged(15, Pawn(Owner), A.Location, Normal(A.Location-Owner.Location)*50, 'blunt', 0);
				A.AddVelocity((Normal(A.Location-Owner.Location)+vect(0,0,1))*300);
			}
			else if (A.IsA('Decoration') || A.IsA('Inventory'))
			{
				// Set all collision joints on fire
				for (i=0; i<A.NumJoints(); i++)
				{
					if ((A.JointFlags[i] & JOINT_FLAG_COLLISION)!=0)
					{
						bCollisionJoints = true;
						A.SetOnFire(Pawn(Owner), i);
					}
				}
				if (!bCollisionJoints)
					A.SetOnFire(Pawn(Owner), 1);
			}
		}
	}
}
*/

