//=============================================================================
// HBLimbScoreMessage.
//=============================================================================
class HBLimbScoreMessage expands LocalMessage;

var localized string ScoredMessage;


static function string GetString(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2,
	optional Object OptionalObject
	)
{
	if(RelatedPRI_1 != None)
	{
		return (RelatedPRI_1.PlayerName $ Default.ScoredMessage);
	}

	return "";
}

static function color GetColor(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2
	)
{	
	if (RelatedPRI_1 != None)
		return Static.GetTeamColor(RelatedPRI_1.Team);	
}

