class HeadBallMenuRulesBase extends RuneMenuPageWindow;

var RuneMenuServerClientWindow ServerParent;

var bool Initialized;

// Score Limit
var UWindowEditControl FragEdit;
var localized string FragText;
var localized string FragHelp;

// Time Limit
var UWindowEditControl TimeEdit;
var localized string TimeText;
var localized string TimeHelp;

// Countdown Timer
var UWindowEditControl CountdownEdit;
var localized string CountdownText;
var localized string CountdownHelp;

// Even Teams
var UWindowCheckbox EvenTeamsCheck;
var localized string EvenTeamsText;
var localized string EvenTeamsHelp;

// Pickup Heads (AUTO)
var UWindowCheckbox PickupHeadsCheck;
var localized string PickupHeadsText;
var localized string PickupHeadsHelp;

// Limbs Score
var UWindowCheckbox LimbsScoreCheck;
var localized string LimbsScoreText;
var localized string LimbsScoreHelp;

// Max Players
var UWindowEditControl MaxPlayersEdit;
var localized string MaxPlayersText;
var localized string MaxPlayersHelp;

var UWindowEditControl MaxSpectatorsEdit;
var localized string MaxSpectatorsText;
var localized string MaxSpectatorsHelp;

// Weapons Stay
var UWindowCheckbox WeaponsCheck;
var localized string WeaponsText;
var localized string WeaponsHelp;

var float ControlOffset;
var bool bControlRight;

function Created()
{
	local int S;
	local int ControlWidth, ControlLeft, ControlRight;
	local int CenterWidth, CenterPos, ButtonWidth, ButtonLeft;

	Super.Created();

	ControlWidth = WinWidth/2.5;
	ControlLeft = (WinWidth/2 - ControlWidth)/2;
	ControlRight = WinWidth/2 + ControlLeft;

	CenterWidth = (WinWidth/4)*3;
	CenterPos = (WinWidth - CenterWidth)/2;

	ButtonWidth = WinWidth - 140;
	ButtonLeft = WinWidth - ButtonWidth - 40;

	ServerParent = RuneMenuServerClientWindow(GetParent(class'RuneMenuServerClientWindow'));
	if (ServerParent == None)
		Log("Error: RuneMenuRulesBase without RuneMenuServerClientWindow parent.");

	// Frag Limit
	FragEdit = UWindowEditControl(CreateControl(class'UWindowEditControl', ControlLeft, ControlOffset, ControlWidth, 1));
	FragEdit.SetText(FragText);
	FragEdit.SetHelpText(FragHelp);
	FragEdit.SetFont(F_Normal);
	FragEdit.SetNumericOnly(True);
	FragEdit.SetMaxLength(3);
	FragEdit.Align = TA_Left;
	ControlOffset += 25;

	// Countdown Time
	CountdownEdit = UWindowEditControl(CreateControl(class'UWindowEditControl', ControlRight, ControlOffset, ControlWidth, 1));
	CountdownEdit.SetText(CountdownText);
	CountdownEdit.SetHelpText(CountdownHelp);
	CountdownEdit.SetFont(F_Normal);
	CountdownEdit.SetNumericOnly(True);
	CountdownEdit.SetMaxLength(2);
	CountdownEdit.Align = TA_Left;
	CountdownEdit.SetDelayedNotify(True);
	ControlOffset += 25;

	//Even Teams
	EvenTeamsCheck = UWindowCheckbox(CreateControl(class'UWindowCheckbox', ControlLeft, ControlOffset, ControlWidth, 1));
	EvenTeamsCheck.SetText(EvenTeamsText);
	EvenTeamsCheck.SetHelpText(EvenTeamsHelp);
	EvenTeamsCheck.SetFont(F_Normal);
	EvenTeamsCheck.bChecked = Class<HeadBallGame>(ServerParent.GameClass).Default.bEvenTeams;
	EvenTeamsCheck.Align = TA_Left;
	ControlOffset += 25;

	//Auto-pickup Heads
	PickupHeadsCheck = UWindowCheckbox(CreateControl(class'UWindowCheckbox', ControlRight, ControlOffset, ControlWidth, 1));
	PickupHeadsCheck.SetText(PickupHeadsText);
	PickupHeadsCheck.SetHelpText(PickupHeadsHelp);
	PickupHeadsCheck.SetFont(F_Normal);
	PickupHeadsCheck.bChecked = Class<HeadBallGame>(ServerParent.GameClass).Default.bAutoPickupHead;
	PickupHeadsCheck.Align = TA_Left;
	ControlOffset += 25;

	//Limbs Score
	LimbsScoreCheck	= UWindowCheckbox(CreateControl(class'UWindowCheckbox', ControlLeft, ControlOffset, ControlWidth, 1));
	LimbsScoreCheck.SetText(LimbsScoreText);
	LimbsScoreCheck.SetHelpText(LimbsScoreHelp);
	LimbsScoreCheck.SetFont(F_Normal);
	LimbsScoreCheck.bChecked = Class<HeadBallGame>(ServerParent.GameClass).Default.bLimbsScore;
	LimbsScoreCheck.Align = TA_Left;
	ControlOffset += 25;

	// Time Limit
	TimeEdit = UWindowEditControl(CreateControl(class'UWindowEditControl', ControlRight, ControlOffset, ControlWidth, 1));
	TimeEdit.SetText(TimeText);
	TimeEdit.SetHelpText(TimeHelp);
	TimeEdit.SetFont(F_Normal);
	TimeEdit.SetNumericOnly(True);
	TimeEdit.SetMaxLength(3);
	TimeEdit.Align = TA_Left;
	ControlOffset += 25;

	// WeaponsStay
	WeaponsCheck = UWindowCheckbox(CreateControl(class'UWindowCheckbox', ControlLeft, ControlOffset, ControlWidth, 1));
	WeaponsCheck.SetText(WeaponsText);
	WeaponsCheck.SetHelpText(WeaponsHelp);
	WeaponsCheck.SetFont(F_Normal);
	WeaponsCheck.bChecked = ServerParent.GameClass.Default.bCoopWeaponMode;
	WeaponsCheck.Align = TA_Left;
	ControlOffset += 25;

	SetupNetworkOptions();
}

