//RC

class UBrowserPlayerWindow extends UWindowPageWindow;

var UBrowserPlayerGrid playerGrid;


function Created()
{
	Super.Created();
	playerGrid = UBrowserPlayerGrid(CreateWindow(class'UBrowserPlayerGrid', 0, 0, WinWidth, WinHeight));
}

function Paint(Canvas C, float X, float Y)
{
	DrawStretchedTexture(C, 0, 0, WinWidth, WinHeight, Texture'BlackTexture');
}



function Resized()
{
	playerGrid.WinWidth = WinWidth;
	playerGrid.WinHeight = WinHeight;
}
