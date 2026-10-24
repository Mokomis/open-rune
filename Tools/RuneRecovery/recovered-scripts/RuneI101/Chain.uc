//=============================================================================
// Chain.
//
// Chain for snowbeast
//=============================================================================
class Chain expands BeamSystem;


var(Sounds) Sound ChainBreakSound;


function Trigger(actor Other, pawn EventInstigator)
{
	PlaySound(ChainBreakSound, SLOT_Misc,,,, 1.0 + (FRand() * 0.2 - 0.1));
	SpawnBeamDebris();
	bHidden = true;
}



