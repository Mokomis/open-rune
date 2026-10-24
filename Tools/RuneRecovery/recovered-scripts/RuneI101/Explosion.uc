//=============================================================================
// Explosion.
//=============================================================================
class Explosion expands ParticleSystem;

var float testfloat;

// init function
function SystemInit()
{
	local int i;
	local float f;

	for (i=0; i<ParticleCount; i++)
	{
		ParticleArray[i].Valid = True;
		ParticleArray[i].Velocity = (VRand()+vect(0,0,1))*10;
		ParticleArray[i].Alpha = vect(1,1,1)*AlphaStart;
		ParticleArray[i].LifeSpan = LifeSpanMin + (LifeSpanMax-LifeSpanMin)*FRand();
		ParticleArray[i].TextureIndex = 0;
		ParticleArray[i].Style = Style;

		switch(i)
		{
		case 0: case 1: case 2: case 3: case 4: case 5:
			// Large explosions
			f = RandRange(1.0, 1.1);
			ParticleArray[i].Location = Location + VRand()*10;
			ParticleArray[i].ScaleStartX = f;
			ParticleArray[i].ScaleStartY = f;
			ParticleArray[i].XScale = f;
			ParticleArray[i].YScale = f;
			break;
		default:
			// smaller explosions
			f = RandRange(0.2, 0.3);
			ParticleArray[i].Location = Location + VRand()*50;
			ParticleArray[i].ScaleStartX = f;
			ParticleArray[i].ScaleStartY = f;
			ParticleArray[i].XScale = f;
			ParticleArray[i].YScale = f;
			ParticleArray[i].Velocity *= 2;
			ParticleArray[i].LifeSpan *= 0.5;
			break;
		}
	}

	IsLoaded=true;
}

function Tick(float DeltaTime)
{
	local int i;

	for (i=0; i<ParticleCount; i++)
	{
		ParticleArray[i].Alpha.Y -= DeltaTime;
		ParticleArray[i].Alpha.Z -= DeltaTime;
	}
}


