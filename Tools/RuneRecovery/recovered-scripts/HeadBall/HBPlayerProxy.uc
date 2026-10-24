//=============================================================================
// HBPlayerProxy.
//=============================================================================
class HBPlayerProxy expands RunePlayerProxy;

auto state Idle
{
	//=========================================================================
	//
	// CanPickUp
	//
	// This CanPickUp is called when RunePlayer(Owner) touches a pickupable object,
	// so bAutoPickup is checked first
	//=========================================================================

	function bool CanPickup(Inventory item)
	{
		if(item.IsA('Head'))
			return true;

		else
			return Super.CanPickup(item);
	}
}
