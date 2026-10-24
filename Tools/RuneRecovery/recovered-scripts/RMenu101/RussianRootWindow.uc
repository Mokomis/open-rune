class RussianRootWindow extends RuneRootWindow;

function SetupFonts()
{	
	if(GUIScale >= 2)
	{
		Fonts[F_Normal] =		Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_Bold] =			Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_Large] =		Font(DynamicLoadObject("Russian.Russian30", class'Font'));
		Fonts[F_LargeBold] =	Font(DynamicLoadObject("Russian.Russian30", class'Font'));
		Fonts[F_RuneMedium] =	Font(DynamicLoadObject("Russian.Russian12", class'Font'));;
		Fonts[F_RuneBig] =		Font(DynamicLoadObject("Russian.Russian16", class'Font'));
		Fonts[F_RuneLarge] =	Font(DynamicLoadObject("Russian.Russian36", class'Font'));
		Fonts[F_RuneButton] =	Font(DynamicLoadObject("Russian.Russian18", class'Font'));
	}
	else if (GUIScale <= 0.5)
	{
		Fonts[F_Normal] =		Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Bold] =			Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Large] =		Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_LargeBold] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_RuneMedium] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_RuneBig] =		Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_RuneLarge] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_RuneButton] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
	
	}
	else if (GUIScale <= 0.8)
	{
		Fonts[F_Normal] =		Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Bold] =			Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Large] =		Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_LargeBold] =	Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_RuneMedium] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_RuneBig] =		Font(DynamicLoadObject("Russian.Russian12", class'Font'));;
		Fonts[F_RuneLarge] =	Font(DynamicLoadObject("Russian.Russian12", class'Font'));;
		Fonts[F_RuneButton] =	Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		
	}
	else
	{
		Fonts[F_Normal] =		Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Bold] =			Font(DynamicLoadObject("Russian.Russian10", class'Font'));
		Fonts[F_Large] =		Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_LargeBold] =	Font(DynamicLoadObject("Russian.Russian20", class'Font'));
		Fonts[F_RuneMedium] =	Font(DynamicLoadObject("Russian.Russian12", class'Font'));;
		Fonts[F_RuneBig] =		Font(DynamicLoadObject("Russian.Russian16", class'Font'));
		Fonts[F_RuneLarge] =	Font(DynamicLoadObject("Russian.Russian36", class'Font'));
		Fonts[F_RuneButton] =	Font(DynamicLoadObject("Russian.Russian18", class'Font'));
		
	}	
}
