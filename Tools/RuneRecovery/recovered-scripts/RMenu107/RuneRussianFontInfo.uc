
// From the russian localization of Rune

class RuneRussianFontInfo expands FontInfo;

static function font GetStaticSmallFont()
{
	return Font(DynamicLoadObject("Russian.Russian8", class'Font'));
	//return Font'SmallFont';
}

static function font GetStaticMedFont()
{
	return Font(DynamicLoadObject("Russian.Russian10", class'Font'));
	//return Font'Russian10';
	//return Font'MedFont';
}

static function font GetStaticBigFont()
{
	return Font(DynamicLoadObject("Russian.Russian16", class'Font'));
	//return Font'Haettenschweiler16';
}

static function font GetStaticLargeFont()
{
	return Font(DynamicLoadObject("Russian.Russian36", class'Font'));
	//return Font'RuneLarge';
}

static function font GetStaticRuneMedFont()
{
	return Font(DynamicLoadObject("Russian.Russian12", class'Font'));
	//return Font'RuneMed';
}

static function font GetStaticCreditsFont()
{
	return Font(DynamicLoadObject("Russian.Russian20", class'Font'));
	//return Font'RuneCred';
}

static function font GetStaticButtonFont()
{
	return Font(DynamicLoadObject("Russian.Russian18", class'Font'));
	//return Font'RuneButton';
}
