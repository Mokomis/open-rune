//=============================================================================
// Horn.
//=============================================================================
class Horn expands Instrument;

var(Sounds) Sound BlowHorn;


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

//============================================================
//
// PlayInstrument
//
//============================================================
function PlayInstrument(actor Musician)
{
	Super.PlayInstrument(Musician);
	slog("playing"@BlowHorn);
	PlaySound(BlowHorn, SLOT_Misc,,,, FRand()*0.5 + 0.8);
}




