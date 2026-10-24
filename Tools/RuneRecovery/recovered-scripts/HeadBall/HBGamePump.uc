class HBGamePump extends Pump;

var () byte TeamNumber;
var () bool bAdminOverride;

function bool CanBeUsed(Actor Other)
{
	local Pawn aPawn;

	if(Super.CanBeUsed(Other))
	{
		aPawn = Pawn(Other);
		if(aPawn != None && aPawn.IsA('PlayerPawn'))
		{
			if(aPawn.PlayerReplicationInfo.Team == TeamNumber && !bAdminOverride)
				return true;
			else
				if(bAdminOverride && aPawn.PlayerReplicationInfo.bAdmin)
					return true;
		}

	}

	return false;
	
}

function Fired(Actor Other)
{
	local Pawn aPawn;

	Super.Fired(Other);
	aPawn = Pawn(Other);

	if(aPawn != None)
	{
		if(bAdminOverride && aPawn.PlayerReplicationInfo.bAdmin)
		{
			HeadBallGame(Level.Game).StartTheCountdown();
			return;
		}

		HeadBallGame(Level.Game).LoginTeam(aPawn);	
	}

}

