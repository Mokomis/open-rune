//=============================================================================
// RuneGameInfo.
//=============================================================================
class RuneGameInfo extends GameInfo;


var localized string GenericDiedMessage;

function StartPlayer(PlayerPawn Other)
{
	if( Level.NetMode==NM_DedicatedServer || Level.NetMode==NM_ListenServer || !bRestartLevel )
		Other.GotoState(Other.PlayerRestartState);
	else {
		if ( RunePlayer(Other).bCheckpointSave )
		{
			Other.ClientTravel( "?load=10", TRAVEL_Absolute, true ); // RC: Reload last checkpoint -- TODO: Check that checkpoint is valid?
		}
		else
		{
			Other.ClientTravel( "?restart", TRAVEL_Relative, false ); // RC: previous version just reloaded the current level 
		}
	}
}


function bool RestartPlayer( pawn aPlayer )
{
	local RunePlayer rPlayer;
	local bool retval;

	retval = Super.RestartPlayer(aPlayer);

	rPlayer = RunePlayer(aPlayer);
	if (rPlayer!=None)
	{
		rPlayer.OldCameraStart = rPlayer.Location;
		rPlayer.OldCameraStart.Z += rPlayer.CameraHeight;
		rPlayer.CurrentDist = rPlayer.CameraDist;
		rPlayer.LastTime = 0;
		rPlayer.CurrentTime = 0;
		rPlayer.CurrentRotation = rPlayer.Rotation;
	}

	return retval;
}


//
// Default death message.
//
static function string KillMessage( name damageType, pawn killer )
{
	return default.GenericDiedMessage;
}


