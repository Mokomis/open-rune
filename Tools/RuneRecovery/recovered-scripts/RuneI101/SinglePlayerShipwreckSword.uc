//=============================================================================
// SinglePlayerShipwreckSword.
//=============================================================================
class SinglePlayerShipwreckSword extends SinglePlayerShipwreck;

var class<Weapon> DefaultWeaponClass;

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

	for(Inv = PlayerPawn.Inventory; Inv != None; Inv = next)
	{
		next = Inv.Inventory;
		Inv.Destroy();
	}
	
	// Spawn default weapon.
	newWeapon = Spawn(DefaultWeaponClass,,,PlayerPawn.Location);
	if(newWeapon != None)
	{
		newWeapon.Instigator = PlayerPawn;
		newWeapon.BecomeItem();
		PlayerPawn.AddInventory(newWeapon);
		PlayerPawn.AcquireInventory(newWeapon);
		PlayerPawn.Weapon = newWeapon;
		RunePlayer(PlayerPawn).InstantStow();
	}
}

