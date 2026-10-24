//=============================================================================
// ManowarEffect.
//=============================================================================
class ManowarEffect expands Effects;

var float TimeElapsed;
var float TimeToExpand;
var float StartGlow;
var float EndGlow;
var float SmallScale;
var float BigScale;

auto state Expanding
{
	function Tick(float DeltaTime)
	{
		local float alpha;

		if (TimeElapsed >= TimeToExpand)
		{
			Destroy();
			return;
		}

		TimeElapsed += DeltaTime;
		alpha = TimeElapsed / TimeToExpand;
		DrawScale = SmallScale + (BigScale-SmallScale)*alpha;
		ScaleGlow = StartGlow + (EndGlow-StartGlow)*alpha;
	}

Begin:
	TimeElapsed = 0;
}


