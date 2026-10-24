//=============================================================================
// Statue.
//=============================================================================
class Statue extends DecorationRune
	abstract;

#exec OBJ LOAD FILE=..\Textures\Statues.utx PACKAGE=Statues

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


