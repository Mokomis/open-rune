//=============================================================================
// BeamRope.
//
// Generic Rope beam, purely visual
//=============================================================================
class BeamRope extends BeamSystem;


var(Sounds) Sound BreakSound;


state() BreakWhenTriggered
{
	function Trigger(actor Other, pawn EventInstigator)
	{
		PlaySound(BreakSound, SLOT_Misc,,,, 1.0 + (FRand() * 0.2 - 0.1));
		bHidden = true;
	}
}


