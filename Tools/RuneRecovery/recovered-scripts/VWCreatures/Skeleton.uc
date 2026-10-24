//=============================================================================
// Skeleton.
//=============================================================================
class Skeleton expands Viking;

var bool bStartsInPile;
var float TouchTimer;
var float HeadlessTimer;

var(SkelActor) name BirthAnimation;
var(SkelActor) name PileAnimation;
var(Sounds) Sound BirthSound;
var class<Effects> BirthEffect;
var class<ParticleSystem> DeathFX;
var class<Light> LightEffect;
 
// Skeleton Mesh
#exec SKELETAL IMPORT NAME=Skeleton FILE=Meshes\Skeleton.scm
#exec SKELETAL ORIGIN NAME=Skeleton X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

#exec AUDIO IMPORT NAME=skeletonbirth01 FILE=Sounds\skeletonbirth01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=skeletonsee01 FILE=Sounds\skeletonsee01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=skeletondeath01 FILE=Sounds\skeletondeath01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=skeletondecap01 FILE=Sounds\skeletondecap01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=skeletonfoot01 FILE=Sounds\skeletonfoot01.WAV GROUP=VWCreatures

//=============================================================================
// Animation Functions.
//=============================================================================
function PlayPiledUp()							{LoopAnim(PileAnimation, 1.0);}
function PlayBirth()							{PlayAnim(BirthAnimation, 1.0);}

//============================================================
//
// Trigger.
//
// Used internally to 'birth' the 'raised' skeletons.
//============================================================
function Trigger( Actor Other, Pawn EventInstigator )
{
	if(GetStateName() == 'SkeletonPile')
		GotoState('SkeletonBirth');
	else
		Super.Trigger(Other, EventInstigator);
	
}

//============================================================
//
// BodyPartCritical.
//
//============================================================
function bool BodyPartCritical(int BodyPart)
{
	if(BodyPart == BODYPART_HEAD)
		return false;
	else
		return Super.BodyPartCritical(BodyPart);
}

function EMatterType MatterForJoint(int joint)
{
	return MATTER_EARTH;
}

//============================================================
//
// JointDamaged.
//
// If this hit 'kills', SMASH the skeleton (using momentum)
//============================================================
function bool JointDamaged(int Damage, Pawn EventInstigator, vector HitLoc, vector Momentum, name DamageType, int joint)
{
	local bool bReturnVal;

	bReturnVal = Super.JointDamaged(Damage, EventInstigator, HitLoc, Momentum, DamageType, joint);
	
	if(Health <= 0)
		SkeletonSmash(Momentum, HitLoc);

	return bReturnVal;
}

//============================================================
//
// ApplyGoreCap.
//
// We don't want to gore-cap the limbs, just 'hide' them.
//============================================================
function ApplyGoreCap(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_LARM1:
			SkelGroupFlags[1] = SkelGroupFlags[1] | POLYFLAG_INVISIBLE;
			SkelGroupFlags[9] = SkelGroupFlags[9] | POLYFLAG_INVISIBLE;
			break;

		case BODYPART_RARM1:
			SkelGroupFlags[2] = SkelGroupFlags[2] | POLYFLAG_INVISIBLE;
			SkelGroupFlags[7] = SkelGroupFlags[7] | POLYFLAG_INVISIBLE;
			break;

		case BODYPART_HEAD:
			SkelGroupFlags[4] = SkelGroupFlags[4] | POLYFLAG_INVISIBLE;
			SkelGroupFlags[5] = SkelGroupFlags[5] | POLYFLAG_INVISIBLE;
			break;
	}
}

//============================================================
//
// CanStabActor.
//
// Since skeleton breaks apart upon death, we don't want him to be 'stabbed.'
//============================================================
function bool CanStabActor()
{
	return false;
}

function HeadZoneChange(ZoneInfo newHeadZone)
{
	if(newHeadZone.bWaterZone)
	{
		JointDamaged(200, None, vect(0,0,0), vect(0,0,0), 'special', JointNamed('Chest'));
	}
}

//============================================================
//
// SpawnBodyGibs
// 
// Since we don't want skeleton to spawn 'bloody' gibs
//============================================================
function SpawnBodyGibs(vector momentum)							
{
}


