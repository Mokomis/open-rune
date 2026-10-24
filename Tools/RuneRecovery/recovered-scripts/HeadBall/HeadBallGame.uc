//=============================================================================
// HeadBallGame.
//=============================================================================
class HeadBallGame expands TeamGame;

var() config int CountdownMax;
var() config bool bEvenTeams;
var() config bool bAutoPickupHead;
var() config bool bLimbsScore;

var localized string TeamLoginMessage;

var bool bGameStarted;
var bool bCountingDown;
var byte TeamReady[4];
var byte TeamRequired[4];
var int CountTimer;
var sound HeadScoreSound[3];
var sound CountDownSound[3];
var sound StartSound[3];
var sound EndSound[3];
var sound CrowdCheerSound[3];
var sound CrowdBooSound[3];

//==============================================================
//
// PostBeginPlay
//
//==============================================================
function PostBeginPlay()
{
	local int i;
	local NavigationPoint N;

	for(N = Level.NavigationPointList; N != None; N = N.nextNavigationPoint)
	{
		if(N.IsA('PlayerStart'))
			PlayerStart(N).bTeamOnly = True;
	}

	Super.PostBeginPlay();
/*
	for(i = 0; i < 4; i++)
	{
		TeamSupported[i] = 0;
	}

	for ( N = Level.NavigationPointList; N != None; N = N.nextNavigationPoint )
	{
		if (N.IsA('PlayerStart'))
			TeamSupported[PlayerStart(N).TeamNumber] = 1;
	}
*/
	if(!bLimbsScore)
		bAllowLimbSever = false;

	HeadBallGameReplicationInfo(GameReplicationInfo).bLimbScoring = bLimbsScore;
}

//==============================================================
//
// StartGame
//
//==============================================================
function StartGame()
{
	local Pawn aPawn;

	BroadcastLocalizedMessage(class'HBStartGameMessage');
	RemainingTime = 60 * TimeLimit;
	HeadBallGameReplicationInfo(GameReplicationInfo).bGameStarted = true;
	HeadBallGameReplicationInfo(GameReplicationInfo).bCountingDown = false;
	HeadBallGameReplicationInfo(GameReplicationInfo).bStopCountDown = false;

	GameReplicationInfo.RemainingTime = RemainingTime;
	bGameStarted = true;
	bCountingDown = false;	
}

//==============================================================
//
// ScoreHead
//
//==============================================================
function ScoreHead(Pawn Scorer, int ScoreAmount, bool bRestoreHealth)
{
	local int i;
	local Pawn P;
	local PlayerPawn Player;

	if(Scorer.IsA('PlayerPawn') && bGameStarted)
	{
		Scorer.PlayerReplicationInfo.Score += ScoreAmount;
		Teams[Scorer.PlayerReplicationInfo.Team].Score += ScoreAmount;	
		BroadcastLocalizedMessage(class'HBScoredMessage', ScoreAmount, Scorer.PlayerReplicationInfo);
		
		for(P=Level.PawnList; P != None; P = P.NextPawn)
		{	
			Player = PlayerPawn(P);
			if(Player != None)
			{
				if(Player.PlayerReplicationInfo.Team == Scorer.PlayerReplicationInfo.Team)
				{
					Player.ClientPlaySound(HeadScoreSound[0]);
				}
				else
				{
					Player.ClientPlaySound(CrowdBooSound[0]);
				}
			}//End(Player!=None)
		}
		
		if(bRestoreHealth)
		{
			Scorer.Health = Scorer.MaxHealth;

			// Restore body parts
			if(Scorer.BodyPartMissing(BODYPART_LARM1))
				Scorer.RestoreBodyPart(BODYPART_LARM1);
			if(Scorer.BodyPartMissing(BODYPART_RARM1))
				Scorer.RestoreBodyPart(BODYPART_RARM1);

			// Restore health of bodyparts (must be after restoring limbs)
			for(i = 0; i < NUM_BODYPARTS; i++)
				Scorer.BodyPartHealth[i] = Scorer.Default.BodyPartHealth[i];
		}

		if ( (GoalTeamScore > 0) && (Teams[Scorer.PlayerReplicationInfo.Team].Score >= GoalTeamScore) )
			EndGame("Team Score Limit");
	}

}

