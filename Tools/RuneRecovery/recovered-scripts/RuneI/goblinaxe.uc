//=============================================================================
// GoblinAxe.
//=============================================================================
class GoblinAxe expands Axe;

//=============================================================================
//
// Powerup: Throw (unlimited throw ammo)
//
// This function is called when the weapon is initially powered up
//=============================================================================
function PowerupInit()
{
	Super.PowerupInit();

	A_AttackA = 'ghostthrow';
	A_AttackAReturn = '';
	A_AttackB = '';

	A_AttackStandA = 'ghostthrow';
	A_AttackStandAReturn = '';
	A_AttackStandB = '';

	A_AttackBackupA = 'ghostthrow';
	A_AttackBackupAReturn = '';
	A_AttackBackupB = '';

	A_AttackStrafeRight = 'ghostthrow';
	A_AttackStrafeLeft = 'ghostthrow';

	DesiredColorAdjust.X = 172;
	DesiredColorAdjust.Y = 133;
	DesiredColorAdjust.Z = 60;	
}

function PowerupEnded()
{
	Super.PowerupEnded();

	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;

	A_AttackA = Default.A_AttackA;
	A_AttackAReturn = Default.A_AttackAReturn;
	A_AttackB = Default.A_AttackB;

	A_AttackStandA = Default.A_AttackStandA;
	A_AttackStandAReturn = Default.A_AttackStandAReturn;
	A_AttackStandB = Default.A_AttackStandB;

	A_AttackBackupA = Default.A_AttackA;
	A_AttackBackupAReturn = Default.A_AttackAReturn;
	A_AttackBackupB = Default.A_AttackB;

	A_AttackStrafeRight = Default.A_AttackStrafeRight;
	A_AttackStrafeLeft = Default.A_AttackStrafeLeft;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.X = 0;
	DesiredColorAdjust.Y = 0;
	DesiredColorAdjust.Z = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.X = 172;
	DesiredColorAdjust.Y = 133;
	DesiredColorAdjust.Z = 60;	
}

function WeaponFire(int SwingCount)
{
	if (bPoweredUp)
	{
		// make sound ?
	}
}


