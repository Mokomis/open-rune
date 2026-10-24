//=============================================================================
// HeadBallGameReplicationInfo.
//=============================================================================
class HeadBallGameReplicationInfo extends RuneGameReplicationInfo;

var bool bCountingDown;
var bool bGameStarted;
var int RemainingCountdown;
var byte TeamsPlaying[4];	//Teams That Are Currently Playing (i.e. Accounted for in Level).
var byte TeamsReady[4];	//Teams That Are Logged In.
var bool bLimbScoring;

replication
{
	reliable if ( Role == ROLE_Authority )
		bCountingDown, bGameStarted, RemainingCountdown, TeamsPlaying, TeamsReady, bLimbScoring;
}

