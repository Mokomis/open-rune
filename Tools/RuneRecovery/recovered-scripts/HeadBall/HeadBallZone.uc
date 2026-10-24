class HeadBallZone extends ZoneInfo;

var() byte TeamNumber;
var() int ScoreAmount;
var() bool bTeamBonus;
var() bool bTeamOnly;
var() int TeamBonusScore;
var() bool bRestoreHealth;

event ActorEntered( actor Other )
{
	local Pawn aPawn;
	local Weapon aWeapon;
	
	if(Other.IsA('Pawn'))
	{
		aPawn = Pawn(Other);
		if(aPawn != None)
		{
			aPawn.KilledBy(None);
		}
		return;	
	}

	else if (Other.IsA('Head'))
	{
		aWeapon = Weapon(Other);
		if(aWeapon != None && aWeapon.LastThrower != None)
		{
			aPawn = Pawn(aWeapon.LastThrower);

			if((aPawn != None) && aPawn.bIsPlayer)
			{	
				if(bTeamBonus && aPawn.PlayerReplicationInfo.Team == TeamNumber)
					HeadBallGame(Level.Game).ScoreHead(aPawn, TeamBonusScore, bRestoreHealth);
				
				else if(bTeamOnly && aPawn.PlayerReplicationInfo.Team == TeamNumber)
					HeadBallGame(Level.Game).ScoreHead(aPawn, ScoreAmount, bRestoreHealth);

				else if(!bTeamOnly)
					HeadBallGame(Level.Game).ScoreHead(aPawn, ScoreAmount, bRestoreHealth);		
			}
		}
		
		Other.Destroy();
	}
	else if(Other.IsA('LimbWeapon') && HeadBallGame(Level.Game).bLimbsScore)  
	{
		aWeapon = Weapon(Other);

		if(aWeapon != None && aWeapon.LastThrower != None)
		{
			aPawn = Pawn(aWeapon.LastThrower);
			if((aPawn != None) && aPawn.bIsPlayer)
				HeadBallGame(Level.Game).ScoreLimb(aPawn);
		}
	
		Other.Destroy();
	}
	else
		Other.Destroy();	//Destroy any strange objects entering (so don't block)
}

