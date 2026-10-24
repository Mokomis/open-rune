//=============================================================================
// BlastGlow.
//=============================================================================
class BlastGlow expands Effects;

var float ScaleDelta;

simulated function Tick(float DeltaTime)
{
	DrawScale += 0.25 * ScaleDelta * DeltaTime;
	ScaleGlow += ScaleDelta * DeltaTime;
	if(ScaleGlow < 0.2 || ScaleGlow > 0.8)
		ScaleDelta = -ScaleDelta;

}

