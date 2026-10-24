//=============================================================================
// ZombieChangeFire.
//=============================================================================
class ZombieChangeFire expands Fire;

function PostBeginPlay()
{
	Super.PostBeginPlay();

	SetTimer(3.0 + FRand(), false);
}

//===================================================================
//
// Timer
//
// Smoothly remove the fire after a few seconds
//===================================================================

function Timer()
{
	bOneShot = true;
	bSystemOneShot = true;
	LifeSpan = 1.0;
}

