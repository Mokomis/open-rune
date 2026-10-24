//=============================================================================
// EmptyTubestriker.
//=============================================================================
class EmptyTubestriker expands DecorationRune;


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


function PostBeginPlay()
{
	Super.PostBeginPlay();
	JointFlags[5] = 0;
	JointFlags[6] = 0;
	JointFlags[9] = 0;
	JointFlags[10] = 0;
	JointFlags[11] = 0;
}


