//=============================================================================
// RuneConsole	->	Default Rune Console
//=============================================================================
class RuneConsole extends WindowConsole;

//Button Text Font

var		class<UWindowWindow>	GameMenuClass;
var		UWindowWindow			GameMenu;

//=============================================================================
// Superclass Function Overrides
//=============================================================================

//Override to show RuneMenu
function LaunchUWindow()
{	
	Super.LaunchUWindow();

	if(Root!=None)
	{
		Root.LookAndFeel.PlayMenuSound(Root, MS_WindowsStart);
		if(GameMenu==None)
		{
			GameMenu=Root.CreateWindow(GameMenuClass,0,0,200,460);
		}
		if(GameMenu!=None)	
			GameMenu.ShowWindow();
	}
}

function CloseUWindow()
{
	Super.CloseUWindow();
	if (Root != None)
		Root.LookAndFeel.PlayMenuSound(Root, MS_WindowsEnd);
}

event bool KeyEvent( EInputKey Key, EInputAction Action, FLOAT Delta )
{
	local byte k;
	k = Key;
	switch(Action)
	{
	case IST_Press:
		switch(k)
		{
		case EInputKey.IK_Escape:
			if ( Viewport.Actor.RendMap == 19 )
			{
				Viewport.Actor.ConsoleCommand("stopvideo"); // skip videos
				return true;
			}
			if (bLocked)
				return true;
	
			Root.GetPlayerOwner().RendMap = 0;
			bQuickKeyEnable = False;
			LaunchUWindow();
			return true;
		case ConsoleKey:
			if (bLocked)
				return true;
			if ( Viewport.Actor.RendMap == 19 )
			{
			// don't allow consoling while rendering video (it messes things up)
				return true;
			}

			bQuickKeyEnable = True;
			LaunchUWindow();
			if(!bShowConsole)
				ShowConsole();
			return true;
		}
		break;
	}

	return False; 
}


state UWindow
{
	event bool KeyEvent( EInputKey Key, EInputAction Action, FLOAT Delta )
	{
		if (Action == IST_Press && Key == EInputKey.IK_Escape )
		{
			if ( Viewport.Actor.RendMap == 19 )
			{
				Viewport.Actor.ConsoleCommand("stopvideo"); // skip videos
				return true;
			}			
		}
		return Super.KeyEvent( Key, Action, Delta );
	}

Begin:
}


function DrawLevelAction( canvas C )
{
	local texture LoadTex;
	local string BigMessage;

	if ( (Viewport.Actor.Level.Pauser != "") && (Viewport.Actor.Level.LevelAction == LEVACT_None) )
	{
		C.Font = C.MedFont;
		BigMessage = PausedMessage; // Add pauser name?
		PrintActionMessage(C, BigMessage);
		return;
	}
	if ( (Viewport.Actor.Level.LevelAction == LEVACT_None)
		 || Viewport.Actor.bShowMenu )
	{
		BigMessage = "";
		return;
	}
	else if ( Viewport.Actor.Level.LevelAction == LEVACT_Loading )
	{
		LoadTex = Texture'RuneFX.LetterBox';
		C.SetPos(0, 0);
		C.DrawTile(LoadTex, C.ClipX, C.ClipY, 0, 0, LoadTex.USize, LoadTex.VSize);

		LoadTex = Texture'RuneFX.Loading1';
		C.SetPos(C.ClipX / 2 - LoadTex.USize / 2, C.ClipY / 2 - LoadTex.VSize / 2);
		C.DrawTile(LoadTex, LoadTex.USize, LoadTex.VSize, 0, 0, LoadTex.USize, LoadTex.VSize);
		BigMessage = "";
//		BigMessage = LoadingMessage;
	}
	else if ( Viewport.Actor.Level.LevelAction == LEVACT_Saving )
	{
		LoadTex = Texture'RuneFX.LetterBox';
		C.SetPos(0, 0);
		C.DrawTile(LoadTex, C.ClipX, C.ClipY, 0, 0, LoadTex.USize, LoadTex.VSize);

		LoadTex = Texture'RuneFX.Saving1';
		C.SetPos(C.ClipX / 2 - LoadTex.USize / 2, C.ClipY / 2 - LoadTex.VSize / 2);
		C.DrawTile(LoadTex, LoadTex.USize, LoadTex.VSize, 0, 0, LoadTex.USize, LoadTex.VSize);
		BigMessage = "";

//		BigMessage = SavingMessage;
	}
	else if ( Viewport.Actor.Level.LevelAction == LEVACT_Connecting )
		BigMessage = ConnectingMessage;
	else if ( Viewport.Actor.Level.LevelAction == LEVACT_Precaching )
	{
		LoadTex = Texture'RuneFX.LetterBox';
		C.SetPos(0, 0);
		C.DrawTile(LoadTex, C.ClipX, C.ClipY, 0, 0, LoadTex.USize, LoadTex.VSize);

		LoadTex = Texture'RuneFX.Precaching1';
		C.SetPos(C.ClipX / 2 - LoadTex.USize / 2, C.ClipY / 2 - LoadTex.VSize / 2);
		C.DrawTile(LoadTex, LoadTex.USize, LoadTex.VSize, 0, 0, LoadTex.USize, LoadTex.VSize);
		BigMessage = "";
//		BigMessage = PrecachingMessage;
	}
	
	if ( BigMessage != "" )
	{
		C.Style = 1;
		C.Font = C.LargeFont;	
		PrintActionMessage(C, BigMessage);
	}		
}


function CreateRootWindow(Canvas Canvas)
{
	local string LangStr;
	
	LangStr = ViewPort.Actor.ConsoleCommand("LANGUAGE");

	if ( LangStr == "rut" )
	{
	//101 only hack
		Canvas.SmallFont=Font(DynamicLoadObject("Russian.Russian8", class'Font'));
		Canvas.MedFont=Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Canvas.BigFont=Font(DynamicLoadObject("Russian.Russian16", class'Font'));
		Canvas.LargeFont=Font(DynamicLoadObject("Russian.Russian36", class'Font'));
		RootWindow="RMenu.RussianRootWindow";
	}
	Super.CreateRootWindow(Canvas);

}


event PostRender( canvas Canvas )
{

	//Create root window, console etc. immediately -> To catch SLOG etc
	//NOTE: Normal WindowConsole is not created until first display request.

	if(Root == None)
	{
		CreateRootWindow( Canvas );
		LaunchUWindow();
	}
	
	if ( Viewport.Actor.RendMap == 0 && GameMenu == None )
	{
		LaunchUWindow();	
	}
	Super.PostRender(Canvas);
}