//============================================================
//
// SkeletonSmash.
//
// Smashes the skeleton up during his death.
//============================================================
function SkeletonSmash(vector Momentum, vector HitLoc)
{
	local int i, joint;
	local vector pos;
	local rotator aRot;
	local Actor part;
	local int distance;

	bHidden = true;

	spawn(DeathFX,,, Location - vect(0, 0, 20));

	if(BodyPartHealth[BODYPART_HEAD] > 0)
	{
		pos = GetJointPos(JointNamed('Head'));
		part = Spawn(Class'SkeletonHead',,, pos, Rotation);
		if(part != None)
		{
			part.Velocity = 0.75 * (Momentum / Mass) + vect(0, 0, 150);
			part.GotoState('Drop');
		}
	}

	if(BodyPartHealth[BODYPART_LARM1] > 0)
	{
		pos = GetJointPos(JointNamed('lshouldb'));
		part = Spawn(Class'SkeletonArm',,, pos, Rotation);
		if(part != None)
		{
			part.Velocity = vect(0.3, 0.3, 0.3) * (FRand() * Momentum);
			part.GotoState('Drop');
		}
	}
	else if(BodyPartHealth[BODYPART_RARM1] > 0)
	{
		pos = GetJointPos(JointNamed('rshouldb'));
		part = Spawn(Class'SkeletonArm',,, pos, Rotation);
		if(part != None)
		{
			part.Velocity = vect(0.3, 0.3, 0.3) * (FRand() * Momentum);
			part.GotoState('Drop');
		}
	}

	pos = GetJointPos(JointNamed('Chest'));
	part = Spawn(Class'SkeletonRibs',,, pos, Rotation);
	if(part != None)
	{
		part.Velocity = vect(0.3, 0.3, 0.3) * (FRand() * Momentum);
	}

	//SPAWN A FEW BONES
	for(i = 0; i < 6; i++)
	{
		pos = GetJointPos(i);
		part = Spawn(Class'SkeletonBone',,, pos, RotRand());
		if(part != None)
		{
			part.Velocity = vect(0.3, 0.3, 0.3) * (FRand() * Momentum);
		}
	}
}

//============================================================
//
// LimbSevered.
//
// Completely overridden because we don't want 'blood' for skeleton.
//============================================================
function LimbSevered(int BodyPart, vector Momentum)
{
	local int joint;
	local vector X,Y,Z,pos;
	local actor part;
	local class<actor> partclass;
	
	Super(ScriptPawn).LimbSevered(BodyPart, Momentum);	//Skip Viking since we don't want blood
	partclass = SeveredLimbClass(BodyPart);

	switch(BodyPart)
	{
		case BODYPART_HEAD:
			joint = JointNamed('head');
			pos = GetJointPos(joint);
			part = Spawn(partclass,,, pos, Rotation);
			if(part != None)
			{
				part.Velocity = 0.75 * (momentum / Mass) + vect(0, 0, 300);
				part.GotoState('Drop');
			}

			if(BodyPartHealth[BODYPART_LARM1] <= 0 || BodyPartHealth[BODYPART_RARM1] <= 0)
				JointDamaged(200, None, vect(0,0,0), Momentum, 'special', joint);
			else
				GotoState('Headless');
			break;

		case BODYPART_LARM1:
			joint = JointNamed('lshoulda');
			pos = GetJointPos(joint);
			part = Spawn(partclass,,, pos, Rotation);
			if(part != None)
			{
				part.DrawScale = 0.75;
				part.Velocity = Y * 100 + vect(0, 0, 175);
				part.GotoState('Drop');
			}
			break;

		case BODYPART_RARM1:
			joint = JointNamed('rshoulda');
			pos = GetJointPos(joint);
			part = Spawn(partclass,,, pos, Rotation);
			if(part != None)
			{
				part.DrawScale = 0.75;
				part.Velocity = Y * 100 + vect(0, 0, 175);
				part.GotoState('Drop');
			}
			break;
	}
}

//============================================================
//
// BodyPartForPolyGroup.
//
//============================================================
function int BodyPartForPolyGroup(int polygroup)
{
	switch(polygroup)
	{
		case 2:	case 7:				return BODYPART_RARM1;
		case 6:						return BODYPART_RLEG1;
		
		case 8: case 10: case 11: case 12:			
									return BODYPART_TORSO;
		
		case 4: case 5:				return BODYPART_HEAD;
		case 3:						return BODYPART_LLEG1;
		case 1:	case 9:				return BODYPART_LARM1;
	}
	return BODYPART_BODY;
}

