class UBrowserBrowserButton extends UWindowButton;

var string LogoNames[30];
var Texture LogoImages[30];
var int LogoCount;
var string ClickURL;

var int CurrentFrame;
var float CurrentTime;

var bool bSpin;

function Created()
{
	local int i;

	bNoKeyboard = True;
	bStretched = True;
	if(ClickURL != "")
		Cursor = Root.HandCursor;

	Super.Created();

	for(i=0;i<LogoCount;i++)
		LogoImages[i] = Texture(DynamicLoadObject(LogoNames[CurrentFrame++], class'Texture'));

	CurrentFrame = 0;
}

function Tick(float Delta)
{
	if(bSpin)
	{
		CurrentTime += Delta;
		if (CurrentTime > 0.03333)
		{
			UpTexture = LogoImages[CurrentFrame];
			OverTexture = UpTexture;
			DownTexture = UpTexture;

			CurrentFrame++;
			if(CurrentFrame >= LogoCount)
				CurrentFrame = 0;

			CurrentTime = 0;
		}
	}
	else
	{
		UpTexture = LogoImages[0];
		OverTexture = UpTexture;
		DownTexture = UpTexture;
	}
}

function Click(float X, float Y)
{
	if(ClickURL != "")
		GetPlayerOwner().ConsoleCommand("start "$ClickURL);
	Super.Click(X, Y);
}

