//=============================================================================
// EnergyBall.
//=============================================================================
class EnergyBall expands Projectile;



simulated function ProcessTouch(Actor Other, Vector HitLocation)
{
	Other.JointDamaged(Damage, Instigator, HitLocation, MomentumTransfer*Normal(Velocity), MyDamageType, 0);
	Explode(HitLocation, -Normal(Velocity));
}

simulated function Landed(vector HitNormal, actor HitActor)
{
	Explode(Location, HitNormal);
}

simulated function Explode(vector HitLocation, vector HitNormal)
{
	Destroy();
}

