//=============================================================================
// HBTeamScoreboard
//=============================================================================
class HBTeamScoreboard extends RuneScoreBoardTeam;

var localized string NoLimbsScore;
var localized string LimbsScore;

var localized string ScoreText;
var localized string DecapitateText;
var localized string DecapitatedText;

function DrawPlayerInfo( canvas Canvas, PlayerReplicationInfo PRI, float XOffset, float YOffset)
{
	local bool bLocalPlayer;
	local PlayerPawn PlayerOwner;
	local float XL,YL;
	local int AwardPos;
	local float TeamScore;

	PlayerOwner = PlayerPawn(Owner);
	bLocalPlayer = (PRI.PlayerName == PlayerOwner.PlayerReplicationInfo.PlayerName);

	if(MyFonts != None)
		Canvas.Font = MyFonts.GetStaticMedFont();
	else
		Canvas.Font = RegFont;

	if (PRI.Team < 4)
		TeamScore = RuneGameReplicationInfo(PlayerOwner.GameReplicationInfo).Teams[PRI.Team].Score;
	else
		TeamScore = 0;

	// Draw Ready
	if (PRI.bReadyToPlay)
	{
		Canvas.StrLen("R ", XL, YL);
		Canvas.SetPos(Canvas.ClipX*0.1-XL, YOffset);
		Canvas.DrawText(ReadyText, false);
	}

	Canvas.DrawColor = GetTeamColor(PRI.Team);
	if (!bLocalPlayer)
	{
		Canvas.DrawColor.R = byte(float(Canvas.DrawColor.R) * 0.9);
		Canvas.DrawColor.G = byte(float(Canvas.DrawColor.G) * 0.9);
		Canvas.DrawColor.B = byte(float(Canvas.DrawColor.B) * 0.9);
	}

	// Draw Name
	if (PRI.bAdmin)	
	{
		if(MyFonts != None)
			Canvas.Font = MyFonts.GetStaticSmallFont();
		else
			Canvas.Font = Font'SmallFont';
	}
	else
	{	
		if(MyFonts != None)
			Canvas.Font = MyFonts.GetStaticMedFont();
		else
			Canvas.Font = RegFont;
	}

	Canvas.SetPos(Canvas.ClipX*0.13, YOffset);
	Canvas.DrawText(PRI.PlayerName, false);
	
	if(MyFonts != None)
		Canvas.Font = MyFonts.GetStaticMedFont();
	else
		Canvas.Font = RegFont;

	// Draw Score
	Canvas.SetPos(Canvas.ClipX*0.4, YOffset);
	Canvas.DrawText(int(PRI.Score), false);

	// Draw Deaths (by Head-Loss)
	Canvas.SetPos(Canvas.ClipX*0.5, YOffset);
	Canvas.DrawText(int(PRI.Deaths), false);

	// Awards (Heads Cut)
	Canvas.SetPos(Canvas.ClipX*0.8, YOffset);
	Canvas.DrawText(PRI.HeadKills, false);

	if (Canvas.ClipX > 512 && Level.Netmode != NM_Standalone)
	{
		// Draw Ping
		Canvas.SetPos(Canvas.ClipX*0.7, YOffset);
		Canvas.DrawText(PRI.Ping, false);

		// Packetloss

		if(MyFonts != None)
			Canvas.Font = MyFonts.GetStaticMedFont();
		else
			Canvas.Font = RegFont;

		Canvas.DrawColor = WhiteColor;
	}

	if(MyFonts != None)
		Canvas.Font = MyFonts.GetStaticMedFont();
	else
		Canvas.Font = RegFont;
}

function DrawHeader( canvas Canvas )
{
	local GameReplicationInfo GRI;
	local float XL, YL;
	local float YOffset;
	local PlayerPawn PlayerOwner;

	Canvas.DrawColor = GreenColor;
	PlayerOwner = PlayerPawn(Owner);
	Canvas.StrLen("TEST", XL, YL);
	YOffset = 6*YL;

	GRI = PlayerOwner.GameReplicationInfo;

	Canvas.SetPos(0, YOffset);

	if(Level.Netmode != NM_StandAlone)
	{
		Canvas.bCenter = true;
		Canvas.DrawText(GRI.ServerName, false);
		Canvas.bCenter = false;
	}

	YOffset += YL * 2;

	if (Canvas.ClipX > 500)
	{
		
		// Left Column
		Canvas.SetPos(0.1*Canvas.ClipX, YOffset);
		Canvas.DrawText(MapTitleMsg$Level.Title, true);
		YOffset += YL;

		Canvas.SetPos(0.1*Canvas.ClipX, YOffset);
		Canvas.DrawText("Author: "$Level.Author, true);
		YOffset += YL;

		if (Level.IdealPlayerCount != "")
		{
			Canvas.SetPos(0.1*Canvas.ClipX, YOffset);
			Canvas.DrawText(IdealPlayerCountMsg$Level.IdealPlayerCount, true);
			YOffset += YL;
		}

		// Right Column
		YOffset = 8*YL;
		if (Level.Netmode != NM_StandAlone)
		{
			if(HeadBallGameReplicationInfo(GRI).bLimbScoring)
				Canvas.DrawTextRightJustify(LimbsScore, 0.9*Canvas.ClipX, YOffset);
			else
				Canvas.DrawTextRightJustify(NoLimbsScore, 0.9 * Canvas.ClipX, YOffset);
		
			YOffset += YL;
		}

		Canvas.DrawTextRightJustify(GameTypeMsg$GRI.GameName, 0.9*Canvas.ClipX, YOffset);
		YOffset += YL;

		Canvas.DrawTextRightJustify(GRI.NumPlayers$NumPlayersMsg, 0.9*Canvas.ClipX, YOffset);
		YOffset += 2*YL;

		Canvas.SetPos(0.0, YOffset);
	}
}

function DrawTableHeadings( canvas Canvas)
{
	local float XL, YL;
	local float YOffset;

	Canvas.DrawColor = GoldColor;
	Canvas.StrLen("00", XL, YL);
	YOffset = Canvas.CurY;

	// Name
	Canvas.SetPos(Canvas.ClipX*0.13, YOffset);
	Canvas.DrawText(NameText, false);

	// Score
	Canvas.SetPos(Canvas.ClipX*0.4, YOffset);
	Canvas.DrawText(ScoreText, false);

	// Draw Deaths
	Canvas.SetPos(Canvas.ClipX*0.5, YOffset);
	Canvas.DrawText(DecapitatedText, false);

	// Draw Awards
	Canvas.SetPos(Canvas.ClipX*0.8, YOffset);
	Canvas.DrawText(DecapitateText, false);

	if (Canvas.ClipX > 512)
	{
		// Ping
		Canvas.SetPos(Canvas.ClipX*0.7, YOffset);
		Canvas.DrawText(PingText, false);
	}

	// Draw seperator
	YOffset += YL*1.25;
	Canvas.DrawColor = WhiteColor;
	Canvas.SetPos(Canvas.ClipX*0.1, YOffset);
	Canvas.DrawTile(Seperator, Canvas.ClipX*0.8, YL*0.5, 0, 0, Seperator.USize, Seperator.VSize);
	YOffset += YL*0.75;
	Canvas.SetPos(Canvas.ClipX*0.1, YOffset);
}

