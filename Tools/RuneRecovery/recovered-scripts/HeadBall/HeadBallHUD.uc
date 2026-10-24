//=============================================================================
// HeadBallHUD.
//=============================================================================
class HeadBallHUD extends RuneHUD;

#exec TEXTURE IMPORT NAME=ScoreRed FILE=Textures\Scoreplate_Red.pcx MIPS=OFF FLAGS=2
#exec TEXTURE IMPORT NAME=ScoreBlue FILE=Textures\Scoreplate_Blue.pcx MIPS=OFF FLAGS=2
#exec TEXTURE IMPORT NAME=ScoreGreen FILE=Textures\Scoreplate_Green.pcx MIPS=OFF FLAGS=2
#exec TEXTURE IMPORT NAME=ScoreGold FILE=Textures\Scoreplate_Gold.pcx MIPS=OFF FLAGS=2

var Texture TeamIcons[4];

simulated function DrawFragCount(canvas Canvas, int x, int y)
{
	local float textwidth, textheight;
	local int score, fraglimit;
	local string text;
	local PlayerPawn PlayerOwner;
	local int timeleft;
	local HeadBallGameReplicationInfo HBGameInfo;

	PlayerOwner = PlayerPawn(Owner);

	if(PlayerOwner == None || PlayerOwner.GameReplicationInfo==None)
		return;

	HBGameInfo = HeadBallGameReplicationInfo(PlayerOwner.GameReplicationInfo);
	if(HBGameInfo == None)
		return;

	if(!HBGameInfo.bGameStarted)
	{
		timeleft = HBGameInfo.RemainingCountdown;
		Canvas.Font = Canvas.LargeFont;
		if(timeleft <= 5)
			Canvas.SetColor(255,0,0);
		Canvas.DrawTextRightJustify(":"$TwoDigitString(timeleft), X, Y);
		Canvas.SetColor(255,255,255);
		return;
	}

	if(PlayerOwner.PlayerReplicationInfo.Team < 4)
		score = RuneGameReplicationInfo(PlayerOwner.GameReplicationInfo).Teams[PlayerOwner.PlayerReplicationInfo.Team].Score;

	if (RuneGameReplicationInfo(PlayerOwner.GameReplicationInfo) != None && 
		RuneGameReplicationInfo(PlayerOwner.GameReplicationInfo).FragLimit > 0)
	{
		
		fraglimit= RuneGameReplicationInfo(PlayerOwner.GameReplicationInfo).FragLimit;
		if (score == fraglimit-1)
			Canvas.SetColor(255,0,0);
		text = score$"/"$fraglimit$" ";
	}
	else
	{
		text = score$" ";
	}
	Canvas.Font = Canvas.LargeFont;
	Canvas.DrawTextRightJustify(text, X, Y);
	Canvas.SetColor(255,255,255);
}

simulated function PostRender(canvas Canvas)
{
	local PlayerPawn thePlayer;
	local HeadBallGameReplicationInfo HBInfo;
	local int x, y, i;

	Super.PostRender(Canvas);
	
	thePlayer = PlayerPawn(Owner);
		
	if(thePlayer == None || thePlayer.RendMap == 0 || HudMode == 0 || thePlayer.bShowMenu || thePlayer.bShowScores)
		return;

	DrawTeamScores(Canvas);
}

function DrawTeamScores(canvas Canvas)
{
	local PlayerPawn thePlayer;
	local HeadBallGameReplicationInfo HBInfo;
	local int x, y, i;
	local int curY;
	local float scale;

	thePlayer = PlayerPawn(Owner);

	HBInfo = HeadBallGameReplicationInfo(thePlayer.GameReplicationInfo);
	if(HBInfo == None)
		return;

	scale = HudScale * 0.6;
	curY = Canvas.ClipY * 0.1;

	Canvas.Font = Canvas.SmallFont;
	Canvas.SetColor(255,255,255);

	for(i = 0; i < 4; i++)
	{
		if(HBInfo.TeamsPlaying[i] != 0)
		{
			Canvas.SetPos(Canvas.ClipX * 0.9, curY);
			SetHUDFade(Canvas, 0.5);
			Canvas.DrawIcon(TeamIcons[i], scale);

			Canvas.Style = ERenderStyle.STY_Normal;		
			Canvas.DrawColor.R = 255;
			Canvas.DrawColor.G = 255;
			Canvas.DrawColor.B = 255;

			Canvas.SetPos(Canvas.ClipX * 0.9 + (TeamIcons[i].VSize * scale * 0.4), curY + (TeamIcons[i].VSize * scale * 0.5));

			if(HBInfo.TeamsReady[i] == 0 && !HBInfo.bGameStarted)
				Canvas.DrawText("--");
			else
				Canvas.DrawText(TwoDigitString(HBInfo.Teams[i].Score));

			curY += TeamIcons[i].VSize * (scale) * 1.2;
		}
	}
}

