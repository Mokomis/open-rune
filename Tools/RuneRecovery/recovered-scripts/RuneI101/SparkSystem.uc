//=============================================================================
// SparkSystem.
//=============================================================================

//USAGE: for SparkSystem
//Direct Rotation to the desired direction of the sparks to travel.  
//Due to the system, it maybe better to offset the direction a little to the left.
//If you want this system to be initially active, change bHidden to False. 

class SparkSystem expands ParticleSystem;

var(SparkSystem) bool bInitiallyActive;

simulated function PostBeginPlay()
{
	if(bInitiallyActive)
		bHidden = false;
}

function Trigger( Actor Other, Pawn EventInstigator )
{
	bHidden = false;
}

