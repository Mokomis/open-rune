//=============================================================================
// HBPreStartMessage
//=============================================================================
class HBPreStartMessage expands LocalMessage;

var localized string PreStartMessage;
var localized string SecondsMessage;


static function string GetString(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2,
	optional Object OptionalObject
	)
{
	
		return (Default.PreStartMessage @Switch $ Default.SecondsMessage);
	

	return "";
}

static function color GetColor(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2
	)
{	
	return Default.DrawColor;	
}



