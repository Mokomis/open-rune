//=============================================================================
// HelHound.
//=============================================================================
class HelHound expands SnowBeast;

var HelHoundEyes Eyes;

// HelHound
#exec SKELETAL IMPORT NAME=HelHound FILE=Meshes\HelHound.scm
#exec SKELETAL ORIGIN NAME=HelHound X=0 Y=0 Z=-4 Pitch=0 Yaw=-64 Roll=-64

#exec AUDIO IMPORT NAME=houndamb01 FILE=Sounds\houndamb01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndamb02 FILE=Sounds\houndamb02.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndarm01 FILE=Sounds\houndarm01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndattack01 FILE=Sounds\houndattack01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndattack02 FILE=Sounds\houndattack02.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=hounddeath01 FILE=Sounds\hounddeath01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndhit01 FILE=Sounds\houndhit01.WAV GROUP=VWCreatures
#exec AUDIO IMPORT NAME=houndhit02 FILE=Sounds\houndhit02.WAV GROUP=VWCreatures

//============================================================
//
// PostBeginPlay
//
//============================================================
function PostBeginPlay()
{
	Super.PostBeginPlay();

	Eyes = Spawn(Class'HelHoundEyes');
	AttachActorToJoint(Eyes, JointNamed('headb'));
//	Eyes.bHidden = true; // ZombieEyes initial are hidden
}

//============================================================
//
// Died
//
//============================================================
function Died(pawn Killer, name damageType, vector HitLocation)
{
	DetachActorFromJoint(JointNamed('headb'));
	if(Eyes != None)
		Eyes.Destroy();

	Super.Died(Killer, damageType, HitLocation);
}

//============================================================
//
// GlowEyes
//
//============================================================
function GlowEyes(bool glow)
{
	if(Eyes != None)
	{
		if(glow)
			Eyes.bHidden = false;
		else
			Eyes.bHidden = true;
	}
}

//============================================================
//
// PainSkin
//
// returns the pain skin for a given polygroup
//============================================================
function Texture PainSkin(int BodyPart)
{
	switch(BodyPart)
	{

		case BODYPART_HEAD:
			SkelGroupSkins[1] = Texture'VWCreatures.HelHoundtorsopain';
			SkelGroupSkins[2] = Texture'VWCreatures.HelHoundtorsopain';
			break;
		case BODYPART_TORSO:
			SkelGroupSkins[7] = Texture'VWCreatures.HelHoundtorsopain';
			break;
		case BODYPART_LARM1:
			SkelGroupSkins[3] = Texture'VWCreatures.HelHoundlegspain';
			break;
		case BODYPART_RARM1:
			SkelGroupSkins[4] = Texture'VWCreatures.HelHoundlegspain';
			break;
		case BODYPART_LLEG1:
			SkelGroupSkins[5] = Texture'VWCreatures.HelHoundlegspain';
			break;
		case BODYPART_RLEG1:
			SkelGroupSkins[6] = Texture'VWCreatures.HelHoundlegspain';
			break;
	}
	return None;
}

//================================================
//
// CanPickup
//
//================================================
function bool CanPickup(Inventory item)
{
	return item.IsA('HelHoundPaw') || item.IsA('SnowbeastJaws');
}

//================================================
//
// AfterSpawningInventory
//
// Used to spawn additional chained weapon
//================================================
function AfterSpawningInventory()
{
	local Weapon W;
	W = Spawn(class'HelHoundPaw');
	W.SetOwner(self);
	AttachActorToJoint(W, 21);	// Attach to lwrist
	InvisibleWeapon(Weapon).ChainOnWeapon(W);
	W.GotoState('Active');

	//NOTE: Super's Destroy will destroy Jaws
	Jaws = Spawn(class'SnowbeastJaws');
	AttachActorToJoint(Jaws, 9);
	Jaws.SetOwner(self);
	Jaws.GotoState('Active');
}

//============================================================
//
// Breath
//
//============================================================
function Breath()
{
	// do nothing
}


