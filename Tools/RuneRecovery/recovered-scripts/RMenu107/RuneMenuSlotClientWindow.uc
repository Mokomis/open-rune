class RuneMenuSlotClientWindow extends RuneMenuPageWindow
	config(user);

var globalconfig localized string SlotNames[9];
var localized string MonthNames[12];
var localized string SlotHelp;

var RuneMenuRaisedButton Slots[9];

function Created()
{
	local int ButtonWidth, ButtonLeft, ButtonTop, I;

	Super.Created();

	ButtonWidth = WinWidth - 60;
	ButtonLeft = (WinWidth - ButtonWidth)/2;

	DesiredWidth = 200;
	DesiredHeight = 320;

	for (I=0; I<9; I++)
	{
		ButtonTop = 25 + 25*I;
		Slots[I] = RuneMenuRaisedButton(CreateControl(class'RuneMenuRaisedButton', ButtonLeft, ButtonTop, ButtonWidth, 1));
		Slots[I].SetText(SlotNames[I]);
		Slots[I].SetHelpText(SlotHelp);
	}
}

function BeforePaint(Canvas C, float X, float Y)
{
	local int ButtonWidth, ButtonLeft, I;

	ButtonWidth = WinWidth - 60;
	ButtonLeft = (WinWidth - ButtonWidth)/2;

	for (I=0; I<9; I++)
	{
		Slots[I].SetSize(ButtonWidth, 1);
		Slots[I].WinLeft = ButtonLeft;
	}
}

