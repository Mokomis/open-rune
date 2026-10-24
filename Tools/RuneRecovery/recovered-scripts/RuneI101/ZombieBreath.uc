//=============================================================================
// ZombieBreath.
//=============================================================================
class ZombieBreath expands ParticleSystem;

var int LifeCount;

function PreBeginPlay()
{
	LifeCount = 8;
	SetTimer(0.25, true);
}

function Timer()
{
	local actor Victim;
	
	foreach VisibleActors(class 'Actor', Victim, 50, Location)
	{
		if(Victim != self && !Victim.IsA('Zombie'))
		{
			Victim.JointDamaged(4, Pawn(Owner), Location, vect(0, 0, 0), 'magic', 0);
		} 
	}

	// Remove the zombie breath cloud after a specified amount of time
	LifeCount--;
	if(LifeCount <= 0)
		RemoveCloud();
}

function HitWall(vector HitNormal, actor Wall)
{
	RemoveCloud();
}

function RemoveCloud()
{
	SetTimer(0, false);
	Velocity = vect(0, 0, 0);
	SetPhysics(PHYS_None);
	bOneShot = true;
	bSystemOneShot = true;
}

