//=============================================================================
// BoneClub.
//=============================================================================
class BoneClub expands Hammer;

var(Sounds) Sound PoweredUpFireSound;
//=============================================================================
//
// Powerup: SonicBlast
//
// This function is called when the weapon is initially powered up
//=============================================================================


function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	//DesiredColorAdjust.Z = 140;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
}

function PowerupEnded()
{
	Super.PowerupEnded();
}


simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelSonicClub', self);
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
	local SonicBlast B;
	local SonicBlastHighlight C;
	local BeamSystem beam;
	local vector loc;
	local int i, count;
	local float speed;
	local vector end;
	local vector HitLocation, HitNormal;
	local float dist;
	local vector X, Y, Z;

	if (bPoweredUp && SwingCount == 0)
	{
		GetAxes(PlayerPawn(Owner).ViewRotation, X, Y, Z);
		loc = Owner.Location + X * 30;
		speed = 0.6;
		
		end = Owner.Location + X * 350;
		if(Trace(HitLocation, HitNormal, end, Owner.Location, false) == None)
			HitLocation = end;

		dist = VSize(HitLocation - Owner.Location);
		count = dist / 50;
		for(i = 0; i < count; i++)
		{
			B = Spawn(class'SonicBlast',,, loc, rotator(X));
			B.DrawScale = 0.3 * speed;
			C = Spawn(class'SonicBlastHighlight',,, loc, rotator(X));
			C.DrawScale = 0.3 * speed;
			loc += X * 50;
			speed += 0.35;
		}
		
//		beam = Spawn(class'SonicBeam',,, Owner.Location + X * 25);
//		beam.TargetLocation = HitLocation;

		// Damage all actors along the sonic blast range
		SonicDamage(dist, X);	
		
		PlaySound(PoweredUpFireSound, SLOT_Interface);	
	}
}

function SonicDamage(float dist, vector dir)
{
	// Note:  This is a method that damages all actors in a given cone
	local actor A;
	local vector v1;
	local float dot;

	foreach VisibleActors(class'actor', A, dist, Owner.Location)
	{
		if(A == Owner || A.Owner == Owner)
			continue;

		if(A.IsA('ScriptPawn') && ScriptPawn(A).bIsBoss)
			continue;

		v1 = Normal(A.Location - Location);

		dot = v1 dot dir;

		// If the target actor is within the cone, damage it
		if(abs(dot) > 0.75)
			a.JointDamaged(Damage * 1.25, Pawn(Owner), a.Location, vect(0, 0, 0), 'blunt', 0);
	}	

/* This method damages actors in a cylinder emminating from the Player
	extent.x = 50;
	extent.y = 50;
	extent.z = 50;
	foreach TraceActors(class'actor', a, hitLoc, hitNorm, end, start, extent, false)
	{
		if(a != Owner && a.Owner != Owner)		
			a.JointDamaged(Damage * 1.5, Pawn(Owner), a.Location, vect(0, 0, 0), 'blunt', 0);
	}
*/
}

