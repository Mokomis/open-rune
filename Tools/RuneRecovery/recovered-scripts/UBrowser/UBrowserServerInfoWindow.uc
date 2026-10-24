class UBrowserServerInfoWindow extends UWindowPageWindow;

var UWindowHSplitter HSplitter;

function Created()
{
	Super.Created();
	
	HSplitter = UWindowHSplitter(CreateWindow(class'UWindowHSplitter', 0, 0, WinWidth, WinHeight));
	HSplitter.LeftClientWindow = UBrowserRulesGrid(HSplitter.CreateWindow(class'UBrowserRulesGrid', 0, 0, WinWidth, WinHeight));
	HSplitter.RightClientWindow = UBrowserScreenshotCW(HSplitter.CreateWindow(class'UBrowserScreenshotCW', 0, 0, WinWidth, WinHeight));
}


function Resized()
{
	HSplitter.WinWidth = WinWidth;
	HSplitter.OldWinWidth = WinWidth;
	HSplitter.SplitPos = WinWidth - WinHeight;
	HSplitter.WinHeight = WinHeight;
}

function Paint(Canvas C, float X, float Y)
{
	DrawStretchedTexture(C, 0, 0, WinWidth, WinHeight, Texture'BlackTexture');
}
