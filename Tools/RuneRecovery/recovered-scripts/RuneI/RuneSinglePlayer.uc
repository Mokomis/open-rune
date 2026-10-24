//=============================================================================
// RuneSinglePlayer.
//=============================================================================
class RuneSinglePlayer extends RuneGameInfo;


event playerpawn Login
(
	string Portal,
	string Options,
	out string Error,
	class<playerpawn> SpawnClass
)
{
	if ( DefaultPlayerClass != None )
	{	// Force playerclass for this gametype
		SpawnClass=DefaultPlayerClass;
	}

	return Super.Login(Portal, Options, Error, SpawnClass);
}


function ScoreKill(pawn Killer, pawn Other)
{
	Super.ScoreKill(Killer, Other);
	
	if (Killer.bIsPlayer)
	{
	// the order of these are important (more specific to less specific)
	// its a horrible hack, I know. This should all be on their respective classes.
	
		if ( Other.IsA('SarkConrack') )
			PlayerPawn(Killer).UnlockAchievement( ACH_BOSS_SARK_CONRACK );
		else if ( Other.IsA('DwarfBlack') )
			PlayerPawn(Killer).UnlockAchievement( ACH_BOSS_DARK_DWARF );
		else if ( Other.IsA('SnowBeastTrial') )
			PlayerPawn(Killer).UnlockAchievement( ACH_BOSS_TRIAL_PIT_BEAST );
		else if ( Other.IsA('GiantCrab') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_CRAB, 1 );
		else if ( Other.IsA('TubeStriker') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_TUBESTRIKER, 1 );
		else if ( Other.IsA('Skeleton') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_SKELETON, 1 );
		else if ( Other.IsA('Goblin') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_GOBLIN, 1 );
		else if ( Other.IsA('Zombie') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_DISHONORED, 1 );
		else if ( Other.IsA('HelHound') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_HELHOUNDS, 1 );
		else if ( Other.IsA('Giant') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_FROSTGIANT, 1 );
		else if ( Other.IsA('Viking') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_VIKING, 1 );
		else if ( Other.IsA('SnowBeast') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_SNOWBEAST, 1 );
		else if ( Other.IsA('Dwarf') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_DWARF, 1 );
		else if ( Other.IsA('DwarfMech') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_MECHDWARF, 1 );
		else if ( Other.IsA('SpiderBot') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_SPIDERBOT, 1 );
		else if ( Other.IsA('Sark') )
			PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_SARK, 1 );
		PlayerPawn(Killer).ModifyIntStat( STAT_MONSTERS_TOTAL, 1 );
		if ( PlayerPawn(Killer).bBloodlust )
			PlayerPawn(Killer).ModifyIntStat(STAT_MONSTERS_BERZERK, 1);

	}	
		
}	