function AfterCreate()
{
	Super.AfterCreate();

	DesiredWidth = 270;
	DesiredHeight = ControlOffset;

	LoadCurrentValues();
	Initialized = True;
}

function SetupNetworkOptions()
{
	local int ControlWidth, ControlLeft, ControlRight;
	local int CenterWidth, CenterPos, ButtonWidth, ButtonLeft;

	ControlWidth = WinWidth/2.5;
	ControlLeft = (WinWidth/2 - ControlWidth)/2;
	ControlRight = WinWidth/2 + ControlLeft;

	CenterWidth = (WinWidth/4)*3;
	CenterPos = (WinWidth - CenterWidth)/2;

	if(ServerParent.bNetworkGame)
	{
		// Max Players
		MaxPlayersEdit = UWindowEditControl(CreateControl(class'UWindowEditControl', ControlLeft, ControlOffset, ControlWidth, 1));
		MaxPlayersEdit.SetText(MaxPlayersText);
		MaxPlayersEdit.SetHelpText(MaxPlayersHelp);
		MaxPlayersEdit.SetFont(F_Normal);
		MaxPlayersEdit.SetNumericOnly(True);
		MaxPlayersEdit.SetMaxLength(2);
		MaxPlayersEdit.Align = TA_Left;
		MaxPlayersEdit.SetDelayedNotify(True);
		ControlOffset += 25;

		// Max Spectators
		MaxSpectatorsEdit = UWindowEditControl(CreateControl(class'UWindowEditControl', ControlRight, ControlOffset, ControlWidth, 1));
		MaxSpectatorsEdit.SetText(MaxSpectatorsText);
		MaxSpectatorsEdit.SetHelpText(MaxSpectatorsHelp);
		MaxSpectatorsEdit.SetFont(F_Normal);
		MaxSpectatorsEdit.SetNumericOnly(True);
		MaxSpectatorsEdit.SetMaxLength(2);
		MaxSpectatorsEdit.Align = TA_Left;
		MaxSpectatorsEdit.SetDelayedNotify(True);
		ControlOffset += 25;
	}
}