//============================================================
//
// SeveredLimbClass.
//
//============================================================
function class<Actor> SeveredLimbClass(int BodyPart)
{
	switch(BodyPart)
	{
		case BODYPART_LARM1:
		case BODYPART_RARM1:
			return class'SkeletonArm';
		case BODYPART_HEAD:
			return class'SkeletonHead';
			break;
	}

	return None;
}


//=============================================================================
// States.
//=============================================================================


//================================================
//
// SkeletonPile.
//
//================================================
auto state SkeletonPile
{
ignores SeePlayer, EnemyNotVisible, HearNoise, Bump, HitWall, HeadZoneChange, FootZoneChange, ZoneChange, Falling, WarnTarget, LongFall, Landed, EnemyAcquired, JointDamaged;
Begin:
	if(debugstates) slog(name@"SkeletonPile");

	if(!bStartsInPile)
		GotoState('Startup');

	if(!bCanFly && bFallAtStartup)
	{
		SetPhysics(PHYS_Falling);
		bFallAtStartup = False;
		WaitForLanding();
	}

	bLookFocusPlayer = false; // Player shouldn't look/ztarget piles of bones

	PlayPiledUp();
	Sleep(1.0);
}

//================================================
//
// SkeletonBirth.
//
//================================================
state SkeletonBirth
{
ignores SeePlayer, EnemyNotVisible, HearNoise, Bump, HitWall, HeadZoneChange, FootZoneChange, ZoneChange, Falling, WarnTarget, LongFall, Landed, EnemyAcquired, Trigger, JointDamaged;

	function BeginState()
	{
		local actor aLight;
		local vector pos;
		local int joint;

		pos = Location;
		pos.Z -= CollisionHeight/2;
		aLight = spawn(LightEffect,,,pos);
	
		pos = Location;
		pos.Z += CollisionHeight;

		aLight = spawn(LightEffect,,,pos);
		SpawnEffects();
		PlaySound(BirthSound, SLOT_Misc);
	}

	function SpawnEffects()
	{
		local vector loc;
		local int i;
		local actor t;

		for(i = 0; i < 2; i++)
		{
			loc = Location;
			loc.Z = loc.Z - CollisionHeight;


			t = spawn(BirthEffect, self,, loc);
			if(i == 0)
			{
				t.Velocity.X *= -1;
			}

		}
	}

	function SpawnStartInventory()
	{
		local Weapon aWeapon;

		aWeapon = spawn(StartWeapon);
		aWeapon.Touch(self);
	}

Begin:
	if(debugstates) slog(name@"SkeletonBirth");

	bLookFocusPlayer = true; // Skeleton is raising, so the player should looktarget

	PlayBirth();
	FinishAnim();

	Skeletal = SkelModel'Players.Ragnar';	//BAD TO DO 
	
	PlayAnim('neutral_idle', 1.0, DEFAULT_TWEEN);
	SetCollision(true, true, true);
	GotoState('Startup');
}


//================================================
//
// Dying.
//
// Overriden since all we want to do is delete the skeleton
//================================================
state Dying
{
ignores SeePlayer, EnemyNotVisible, HearNoise, KilledBy, Trigger, Bump, HitWall, HeadZoneChange, FootZoneChange, ZoneChange, Falling, WarnTarget, Died, LongFall, PainTimer, Landed, EnemyAcquired, CheckForEnemies;

	function BeginState()
	{
		Super.BeginState();
//		Destroy();
	}
	
	function SpawnBloodSplot()								{}
	function Timer()										{}
	function ReplaceWithCarcass()							{}
	function ExpandCollisionRadius()						{}
	function ShrinkCollisionHeight()						{}
	function ApplyPainToJoint(int joint, vector momentum)	{}

	function bool JointDamaged(int Damage, Pawn EventInstigator, vector HitLoc, vector Momentum, name DamageType, int joint)
	{}

Begin:
//	sleep(2.0);
	Destroy();
}

