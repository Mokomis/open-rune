//=============================================================================
// LimbWeapon.
//=============================================================================
class LimbWeapon expands NonStow;


var actor Blood;
var() bool bNeverExpire;


//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_FLESH;
}

function SpawnBloodSpray(vector HitLoc, vector HitNorm, EMatterType matter)
{
	if (matter != MATTER_NONE)
	{
		Spawn(class'BloodSpray',,, HitLoc, rotator(HitNorm));
	}
}


//-----------------------------------------------------------------------------
//
// State Pickup
//
// LimbWeapons will remove themselves if not picked up within a given amount
// of time.
//-----------------------------------------------------------------------------

auto state Pickup
{
	function BeginState()
	{
		bSweepable=false;
		SetCollision(true, false, false);
		bCollideWorld = true;
		bLookFocusPlayer = true;
		bLookFocusCreature = true;
		if (!bNeverExpire)
		{
			LifeSpan = ExpireTime; //RandRange(15,20);
		}
	}
	
	function EndState()
	{
		bSweepable=Default.bSweepable;
		SetCollision(false, false, false);
		bCollideWorld = false;
		bLookFocusPlayer = false;
		bLookFocusCreature = false;

		LifeSpan=0;
		Style=Default.Style;
		ScaleGlow=Default.ScaleGlow;
	}
/*
	function bool JointDamaged(int Damage, Pawn EventInstigator, vector HitLoc, vector Momentum, name DamageType, int joint)
	{
		Destroy();
		return true;
	}
*/
/*
	function Touch(Actor Other)
	{
		if(Other.IsA('Pawn'))
		{
			if(Pawn(Other).CanPickUp(self))
			{
				SetOwner(Other);
				GotoState('BeingPickedUp');
			}
		}
	}
*/
begin:
	AmbientGlow = 0;
	SkelMesh = Default.SkelMesh;
}


state Drop
{
	function BeginState()
	{		
		Super.BeginState();

		Blood = Spawn(class'Blood',,, Location,);
		if(Blood != None)
		{
			AttachActorToJoint(Blood, JointNamed('offset'));
		}
		
		DesiredRotation.Yaw = Rotation.Yaw - Rand(2000) + 1000;		
	}
	
	function EndState()
	{
		Super.EndState();

		Blood = DetachActorFromJoint(JointNamed('offset'));
		Blood.Destroy();		
	}
}

/* Not yet finished!  -- cjr
state Swinging
{
	function BeginState()
	{
		Blood = Spawn(class'Blood',,, Owner.Location,);
		if(Blood != None)
		{
			AttachActorToJoint(Blood, JointNamed('offset'));
		}
	}
	
	function EndState()
	{
		Blood = DetachActorFromJoint(JointNamed('offset'));
		Blood.Destroy();
	}
}
*/

