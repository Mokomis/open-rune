//=============================================================================
// SkeletonEffect.
//=============================================================================
class SkeletonEffect expands Effects;

var() class<WeaponSwipe> SwipeClass;
var WeaponSwipe Swipe;
var float time;
var float amplitude;
var float FadeRate;

function PreBeginPlay()
{
	Super.PreBeginPlay();

	time = 0;
	
	Swipe = Spawn(SwipeClass, self,, Location,);
	Swipe.BaseJointIndex = 0;
	Swipe.OffsetJointIndex = 1;
	Swipe.SystemLifeSpan = -1;
	Swipe.SwipeSpeed = 2;
	
	AttachActorToJoint(Swipe, 1);

	SetPhysics(PHYS_None);
	Enable('Tick');
}

simulated function Tick(float DeltaTime)
{	
	local vector loc;
	local float xRate, yRate;
	local float FadeChange;

	time += DeltaTime;

	FadeChange = DeltaTime * FadeRate;

	if(Swipe.AlphaStart > FadeChange)
		Swipe.AlphaStart = Swipe.AlphaStart - FadeChange;
	else
		Swipe.AlphaStart = 0;

	xRate = cos(time * Velocity.X) * amplitude;
	yRate = sin(time * Velocity.X) * amplitude;

	loc.X = Owner.Location.X + xRate;
	loc.Y = Owner.Location.Y + yRate;
	loc.Z = Location.Z + DeltaTime * Velocity.Z;
		
	SetLocation(loc);
}

