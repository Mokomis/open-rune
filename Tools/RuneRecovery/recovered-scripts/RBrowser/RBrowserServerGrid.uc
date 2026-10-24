class RBrowserServerGrid expands UBrowserServerGrid;

var UWindowGridColumn versionColumn;
var localized string versionName;


function CreateColumns()
{
	Server	= AddColumn(ServerName, 175);
	Ping	= AddColumn(PingName, 25);
	MapName	= AddColumn(MapNameName, 90);
	Players	= AddColumn(PlayersName, 30);
	Games	= AddColumn(GamesName, 75);

	SortByColumn = Ping;
	versionColumn = AddColumn(versionName, 25);
	
}

function DrawCell(Canvas C, float X, float Y, UWindowGridColumn Column, UBrowserServerList List)
{
	switch(Column)
	{
	case versionColumn:
		Column.ClipText( C, X, Y, string(List.GameVer) );
		break;
	default:
		Super.DrawCell(C, X, Y, Column, List);
		break;
	}
}


function int ByVersion(UBrowserServerList T, UBrowserServerList B)
{
	local int Result;

	if(B == None) return -1;
	
	if(T.GameVer < B.GameVer)
	{
		Result = -1;
	}
	else
	if (T.GameVer > B.GameVer)
	{
		Result = 1;
	}
	else
	{
		Result = 0;
	}

	if(bSortDescending)
		Result = -Result;

	return Result;
}

function int Compare(UBrowserServerList T, UBrowserServerList B)
{
	switch(SortByColumn)
	{
	case versionColumn:
		return ByVersion(T, B);

	default:
		return Super.Compare(T, B);
		break;
	}
}


