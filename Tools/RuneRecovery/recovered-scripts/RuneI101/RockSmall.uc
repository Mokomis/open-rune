//=============================================================================
// RockSmall.
//=============================================================================
class RockSmall expands Rocks;


State Throw
{
	function BeginState()
	{
		RotationRate = rotator(VRand());
	}
	
	function Landed(vector norm, actor HitActor)
	{
		RotationRate.Pitch = 0;
		RotationRate.Yaw   = 0;
		RotationRate.Roll  = 0;
		SetTimer(10, false);
	}

	function Timer()
	{
		Destroy();
	}
}

