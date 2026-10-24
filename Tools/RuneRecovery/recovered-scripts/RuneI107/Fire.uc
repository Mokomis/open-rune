//=============================================================================
// Fire.
//=============================================================================
class Fire expands ParticleSystem;

//============================================================================
//
// CanBeUsed
//
// Whether the actor can be used.
//============================================================================

function bool CanBeUsed(Actor Other)
{
	local Weapon W;

	if(Other == None || !Other.IsA('PlayerPawn'))
		return(false);

	W = PlayerPawn(Other).Weapon;

	// Fire can only be used if the player is facing it
	if(!Other.ActorInSector(self, ANGLE_45))
		return(false);

	if(W != None && W.IsA('Torch') && Torch(W).TorchFire == None)
		return(true);
	else
		return(false);
}

//============================================================================
//
// GetUsePriority
//
// Returns the priority of the weapon, lower is better
//============================================================================

function int GetUsePriority()
{
	return(8);
}

