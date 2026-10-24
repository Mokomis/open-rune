class HeadBallMenuRulesCW extends HeadBallMenuRulesBase;


function LoadCurrentValues()
{
	FragEdit.SetValue(string(Class<RuneMultiPlayer>(ServerParent.GameClass).Default.FragLimit));

	TimeEdit.SetValue(string(Class<RuneMultiPlayer>(ServerParent.GameClass).Default.TimeLimit));

	CountdownEdit.SetValue(string(Class<HeadBallGame>(ServerParent.GameClass).Default.CountdownMax));

	EvenTeamsCheck.bChecked = Class<HeadBallGame>(ServerParent.GameClass).Default.bEvenTeams;

	if(MaxPlayersEdit != None)
		MaxPlayersEdit.SetValue(string(Class<RuneMultiPlayer>(ServerParent.GameClass).Default.MaxPlayers));
	
	if(MaxSpectatorsEdit != None)
		MaxSpectatorsEdit.SetValue(string(Class<RuneMultiPlayer>(ServerParent.GameClass).Default.MaxSpectators));

	WeaponsCheck.bChecked = Class<RuneMultiPlayer>(ServerParent.GameClass).Default.bCoopWeaponMode;
}


function FragChanged()
{
	Class<RuneMultiPlayer>(ServerParent.GameClass).Default.FragLimit = int(FragEdit.GetValue());
}

function TimeChanged()
{
	Class<RuneMultiPlayer>(ServerParent.GameClass).Default.TimeLimit = int(TimeEdit.GetValue());
}

function CountdownChanged()
{
	if(int(CountdownEdit.GetValue()) < 5)
		CountdownEdit.SetValue("5");
	
	Class<HeadBallGame>(ServerParent.GameClass).Default.CountdownMax = int(CountdownEdit.GetValue());
}

function EvenTeamsChecked()
{
	Class<HeadBallGame>(ServerParent.GameClass).Default.bEvenTeams = EvenTeamsCheck.bChecked;
}

function PickupHeadsChecked()
{
	Class<HeadBallGame>(ServerParent.GameClass).Default.bAutoPickupHead = PickupHeadsCheck.bChecked;
}

function LimbsScoreChecked()
{
	Class<HeadBallGame>(ServerParent.GameClass).Default.bLimbsScore = LimbsScoreCheck.bChecked;
}

function MaxPlayersChanged()
{
	if(int(MaxPlayersEdit.GetValue()) > 16)
		MaxPlayersEdit.SetValue("16");

	if(int(MaxPlayersEdit.GetValue()) < 1)
		MaxPlayersEdit.SetValue("1");

	Class<RuneMultiPlayer>(ServerParent.GameClass).Default.MaxPlayers = int(MaxPlayersEdit.GetValue());
}

function MaxSpectatorsChanged()
{
	if(int(MaxSpectatorsEdit.GetValue()) > 16)
		MaxSpectatorsEdit.SetValue("16");

	if(int(MaxSpectatorsEdit.GetValue()) < 0)
		MaxSpectatorsEdit.SetValue("0");

	Class<RuneMultiPlayer>(ServerParent.GameClass).Default.MaxSpectators = int(MaxSpectatorsEdit.GetValue());
}

function WeaponsChecked()
{
	Class<RuneMultiPlayer>(ServerParent.GameClass).Default.bCoopWeaponMode = WeaponsCheck.bChecked;
}
