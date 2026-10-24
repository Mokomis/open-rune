class RuneMeshActor extends Info;

var RuneMenuPlayerMeshClient NotifyClient;

function AnimEnd()
{
	if (NotifyClient != None)
		NotifyClient.AnimEnd(Self);
}

event FellOutOfWorld()
{
}