//==============================================================
//
// ScoreLimb
//
//==============================================================
function ScoreLimb(Pawn Scorer)
{
	if(Scorer.IsA('PlayerPawn') && bLimbsScore && bGameStarted)
	{
		Scorer.PlayerReplicationInfo.Score += 1;
		Teams[Scorer.PlayerReplicationInfo.Team].Score += 1;
		BroadcastLocalizedMessage(class'HBLimbScoreMessage', , Scorer.PlayerReplicationInfo);
		PlayLimbScoreSound();

		if((GoalTeamScore > 0) && (Teams[Scorer.PlayerReplicationInfo.Team].Score >= GoalTeamScore))
			EndGame("Team Score Limit");
	}
}

//==============================================================
//
// Timer
//
//==============================================================
function Timer()
{
	Super(GameInfo).Timer();	//Skip Team and Multiplayer Timers...

	if(bGameStarted && TimeLimit > 0)
	{
		RemainingTime--;
		GameReplicationInfo.RemainingTime = RemainingTime;
		if(RemainingTime % 60 == 0)
			GameReplicationInfo.RemainingMinute = RemainingTime;

		if(RemainingTime == 5)
			PlayLastSecondsSound();
		
		if(RemainingTime <= 0)
		{
			NotifyEndGame();
			bGameStarted=false;
			bGameEnded=true;
			EndGame("Time Limit");
		}
	}
	else if(bGameEnded)
	{
		RemainingTime--;
		if(RemainingTime < -7)
			RestartGame();
	}

	else if(bCountingDown)
	{
		CountTimer--;
		
		if(CountTimer == 0)
		{
			PlayGameStarting();
			StartGame();
			HeadBallGameReplicationInfo(GameReplicationInfo).RemainingCountdown = 0;
		}
		else
			HeadBallGameReplicationInfo(GameReplicationInfo).RemainingCountdown = CountTimer;
	}
}

//==============================================================
//
// IsRelevant
//
//==============================================================
function bool IsRelevant( actor Other )
{
	local Pawn aPawn;

	if(Other.IsA('Carcass'))
	{
		Other.Default.LifeSpan = 20.0;
		Other.LifeSpan = Other.Default.LifeSpan;
	}
	else if(Other.IsA('Head'))
	{
		Head(Other).Default.ExpireTime = 40.0;
		Head(Other).ExpireTime = Head(Other).Default.ExpireTime;

		//HOV: Display message any time a head is spawned into level
		BroadcastLocalizedMessage(class'HBHeadCutMessage');
	}

	return Super.IsRelevant(Other);
}

//==============================================================
//
// StartTheCountdown
//
//==============================================================
function StartTheCountdown()
{
	if(bGameStarted || bCountingDown)
		return;

	if(CountdownMax <= 0)
	{
		StartGame();
		return;
	}

	CountTimer = CountdownMax;
	bCountingDown = true;
	HeadBallGameReplicationInfo(GameReplicationInfo).bCountingDown = true;
	BroadcastLocalizedMessage(class'HBPreStartMessage', CountdownMax);
}

//==============================================================
//
// LoginTeam
//
//==============================================================
function LoginTeam(Pawn Instigator)
{
	local int i;

	if(bGameStarted)
		return;

	if(Instigator.IsA('PlayerPawn'))
	{
		BroadcastMessage(Instigator.PlayerReplicationInfo.TeamName$TeamLoginMessage, true);
		TeamReady[Instigator.PlayerReplicationInfo.Team] = 1;
		HeadBallGameReplicationInfo(GameReplicationInfo).TeamsReady[Instigator.PlayerReplicationInfo.Team] = 1;
	}

	if(CheckTeamsReady())
		StartTheCountdown();
}

//==============================================================
//
// CheckTeamsReady
//
//==============================================================
function bool CheckTeamsReady()
{
	local int i;

	for(i=0; i < MaxTeams; i++)
	{
		if(TeamReady[i] == 0 && TeamRequired[i] == 1)
			return false;
	}
	return true;
}