function LoadCurrentValues()
{
}

function BeforePaint(Canvas C, float X, float Y)
{
	local int ControlWidth, ControlLeft, ControlRight;
	local int CenterWidth, CenterPos, ButtonWidth, ButtonLeft;

	Super.BeforePaint(C, X, Y);

	ControlWidth = WinWidth/2.5;
	ControlLeft = (WinWidth/2 - ControlWidth)/2;
	ControlRight = WinWidth/2 + ControlLeft;

	CenterWidth = (WinWidth/4)*3;
	CenterPos = (WinWidth - CenterWidth)/2;

	FragEdit.SetSize(ControlWidth, 1);
	FragEdit.WinLeft = CenterPos;
	FragEdit.EditBoxWidth = 25;

	TimeEdit.SetSize(ControlWidth, 1);
	TimeEdit.WinLeft = CenterPos;
	TimeEdit.EditBoxWidth = 25;

	if(MaxPlayersEdit != None)
	{
		MaxPlayersEdit.SetSize(ControlWidth, 1);
		MaxPlayersEdit.WinLeft = CenterPos;
		MaxPlayersEdit.EditBoxWidth = 25;
	}

	if(MaxSpectatorsEdit != None)
	{
		MaxSpectatorsEdit.SetSize(ControlWidth, 1);
		MaxSpectatorsEdit.WinLeft = CenterPos;
		MaxSpectatorsEdit.EditBoxWidth = 25;
	}

	WeaponsCheck.SetSize(ControlWidth, 1);
	WeaponsCheck.WinLeft = CenterPos;

	CountdownEdit.SetSize(ControlWidth, 1);
	CountdownEdit.WinLeft = CenterPos;
	CountdownEdit.EditBoxWidth = 25;

	EvenTeamsCheck.SetSize(ControlWidth, 1);
	EvenTeamsCheck.WinLeft = CenterPos;

	PickupHeadsCheck.SetSize(ControlWidth, 1);
	PickupHeadsCheck.WinLeft = CenterPos;

	LimbsScoreCheck.SetSize(ControlWidth, 1);
	LimbsScoreCheck.WinLeft = CenterPos;
}

function Notify(UWindowDialogControl C, byte E)
{
	if (!Initialized)
		return;

	Super.Notify(C, E);

	switch(E)
	{
	case DE_Change:
		switch(C)
		{
			case FragEdit:
				FragChanged();
				break;
			case TimeEdit:
				TimeChanged();
				break;
			case CountdownEdit:
				CountdownChanged();
				break;
			case EvenTeamsCheck:
				EvenTeamsChecked();
				break;
			case PickupHeadsCheck:
				PickupHeadsChecked();
				break;
			case LimbsScoreCheck:
				LimbsScoreChecked();
				break;
			case MaxPlayersEdit:
				MaxPlayersChanged();
				break;
			case MaxSpectatorsEdit:
				MaxSpectatorsChanged();
				break;
			case WeaponsCheck:
				WeaponsChecked();
				break;
		}
	}
}

function FragChanged()
{
}

function TimeChanged()
{
}

function CountdownChanged()
{
}

function EvenTeamsChecked()
{
}

function PickupHeadsChecked()
{
}

function LimbsScoreChecked()
{
}

function MaxPlayersChanged()
{
}

function MaxSpectatorsChanged()
{
}

function WeaponsChecked()
{
}

