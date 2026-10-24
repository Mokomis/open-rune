//=============================================================================
// DwarfBattleHammer.
//=============================================================================
class DwarfBattleHammer expands Hammer;

var bool bWasBloody;

//=============================================================================
//
// Powerup: StoneStatue
//
//=============================================================================
function PowerupInit()
{	
	SpawnPowerupEffect();
	SwipeClass = PoweredUpSwipeClass;
	DamageType='stone';
	ThrownDamageType='stone';
	if(SkelGroupSkins[1] == BloodTexture)
		bWasBloody = True;

	BloodTexture = None;	//Stop from placing blood texture while Powered-Up...
	SkelGroupSkins[0]=Texture'weapons.battlehammerBhammerstone';
    SkelGroupSkins[1]=Texture'weapons.battlehammerBhammerstone';
	bUnlit = true;
}

function PowerupEndingPulseOn()
{
	DesiredFatness = 140;
	DesiredColorAdjust.Z = 0;
	PlaySound(PoweredUpEndingSound, SLOT_None);
}

function PowerupEndingPulseOff()
{
	DesiredFatness = 128;
	DesiredColorAdjust.Z = 150;
}

function PowerupEnded()
{
	local int i;
	local debris StoneChunk;
	
	Super.PowerupEnded();
	DesiredColorAdjust.Z = 0;

	DamageType=Default.DamageType;
	ThrownDamageType=Default.ThrownDamageType;
	BloodTexture=Default.BloodTexture;
	SkelGroupSkins[0]=Default.SkelGroupSkins[0];

	if(bWasBloody)
		SkelGroupSkins[1]=BloodTexture;
	else
		SkelGroupSkins[1]=Default.SkelGroupSkins[1];

	bUnlit = false;

	for(i=0; i<15; i++)
	{
		StoneChunk = spawn(class'DebrisStone',,,GetJointPos(Rand(4)));
		StoneChunk.SetSize(0.2);
		StoneChunk.bUnlit = true;
	}
}

simulated function SpawnPowerupEffect()
{
	local EffectSkeleton ES;

	// Spawn an EffectSkeleton that will display all powered up effects
	ES = Spawn(class'EffectSkelStoneHammer', self);
	if (ES != None)
	{
		AttachActorToJoint(ES, 0);
	}
}

simulated function RemovePowerupEffect()
{
	local actor A;
	// Remove Effect skeleton
	A = DetachActorFromJoint(0);
	A.Destroy();
}

function int CalculateDamage(actor Victim)
{
	if (bPoweredUp && Victim.IsA('Pawn') && Pawn(Victim).CanBeStatued()
		&& !Victim.Region.Zone.bNeutralZone)
	{
		Pawn(Victim).PowerupStone(Pawn(Owner));
		return 0;
	}

	return Super.CalculateDamage(Victim);
}


