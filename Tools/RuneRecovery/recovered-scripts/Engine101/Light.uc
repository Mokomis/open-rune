//=============================================================================
// The light class.
//=============================================================================
class Light extends Actor
	native;

#exec Texture Import File=Textures\S_Light.pcx  Name=S_Light Mips=Off Flags=2


simulated function Debug(canvas Canvas, int mode)
{
	Super.Debug(Canvas, mode);

	if (bAffectActors)
	{
		Canvas.DrawText("Affects Actors");
		Canvas.CurY -= 8;
	}
	if (bAffectWorld)
	{
		Canvas.DrawText("Affects World");
		Canvas.CurY -= 8;
	}
}

