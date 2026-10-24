//=============================================================================
// SkeletonHead.
//=============================================================================
class SkeletonHead expands Head;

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

function SpawnBloodSpray(vector HitLoc, vector HitNorm, EMatterType matter)			{}
function AttachBloodEffect()														{}
function DetachBloodEffect()														{}


 	
