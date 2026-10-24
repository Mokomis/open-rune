//=============================================================================
// ZombieHead.
//=============================================================================
class ZombieHead expands Head;

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_EARTH;
}

