class RuneCreditsWindow extends RuneMenuPageWindow;

var UWindowHTMLTextArea HTMLWindow;

var localized string creditsHTML[16];

function Created() 
{
	local int ControlWidth, ControlLeft, ControlRight;
	local int CenterWidth, CenterPos, i;
	local string credits;
	
	Super.Created();

	ControlWidth = WinWidth/2.5;
	ControlLeft = (WinWidth/2 - ControlWidth)/2;
	ControlRight = WinWidth/2 + ControlLeft;

	CenterWidth = (WinWidth/4)*3;
	CenterPos = (WinWidth - CenterWidth)/2;

	// Add MOTD
	HTMLWindow = UWindowHTMLTextArea(CreateControl(class'UWindowHTMLTextArea', CenterPos, 2, CenterWidth, WinHeight-4));
	HTMLWindow.SetFont(F_Normal);

	for(i=0;i<16;i++)
		credits = credits$creditsHTML[i];
	
	HTMLWindow.SetHTML(credits);
}

