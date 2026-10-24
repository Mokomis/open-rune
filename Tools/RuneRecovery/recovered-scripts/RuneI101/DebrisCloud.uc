//=============================================================================
// DebrisCloud.
//=============================================================================
class DebrisCloud expands ParticleSystem;

function SetRadius(float Radius)
{
	ScaleMin = 0.062500*0.9*Radius;
	ScaleMax = ScaleMin;
}


