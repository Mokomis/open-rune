//=============================================================================
// OdinEyeBlast.
//=============================================================================
class OdinEyeBlast expands Effects;

var float GlowSpeed;

function PostBeginPlay()
{
	GlowSpeed = 0.75;
	Enable('Tick');
}

function Tick(float DeltaSeconds)
{
	if(ScaleGlow < 0.8)
	{
		ScaleGlow += GlowSpeed * DeltaSeconds;
		DrawScale += GlowSpeed * DeltaSeconds * 3;	
		
		if(ScaleGlow > 0.8)
			Disable('Tick');
	}
}