//==============================================================
//
// Login
//
//==============================================================
function playerpawn Login(string Portal, string Options, out string Error, class<playerpawn> SpawnClass)
{
	local PlayerPawn newPlayer;
	local NavigationPoint StartSpot;
	local int newTeam, s;

	newPlayer = Super.Login(Portal, Options, Error, SpawnClass);
	if ( newPlayer == None)
		return None;

	//Fix for Team Switch problem
	newTeam = newPlayer.PlayerReplicationInfo.Team;
	s = FindSmallestTeam();

	//if(bEvenTeams && newPlayer.PlayerReplicationInfo.Team != FindSmallestTeam())
	if(TeamSupported[newTeam] == 0 ||(bEvenTeams && (newTeam == 255 || Teams[newTeam].Size > Teams[s].Size)))
	{
		ChangeTeam(newPlayer, FindSmallestTeam());
		StartSpot = FindPlayerStart(newPlayer, newPlayer.PlayerReplicationInfo.Team, Portal);
		if ( StartSpot != None )
		{
			newPlayer.SetLocation(StartSpot.Location);
			newPlayer.SetRotation(StartSpot.Rotation);
			newPlayer.ViewRotation = StartSpot.Rotation;
			newPlayer.ClientSetRotation(newPlayer.Rotation);
			StartSpot.PlayTeleportEffect(newPlayer, true);
		}
	}

	if(bAutoPickupHead)
	{
		if(newPlayer.AnimProxy != None)
			newPlayer.AnimProxy.Destroy();

		newPlayer.AnimProxy = spawn(class'HBPlayerProxy', newPlayer);
	}


	newPlayer.MaxHealth = 200;
	newPlayer.Health = newPlayer.MaxHealth;

	return newPlayer;
}

//==============================================================
//
// Logout
//
//==============================================================
function Logout( pawn Exiting )
{
	Super.Logout(Exiting);

	if(Exiting.PlayerReplicationInfo != None)
	{
		if ( Exiting.PlayerReplicationInfo.TeamName != "" )
		{
		
			//Teams[Exiting.PlayerReplicationInfo.Team].Size--;
			if(Teams[Exiting.PlayerReplicationInfo.Team].Size <= 0)
			{
				TeamRequired[Exiting.PlayerReplicationInfo.Team] = 0;
			}
		}
	}	

	if(CheckTeamsReady())
		StartTheCountdown();
}

//==============================================================
//
// Killed
//
//==============================================================
function Killed(pawn killer, pawn Other, name damageType)
{
	//NOTE: Cannot call Super, since Super will register a score-kill for each kill...
	if(damageType == 'Decapitated')
	{
		if(killer.PlayerReplicationInfo != None && Other.PlayerReplicationInfo != None)
		{
			killer.PlayerReplicationInfo.HeadKills++;
			Other.PlayerReplicationInfo.Deaths += 1.0f;
		}

		//BroadcastLocalizedMessage(class'HBHeadCutMessage');
	}
}


//==============================================================
//
// RestartPlayer
//
//==============================================================
function bool RestartPlayer( pawn aPlayer )	
{
	local RunePlayer rPlayer;
	local bool foundStart;

	foundStart = Super.RestartPlayer(aPlayer);
	
	aPlayer.MaxHealth = 200;	
	aPlayer.Health = 200;		
	
	return foundStart;
}

//==============================================================
//
// FindSmallestTeam
//
//==============================================================
function int FindSmallestTeam()
{
	local teaminfo SmallTeam;
	local int i, s;


	for(i=0; i < MaxTeams; i++)
	{
		if(TeamSupported[i] == 1 && (SmallTeam == None || Teams[i].Size < SmallTeam.Size))
		{
			s = i;
			SmallTeam = Teams[i];
		}
	}

	return s;
}


