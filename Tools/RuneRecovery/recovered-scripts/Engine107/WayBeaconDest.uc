//=============================================================================
// WayBeaconDest.
//=============================================================================
class WayBeaconDest expands WayBeacon;


function touch(actor other)
{
	if (other == owner)
	{
		Destroy();
	}
}

