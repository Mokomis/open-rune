//=============================================================================
// LokiHead.
//=============================================================================
class LokiHead expands ScriptPawn;

// Emit light

var() float MaxDeviation;
var float HeadTime;
var LokiEffect plaque;


function PreBeginPlay()
{
	// Background sprite/smoke effect
	plaque = Spawn(class'LokiEffect',,, Location);

	HeadTime=0;
	HomeBase = Location;

	Super.PreBeginPlay();
}

function Destroyed()
{
	if (plaque != None)
		plaque.Destroy();
	Super.Destroyed();
}

function PreSetMovement()
{
	bCanFly = true;
}

function Tick(float DeltaTime)
{
	local vector loc;
	local vector X,Y,Z;

	HeadTime += DeltaTime;

	GetAxes(Rotation, X,Y,Z);

	loc = HomeBase + (Y * Sin(HeadTime) * MaxDeviation) + (Z * Cos(HeadTime) * 2 * MaxDeviation);
	SetLocation(loc);

	Super.Tick(DeltaTime);
}


State Acquisition
{
ignores EnemyAcquired, SeePlayer, HearNoise;
}

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_NONE;
}

