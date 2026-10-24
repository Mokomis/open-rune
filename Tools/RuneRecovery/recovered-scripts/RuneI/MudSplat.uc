//=============================================================================
// MudSplat.
//=============================================================================
class MudSplat expands Effects;

event Tick(float deltaTime)
{
	DrawScale -= 0.2*deltaTime;
	if(DrawScale < 0.05)
		Destroy();
}

