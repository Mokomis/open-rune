//=============================================================================
// HBHeadCutMessage.
//=============================================================================
class HBHeadCutMessage expands LocalMessage;

var localized string HeadChopString;
var int DesiredFontSize;

static function float GetOffset(int Switch, float YL, float ClipY )
{
	//return Default.YPos;
	return (ClipY/2);
}

static function string GetString(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2,
	optional Object OptionalObject
	)
{	
	return (Default.HeadChopString);	
}

static function int GetFontSize(int Switch)
{
	return Default.DesiredFontSize;
}

static function color GetColor(
	optional int Switch,
	optional PlayerReplicationInfo RelatedPRI_1, 
	optional PlayerReplicationInfo RelatedPRI_2
	)
{	
	return Default.DrawColor;
}

