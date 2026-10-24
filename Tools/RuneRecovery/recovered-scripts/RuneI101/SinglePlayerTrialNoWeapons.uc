//=============================================================================
// SinglePlayerTrialNoWeapons.
//=============================================================================
class SinglePlayerTrialNoWeapons extends SinglePlayerTrial;

function AddDefaultInventory( pawn PlayerPawn )
{
	local Weapon newWeapon;
	local Shield newShield;
	local Inventory Inv;
	local Inventory next;

	PlayerPawn.JumpZ = PlayerPawn.Default.JumpZ * PlayerJumpZScaling();
	 
	if( PlayerPawn.IsA('Spectator') )
		return;

	// Discard all inventory first
	PlayerPawn.Weapon = None;
	PlayerPawn.Shield = None;
	PlayerPawn(PlayerPawn).StowSpot[0] = None;
	PlayerPawn(PlayerPawn).StowSpot[1] = None;
	PlayerPawn(PlayerPawn).StowSpot[2] = None;

	// Remove all RunePower from the player
	RunePlayer(PlayerPawn).RunePower = 0;

	// Refill the player's health (as if he's "rested up")
	RunePlayer(PlayerPawn).Health = RunePlayer(PlayerPawn).MaxHealth;

	for(Inv = PlayerPawn.Inventory; Inv != None; Inv = next)
	{
		next = Inv.Inventory;
		Inv.Destroy();	
	}
}
