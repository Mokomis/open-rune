//=============================================================================
// ShortBrazer.
//=============================================================================
class ShortBrazer expands FireObject;

//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_METAL;
}