//================================================
//
// Headless.
//
//================================================
state Headless
{
ignores SeePlayer, EnemyNotVisible, HearNoise, Falling, EnemyAcquired, CheckForEnemies;

	function BeginState()
	{
		HeadlessTimer = 15.0;
		bAvoidLedges = false;
		bStopMoveIfCombatRange = true;
		SetTimer(0.1, true);
	}

	function EndState()
	{
		SetTimer(0.0, false);
	}

	function bool CanPickup(Inventory item)
	{
		return false;
	}

	function bool JointDamaged(int Damage, Pawn EventInstigator, vector HitLoc, vector Momentum, name DamageType, int joint)
	{
		local bool bReturnVal;
		
		bReturnVal = Global.JointDamaged(Damage, EventInstigator, HitLoc, Momentum, DamageType, joint);
	
		if(Health > 0)
			bReturnVal = Global.JointDamaged(200, None, vect(5,5,5), vect(5,5,5), 'special', JointNamed('Chest'));

		return bReturnVal;
	}


	function Timer()
	{
		if(HeadlessTimer <= 0.0)
			JointDamaged(60, None, vect(5,5,5), vect(5,5,5), 'special', JointNamed('Chest'));
		else
			HeadlessTimer -= 0.1;
		
		if(TouchTimer > 0.0)
		{
			if(TouchTimer < 5.0)
				Enable('Bump');

			TouchTimer -= 0.1;
		}
	}
			
	function Bump(Actor Other)
	{
		VecToEnemy = Other.Location;
		TouchTimer = FRand() * 10;
		Disable('Bump');
	}

	function HitWall(vector HitNormal, actor Wall)
	{
		Destination = FindWanderDestination();
	}

	function vector FindWanderDestination()
	{
		local vector HitLocation, curDestination, HitNormal;

		curDestination = Location + VRand() * 300;
		curDestination.Z = Location.Z + FRand() * 40;

		if(Trace(HitLocation, HitNormal, curDestination, Location, true) != None)
			curDestination = HitLocation;

		return curDestination;
	}

begin:
	if(debugstates) slog(name@"Headless");

	if(TouchTimer > 3.0)
		DesiredRotation.Yaw = rotator(VecToEnemy - Location).Yaw;

	if(Weapon == None && StowWeapon != None && BodyPartHealth[BODYPART_RARM1] > 0)
	{ // Unsheath the stow weapon
		switch(StowWeapon.MeleeType)
		{
		case MELEE_SWORD:
			PlayAnim('IDL_ALL_sstow1_AA0S', 1.0, DEFAULT_TWEEN);
			break;
		case MELEE_AXE:
			PlayAnim('IDL_ALL_xstow1_AA0S', 1.0, DEFAULT_TWEEN);
			break;
		case MELEE_HAMMER:
			PlayAnim('IDL_ALL_hstow1_AA0S', 1.0, DEFAULT_TWEEN);
			break;
		}
		
		FinishAnim();
	}	

	if(TouchTimer > 0.0 || FRand() < 0.2)
		Goto('SwingAt');
	else if(FRand() < 0.3)
		Goto('MoveAround');
	else 
		Goto('WaitAround');

MoveAround:
	PlayMoving();
	
	MoveTo(FindWanderDestination(), MovementSpeed);
	PlayWaiting();
	sleep(TimeBetweenAttacks + 0.3);
	Goto('Begin');

WaitAround:
	if(FRand() < 0.3)
		DesiredRotation.Yaw = RotRand().Yaw;
	sleep(TimeBetweenAttacks + 0.5);
	Goto('Begin');

SwingAt:
	if(Weapon != None && TouchTimer > 0.0 && FRand() < TouchTimer)
	{
		WeaponActivate();
		Weapon.EnableSwipeTrail();

		PlayAnim(Weapon.A_AttackStandA, 1.0, 0.1);
		FinishAnim();

		if(Weapon.A_AttackStandB != 'None' && FRand() < 0.5)
		{
			ClearSwipeArray();
			PlayAnim(Weapon.A_AttackStandB, 1.0, 0.01);
			FinishAnim();

			// B-Return
			WeaponDeactivate();

			if(Weapon.A_AttackStandBReturn != 'None')
			{
				PlayAnim(Weapon.A_AttackStandBReturn, 1.0, 0.1);
				FinishAnim();
			}
		}
		else
		{ // A-Return
			WeaponDeactivate();

			if(Weapon.A_AttackStandAReturn != 'None')
			{
				PlayAnim(Weapon.A_AttackStandAReturn, 1.0, 0.1);
				FinishAnim();
			}
		}

		Weapon.DisableSwipeTrail();
	}
	sleep(TimeBetweenAttacks);

	goto('Begin');
}

