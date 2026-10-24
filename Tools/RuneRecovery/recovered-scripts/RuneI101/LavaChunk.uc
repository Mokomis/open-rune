//=============================================================================
// LavaChunk.
//=============================================================================
class LavaChunk expands Floater;


//============================================================
//
// MatterForJoint
//
// Returns what kind of material joint is associated with
//============================================================
function EMatterType MatterForJoint(int joint)
{
	return MATTER_STONE;
}

