//=============================================================================
// RuneOfStrength.
// Boost strength (berserk) to instantly bloodlust
//=============================================================================
class RuneOfStrength extends Runes;

function PickupFunction(Pawn Other)
{
	Other.BoostStrength(Other.MaxStrength);

	// Cure eater of any ailments
	if(Other.Fatness != 128)
		Other.DesiredFatness = 128;
	if(Other.ScaleGlow != 1.0)
		Other.ScaleGlow = 1.0;
	if(Other.BodyPartMissing(BODYPART_LARM1))
		Other.RestoreBodyPart(BODYPART_LARM1);
	if(Other.BodyPartMissing(BODYPART_RARM1))
		Other.RestoreBodyPart(BODYPART_RARM1);

	Destroy();
}

function bool PawnWantsRune(Pawn Other)
{// return whether the pawn should currently want this rune
	if (PlayerPawn(Other)!=None && !PlayerPawn(Other).bBloodLust)
		return true;
	return (Other.BodyPartMissing(BODYPART_LARM1) ||
			Other.BodyPartMissing(BODYPART_RARM1));
}