//==============================================================
//
// ChangeTeam
//
//==============================================================
function bool ChangeTeam(Pawn Other, int NewTeam)
{
	local int i, s;
	local pawn APlayer;
	local teaminfo SmallestTeam, OldTeam;
	local string SkinName, FaceName;

	s = FindSmallestTeam();
		//Save the Players Old Team (if valid)
	if(Other.PlayerReplicationInfo.Team >= 0 && Other.PlayerReplicationInfo.Team < MaxTeams)
		OldTeam = Teams[Other.PlayerReplicationInfo.Team];
	
	if(TeamSupported[NewTeam] == 0 && OldTeam != None)
		return false;

	//If requesting a team other than supported (also keep in bounds) - give smallest team
	if(NewTeam < 0 || NewTeam >= MaxTeams || TeamSupported[NewTeam] != 1)
		NewTeam = s;
	else
	{		//If EvenTeams AND Team is not empty 
		if(bEvenTeams && Teams[NewTeam].Size != 0)
		{
			if(OldTeam != None && ((OldTeam.Size - 1) < Teams[NewTeam].Size))
			{
				return false;
			}
			else if(OldTeam == None && (Teams[s].Size < Teams[NewTeam].Size))
			{
				NewTeam = s;	//Don't return false, because Player can't connect then.
			}
		}
	}

	//Simply allow a Spectator to switch at this time
	if (Other.IsA('Spectator'))
	{
		Other.PlayerReplicationInfo.Team = NewTeam;
		Other.PlayerReplicationInfo.TeamName = Teams[NewTeam].TeamName;
		return true;
	}
											
	if (Other.PlayerReplicationInfo.Team == NewTeam || bNoTeamChanges)
		return false;
	
	//Going to allow them to change....
	if ( Other.PlayerReplicationInfo.TeamName != "" )
	{
		Teams[Other.PlayerReplicationInfo.Team].Size--;
		if(Teams[Other.PlayerReplicationInfo.Team].Size <= 0)
		{
			HeadBallGameReplicationInfo(GameReplicationInfo).TeamsPlaying[Other.PlayerReplicationInfo.Team] = 0;
			TeamRequired[Other.PlayerReplicationInfo.Team] = 0;
		}
	}

	for( i=0; i<MaxTeams; i++ )
	{
		if ( i == NewTeam )
		{
			if (Teams[i].Size < MaxTeamSize)
			{
				AddToTeam(i, Other);
				TeamRequired[i] = 1;
				HeadBallGameReplicationInfo(GameReplicationInfo).TeamsPlaying[i] = 1;
				return true;
			}
			else 
				break;
		}
	}

	//If failed adding because MaxTeamSize, simply find the smallest and add no-matter what
	NewTeam = FindSmallestTeam();
	AddToTeam(NewTeam, Other);
	TeamRequired[NewTeam] = 1;
	HeadBallGameReplicationInfo(GameReplicationInfo).TeamsPlaying[NewTeam] = 1;

	if(CheckTeamsReady())
				StartTheCountdown();

	return true;
}

//==============================================================
//
// ReduceDamage
//
//==============================================================
function ReduceDamage( out int BluntDamage, out int SeverDamage, name DamageType, pawn injured, pawn instigatedBy )
{
	if(bGameStarted)
		Super.ReduceDamage(BluntDamage, SeverDamage, DamageType, injured, instigatedBy);
	else
	{
		if(DamageType == 'fell' || DamageType == 'crushed' || DamageType == 'Special')
			Super.ReduceDamage(BluntDamage, SeverDamage, DamageType, injured, instigatedBy);
		else
		{		//No Killing Before Game Starts
			BluntDamage = 0;
			SeverDamage = 0;
		}
	}		
}


//==============================================================
//
// PlayLastSecondsSound
//
//==============================================================
function PlayLastSecondsSound()
{
	local Pawn P;
	local PlayerPawn Player;

	for(P=Level.PawnList; P != None; P = P.NextPawn)
	{
		Player = PlayerPawn(P);
		if(Player != None)
			Player.ClientPlaySound(CountDownSound[0]);
	}
}

//==============================================================
//
// PlayLimbScoreSound
//
//==============================================================
function PlayLimbScoreSound()
{
	local Pawn P;
	local PlayerPawn Player;

	for(P=Level.PawnList; P != None; P=P.NextPawn)
	{
		Player = PlayerPawn(P);
		if(Player != None)
			Player.ClientPlaySound(CrowdCheerSound[0]);
	}

}

//==============================================================
//
// PlayGameStarting
//
//==============================================================
function PlayGameStarting()
{
	local Pawn P;
	Local PlayerPawn Player;

	for(P=Level.PawnList; P != None; P=P.NextPawn)
	{
		Player = PlayerPawn(P);
		if(Player != None)
			Player.ClientPlaySound(StartSound[0]);
	}
}

//==============================================================
//
// NotifyEndGame
//
//==============================================================
function NotifyEndGame()
{
	local Pawn P;
	local PlayerPawn Player;
	
	for(P=Level.PawnList; P != None; P=P.NextPawn)
	{
		Player = PlayerPawn(P);
		if(Player != None)
			Player.ClientPlaySound(EndSound[0]);
	}
}

simulated function Debug(Canvas canvas, int mode)
{
	local int x;
	
	for(x = 0; x < 4; x++)
	{
		if(TeamReady[x] == 1 && TeamRequired[x] == 1) 
			Canvas.DrawText(Teams[x].TeamName $ "-->Required && Ready");
		else if(TeamReady[x] == 1)
			Canvas.DrawText(Teams[x].TeamName $ "-->Ready");
		else if(TeamRequired[x] == 1)
			Canvas.DrawText(Teams[x].TeamName $ "-->Required");
		else
			Canvas.DrawText(Teams[x].TeamName $ "-->Unused");

		Canvas.Cury -= 8;
	}
}

//==============================================================
//
// DefaultProperties
//
//==============================================================
