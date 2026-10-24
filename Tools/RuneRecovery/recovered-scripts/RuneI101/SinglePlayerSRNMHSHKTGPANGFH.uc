//=============================================================================
// SinglePlayerSRNMHSHKTGPANGFH.
//
// SinglePlayerSarkRagnarNotMuchHealthSoHeKnowsTheGooPoolsAreNowGoodForHim
//=============================================================================
class SinglePlayerSRNMHSHKTGPANGFH extends SinglePlayerSark;

function AddDefaultInventory( pawn PlayerPawn )
{
	PlayerPawn.JumpZ = PlayerPawn.Default.JumpZ * PlayerJumpZScaling();
	 
	if( PlayerPawn.IsA('Spectator') )
		return;

	// Was going to remove inventory 
	// Remove all RunePower from the player
	RunePlayer(PlayerPawn).RunePower = 0;
	RunePlayer(PlayerPawn).Health = 50;
}
