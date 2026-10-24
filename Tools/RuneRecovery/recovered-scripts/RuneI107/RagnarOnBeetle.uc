//=============================================================================
// RagnarOnBeetle.
//=============================================================================
class RagnarOnBeetle expands Effects;

auto state BeetleProxyFlying
{
	function AnimEnd()
	{
		LoopAnim('rideA', 1.0);
	}
	
	function BeginState()
	{
		LoopAnim('rideA', 1.0);
	}
	
begin:	
	Disable('Tick');
}

