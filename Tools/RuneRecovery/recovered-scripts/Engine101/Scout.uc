//=============================================================================
// Scout used for path generation.
//=============================================================================
class Scout extends Pawn
	native;

function PreBeginPlay()
{
	Destroy(); //scouts shouldn't exist during play
}

