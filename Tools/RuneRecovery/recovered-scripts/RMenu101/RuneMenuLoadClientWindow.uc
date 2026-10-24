class RuneMenuLoadClientWindow extends RuneMenuSlotClientWindow;

var UWindowSmallButton RestartButton;
var UWindowSmallButton LoadAutoButton;

var localized string RestartText;
var localized string RestartHelp;
var localized string LoadLastAutoSaveText;
var localized string LoadLastAutoSaveHelp;

function Created()
{
	local int ButtonWidth, ButtonLeft, ButtonTop, I;

	Super.Created();

	ButtonWidth = WinWidth - 160;
	ButtonLeft = (WinWidth - ButtonWidth)/2;

	ButtonTop = 25 + 25*10;
	RestartButton = UWindowSmallButton(CreateControl(class'UWindowSmallButton', ButtonLeft, ButtonTop, ButtonWidth, 16));
	RestartButton.SetHelpText(RestartHelp);

	ButtonTop += 25;
	LoadAutoButton = UWindowSmallButton(CreateControl(class'UWindowSmallButton', ButtonLeft, ButtonTop, ButtonWidth, 16));
	LoadAutoButton.SetHelpText(LoadLastAutoSaveHelp);

	if (Root != None && RuneRootWindow(Root) != None)
	{
		RuneRootWindow(Root).LoadClient = self;
	}
}

function BeforePaint(Canvas C, float X, float Y)
{
	local int ButtonWidth, ButtonLeft, I;

	Super.BeforePaint(C, X, Y);

	ButtonWidth = WinWidth - 160;
	ButtonLeft = (WinWidth - ButtonWidth)/2;

	RestartButton.SetSize(ButtonWidth, 16);
	RestartButton.WinLeft = ButtonLeft;
	RestartButton.SetText(RestartText@GetLevel().Title);
	
	LoadAutoButton.SetSize( ButtonWidth, 16);
	LoadAutoButton.WinLeft = ButtonLeft;
	LoadAutoButton.SetText(LoadLastAutoSaveText);
}

function Notify(UWindowDialogControl C, byte E)
{
	local int I;
	local int Selection;
	local GameInfo G;
	local bool bIntro;

	G = GetLevel().Game;
	bIntro = G != None && G.IsA('RuneIntro');
	
	Super.Notify(C, E);

	switch(E)
	{
	case DE_Click:
		if ( C == RestartButton )
		{
			if ( !bIntro )
			{
				Root.GetPlayerOwner().ReStartLevel();
				Root.Console.CloseUWindow();
			}
			return;
		}
		if ( C == LoadAutoButton )
		{
			GetPlayerOwner().ClientTravel( "?load=10", TRAVEL_Absolute, false);
			Root.Console.CloseUWindow();
			return;
		}
		

		if ( RuneMenuRaisedButton(C).Text ~= "..Empty.." )
		{
			return;
		}

		for (I=0; I<9; I++)
		{
			if (C == Slots[I])
			{
				Selection = I;
			}
		}

		// Only load single-player levels if in singleplayer and vice-versa
		if(Left(RuneMenuRaisedButton(C).Text, 4) == "Net:")
		{
			if((GetLevel().NetMode != NM_Standalone || GetLevel().Game.bDeathMatch))
			{
				GetLevel().ServerTravel("?load="$Selection, false);
			}
		}
		else if(GetLevel().NetMode == NM_Standalone && !GetLevel().Game.bDeathMatch)
		{
			GetPlayerOwner().ClientTravel( "?load="$Selection, TRAVEL_Absolute, false);
		}

		Root.Console.CloseUWindow();
		break;
	}
}

