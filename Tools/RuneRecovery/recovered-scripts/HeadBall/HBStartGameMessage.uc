//=============================================================================
// HBStartGameMessage.
//=============================================================================
class HBStartGameMessage expands LocalMessage;

var localized string StartMessage;

static function string GetString(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2,
	optional Object OptionalObject
	)
{
	return Default.StartMessage;
}
/*
static function MangleString(out string MessageText,
	optional PlayerReplicationInfo PRI1,
	optional PlayerReplicationInfo PRI2,
	optional Object obj)
{
	
	if (PRI1 != None)
		MessageText = PRI1.PlayerName $ ":" @ MessageText;
	
}
*/
static function color GetColor(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2
	)
{
	return Default.DrawColor;
}

