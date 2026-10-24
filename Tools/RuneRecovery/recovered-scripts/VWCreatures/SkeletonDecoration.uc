//=============================================================================
// SkeletonDecoration.
//=============================================================================
class SkeletonDecoration expands Decoration
	abstract;

var float ExpireTime;

//-----------------------------------------------------------------------------
// State Throw
//-----------------------------------------------------------------------------
auto state Throw
{
	function BeginState()
	{
		local int i;
		local rotator wepRot;

		bSimFall = true;	// Replicate physics and simulate falling during throw

		SetPhysics(PHYS_Falling);
		SetCollision(true, false, false);
		bCollideWorld = true;
		bBounce = true;		
		bFixedRotationDir = true;
		wepRot.Pitch = 32768;
		wepRot.Roll = 0;
		SetRotation(wepRot);
	}

	function ZoneChange(ZoneInfo newZone)
	{
		global.ZoneChange(newZone);
		if(newZone.bWaterZone)
		{
			GotoState('Dropping');
		}
	}

	function EndState()
	{
		bBounce = false;
		SetCollision(false, false, false);
		bCollideWorld = false;
		bBounce = false;		
		bFixedRotationDir = false;
		SetOwner(None);
	}

	function bool CanBeUsed(Actor Other)
	{ // Cannot be used while in the thrown state, meaning it cannot be picked up
		return(false);
	}

	function Landed(vector HitNormal, actor HitActor)
	{
		HitWall(HitNormal, HitActor);
	}

	function HitWall(vector HitNormal, actor HitWall)
	{
		GotoState('Settling');
		return;
	}

begin:
}	//END State Throw

//-----------------------------------------------------------------------------
// State Dropping
//-----------------------------------------------------------------------------
state Dropping
{
	function BeginState()
	{		
		SetPhysics(PHYS_Falling);
		SetCollision(true, false, false);
		SetOwner(None);
		bCollideWorld = true;
		bBounce = true;
		bFixedRotationDir = true;
		DesiredRotation.Yaw = Rotation.Yaw + Rand(2000) - 1000;		
		RotationRate.Yaw = 60000 / Mass;
		DesiredRotation.Pitch = Rotation.Pitch + Rand(2000) - 1000;		
		RotationRate.Pitch = 60000 / Mass;
	}
	
	function EndState()
	{
		bBounce = false;
		SetCollision(false, false, false);
		bCollideWorld = false;
		bBounce = false;
		bFixedRotationDir = false;
	}
	
	function Landed(vector HitNormal, actor HitActor)
	{
		HitWall(HitNormal, HitActor);
	}
	
	function HitWall(vector HitNormal, actor HitWall)
	{
		GotoState('Settling');
		return;
	}

begin:
}


//-----------------------------------------------------------------------------
// State Settling
//-----------------------------------------------------------------------------
state Settling
{
	function BeginState()
	{
		SetCollision(true, false, false);
		bCollideWorld = true;

		SetOwner(None);	// Allow pickup now that it's just waiting to come to rest
		bFixedRotationDir = false;
		bRotateToDesired = true;

		if (FRand() < 0.5)
			DesiredRotation.Pitch = 49152;
		else
			DesiredRotation.Pitch = 16384;
		DesiredRotation.Yaw = Rotation.Yaw;
		DesiredRotation.Roll = 16384 + FRand()*32768;
		RotationRate.Pitch = 40000;
		RotationRate.Yaw = 0;
		RotationRate.Roll = 40000;
		SetPhysics(PHYS_Falling);
		bBounce = true;
	}
	
	function EndState()
	{
		SetCollision(false, false, false);
		bCollideWorld = false;
		bBounce = false;
		bFixedRotationDir = false;
	}

	function Landed(vector HitNormal, actor HitActor)
	{
		HitWall(HitNormal, HitActor);
	}

	function HitWall(vector HitNormal, actor HitWall)
	{
		local float speed;

		speed = VSize(velocity);

		if((HitNormal.Z > 0.8) && (speed < 60))
		{
			if(DesiredRotation.Roll ~= Rotation.Roll
				&& DesiredRotation.Pitch ~= Rotation.Pitch)
			{
				SetPhysics(PHYS_None);
				bBounce = false;
				bFixedRotationDir = false;
				GotoState('Inactive');
			}
			else
			{
				SetPhysics(PHYS_Falling);
				Velocity.Z = 60;
			}
		}
		else
		{
			SetPhysics(PHYS_Falling);
			Velocity = 0.55 * (Velocity - 2 * HitNormal * (Velocity Dot HitNormal));
		}
	}
}

//-----------------------------------------------------------------------------
// State Inactive
//-----------------------------------------------------------------------------
state Inactive
{
	function BeginState()
	{
		Lifespan = RandRange(ExpireTime - 5.0, ExpireTime);
	}
	
	function EndState()
	{
	}		
}

