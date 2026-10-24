//=============================================================================
// HBScoredMessage.
//=============================================================================
class HBScoredMessage expands LocalMessage;

var localized string ScoredMessage;
var localized string PointString;
var localized string PointPluralString;

static function string GetString(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2,
	optional Object OptionalObject
	)
{
	if(RelatedPRI_1 != None)
	{
		if(Switch < 2)
			return (RelatedPRI_1.PlayerName $ Default.ScoredMessage @Switch $ Default.PointString);
		else
			return (RelatedPRI_1.PlayerName $ Default.ScoredMessage @Switch $ Default.PointPluralString);
	}

	return "";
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
	//return Default.DrawColor;
	
	if (RelatedPRI_1 != None)
		return Static.GetTeamColor(RelatedPRI_1.Team);
	
}

