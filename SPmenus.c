/***********Sound Process Editor****************/
/*			Barry Kirsch	11/2/89				*/
/*	menus.c module								*/
/*					CODE HISTORY				*/
/*8/29/89	Made this module					*/
#include"SP.h"
#ifdef DONTCOMPILE
#define	DESK_ID			100
#define	FILE_ID			101
#define	EDIT_ID			102
#define	OPTIONS_ID		103
#define	FONT_ID			104
#define	COLOR_ID		105
#define	GRAPHICS_ID		106
#define	TEST_ID			107
#define	WINDOWS_ID		108
#define	DIALOGS_ID		109
#define	MIDI_ID			110
#define	TIMER_ID		111
#define	DEBUG_ID		112
#define	SPLIT_QUICKIES_ID	113
#define	MP_QUICKIES_ID		114	/*MIDI/Program Number */
#define	AMP_QUICKIES_ID		115	/*Amplitude Envelope Quickies menu */
#define	FILTER_QUICKIES_ID	116	/*Filter Envelope Quickies menu */
#define	DSP_ID				117
#define	HARMONICS_ID		118
#endif
#define	LFO_QUICKIES_ID		119
#define	ARCH_QUICKIES_ID	120
#define	ARCH_HIER_ID	121
#define	LOAD_MENU_ID	122

extern	FILE	*fp,*fopen();
extern	int		DebugOn;
extern	int		SendOnlyOnOK,OldMac;

#define	NEW_NH			1	/*Non-Hierarchial items*/
#define	OPEN_NH			2
#define	LOAD_WAVE_NH	3
#define	LOAD_PTCH_NH	4
#define	LOAD_MASOS_NH	5
#define	CLOSE_NH		7
#define	SAVE_NH			9
#define	SAVEAS_NH		10
#define	REVERT_NH		11
#define	PAGESET_NH		13
#define	PRINT_NH		14
#define	QUIT_NH  		16

#define	NEW			1
#define	OPEN		2
#define	LOAD		3
#define	CLOSE		5
#define	SAVE		7
#define	SAVEAS		8
#define	REVERT		9
#define	PAGESET		11
#define	PRINT		12
#define	QUIT  		14

#define	LOAD_WAVE	1
#define	LOAD_PTCH	2
#define	LOAD_MASOS	3

#define	UNDO_ITEM		1
#define	CUT_ITEM		3
#define	COPY_ITEM		4
#define	PASTE_ITEM		5

#define RES				1

#define	BACK_BLACK		2
#define	BACK_WHITE		3
#define	BACK_RED		4
#define	BACK_GREEN		5
#define	BACK_BLUE		6
#define	BACK_CYAN		7
#define	BACK_MAGENTA	8
#define	BACK_YELLOW		9

#define	FORE_BLACK		11
#define	FORE_WHITE		12
#define	FORE_RED		13
#define	FORE_GREEN		14
#define	FORE_BLUE		15
#define	FORE_CYAN		16
#define	FORE_MAGENTA	17
#define	FORE_YELLOW		18

#define GAUSS_PLOT		1
#define COLOR_LINES		2
#define OTHER			3
#define	REFRESH			5
#define ERASE_SCREEN	6


#define TEST			1

#define	DEFINE_REGION	1
#define	CLOSE_REGION	2

/**********Menu items**********/

#define	WAVE_DUMP_ITEM	1
#define	MIRAGE_ITEM		2
#define	NOTE_ON_ITEM	4
#define	NOTE_OFF_ITEM	5

#define	INITSCCA_ITEM	1
#define	TXMIDIA_ITEM	2
#define	RXMIDIA_ITEM	3
#define	MIDITHRUA_ITEM	4
#define	RESETSCCA_ITEM	5

#define	INITSCCB_ITEM	7
#define	TXMIDIB_ITEM	8
#define	RXMIDIB_ITEM	9
#define	MIDITHRUB_ITEM	10
#define	RESETSCCB_ITEM	11

#define	INITTIMER_ITEM	1
#define	LOADTIMER_ITEM	2
#define	STARTCOUNT_ITEM	3
#define	GETCOUNTER_ITEM	4
#define	QUITTIMER_ITEM	5

#define	PREFS_ITEM		1

#define	RAD1	3
#define	RAD2	4
#define	RAD3	5
#define	RAD4	6

/*****Mac Interface Globals**********/
/*
	Menu handles.  There isn't any apple menu here, since TransSkel will
	be told to handle it itself.
*/

MenuHandle	DeskMenu,FileMenu,LoadMenu,EditMenu,OptionsMenu,FontMenu;
MenuHandle	ColorMenu,GraphicsMenu,TestMenu,WindowsMenu,DebugMenu;
MenuHandle	SplitQuickiesMenu,MPQuickiesMenu,LFOQuickiesMenu;
MenuHandle	AmpEnvQuickiesMenu,FiltEnvQuickiesMenu,HarmonicsQuickiesMenu;
MenuHandle	DSPMenu,HarmonicsMenu,ArchQuickiesMenu,ArchQckHMenu;
MenuHandle	DialogsMenu,ConfigsMenu,TimerMenu;
/*Non Hierarchial Menu's*/
MenuHandle	NonHFileMenu,NonHArchQuickiesMenu;
/*------------MIDI Globals---------*/
long		counter_value;

/*
	Initialize menus.  Tell Skel to process the Apple menu automatically,
	and associate the proper procedures with the other menus.
*/

/* SetUpMenus simply sets up each menu and puts it in the menu bar */
SetUpMenus()
{
	Integer	DoAbout(), DoFile(), DoLoad(),DoNHFile(), DoEdit();
	Integer	DoGraphics(), DoColor(), DoTest(),DoDebug(), DoOptions();
	Integer	DoSplitQuickies(),DoMPQuickies();
	Integer	DoDialogs(),DoConfigs(), DoTimer(),DoWindows();

	SkelApple ("\pAbout SPVE...", &DoAbout);
		
if(OldMac){
	/*  NonHFileMenu menu  */
	NonHFileMenu = NewMenu (FILE_ID, CtoPstr("File"));
	AppendMenu (NonHFileMenu, CtoPstr("New;Open..."));
	AppendMenu (NonHFileMenu, CtoPstr("Load SP Waves..."));
	AppendMenu (NonHFileMenu, CtoPstr("Load SP Patches..."));
	AppendMenu (NonHFileMenu, CtoPstr("Load MASOS Waveforms..."));
	AppendMenu (NonHFileMenu, CtoPstr("(-;Close /W;(-;Save /S;(Save As"));
	AppendMenu (NonHFileMenu, CtoPstr("(Revert;(-;(Page Setup...;(Print...;(-;Quit /Q"));
}
else{
	/*  File menu  */
	FileMenu = NewMenu (FILE_ID, CtoPstr("File"));
	AppendMenu (FileMenu, CtoPstr("New;Open...;Load"));
	AppendMenu (FileMenu, CtoPstr("(-;Close /W;(-;Save /S;(Save As"));
	AppendMenu (FileMenu, CtoPstr("(Revert;(-;(Page Setup...;(Print...;(-;Quit /Q"));
	/*  Load Hier menu  */
	LoadMenu = NewMenu (LOAD_MENU_ID, CtoPstr("Load"));
	AppendMenu (LoadMenu, CtoPstr("SP Waves..."));
	AppendMenu (LoadMenu, CtoPstr("SP Patches..."));
	AppendMenu (LoadMenu, CtoPstr("MASOS Waveforms..."));
}

	/*  EditMenu  */
	EditMenu = NewMenu (EDIT_ID, CtoPstr("Edit"));
	AppendMenu (EditMenu, CtoPstr("(Undo/Z;(-;(Cut/X;(Copy/C;(Paste/V;(Clear/B"));
	AppendMenu (EditMenu, CtoPstr("(-;Key Splits;Waveform Choosers;DCA Envelopes"));
	AppendMenu (EditMenu, CtoPstr("VCF Envelope;Oscillator Tunings"));
	AppendMenu (EditMenu, CtoPstr("Algorithm Selections;Filters"));
	AppendMenu (EditMenu, CtoPstr("LFO Wave;MIDI-to-Program"));

	/*  Options Menu  */
	OptionsMenu = NewMenu (OPTIONS_ID, CtoPstr("Options"));
	AppendMenu (OptionsMenu, CtoPstr("Send on every change"));
	AppendMenu (OptionsMenu, CtoPstr("Clean Up Windows"));
	AppendMenu (OptionsMenu, CtoPstr("Hide Palette"));

	/*  FONT Menu  */
	FontMenu = NewMenu (FONT_ID, CtoPstr("Font"));
	AppendMenu (FontMenu, CtoPstr("System;Application;New York;Geneva;Monaco;Venice;(-;9;10;12;14;18;24"));
	CheckItem(FontMenu,SYS,TRUE);

	/*  COLOR Menu  */
	ColorMenu = NewMenu (COLOR_ID, CtoPstr("Color"));
	AppendMenu (ColorMenu, CtoPstr("(Background;Black;White;Red;Green;Blue;Cyan;Magenta;Yellow"));
	AppendMenu (ColorMenu, CtoPstr("(Foreground;Black;White;Red;Green;Blue;Cyan;Magenta;Yellow"));
	CheckItem(ColorMenu,6,TRUE);

	/*  GRAPHICS Menu  */
	GraphicsMenu= NewMenu (GRAPHICS_ID, CtoPstr("Graphics"));
	AppendMenu (GraphicsMenu, CtoPstr("Gaussian Plot;Color Lines;Other"));
	AppendMenu (GraphicsMenu, CtoPstr("(-;Refresh Screen;Clear Screen"));

	/*  TEST Menu  */
	TestMenu = NewMenu (TEST_ID, CtoPstr("Test"));
	AppendMenu (TestMenu, CtoPstr("Try Test Routine"));
	
	/*  DEBUG Menu  */
	DebugMenu = NewMenu (DEBUG_ID, CtoPstr("Debug"));
	AppendMenu (DebugMenu, CtoPstr("Define Region;Close Region"));
	AppendMenu (DebugMenu, CtoPstr("Send MIDI String..."));

	/*  ARCH QUICKIES Menu  */
if(OldMac){
	ArchQuickiesMenu = NewMenu (ARCH_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (ArchQuickiesMenu, CtoPstr("Isolate Osc A1"));
	AppendMenu (ArchQuickiesMenu, CtoPstr("Isolate Osc A2"));
	AppendMenu (ArchQuickiesMenu, CtoPstr("Isolate Osc B1"));
	AppendMenu (ArchQuickiesMenu, CtoPstr("Isolate Osc B2"));
	AppendMenu (ArchQuickiesMenu, CtoPstr("Restore All Volumes"));
}
else{
	ArchQuickiesMenu = NewMenu (ARCH_QUICKIES_ID , CtoPstr("Quickies"));
	AppendMenu (ArchQuickiesMenu, "\pIsolate");
	AppendMenu (ArchQuickiesMenu, "\pRestore All Volumes");

	ArchQckHMenu = NewMenu (ARCH_HIER_ID, CtoPstr("Quickies"));
	AppendMenu (ArchQckHMenu, "\pOsc A1");
	AppendMenu (ArchQckHMenu, "\pOsc A2");
	AppendMenu (ArchQckHMenu, "\pOsc B1");
	AppendMenu (ArchQckHMenu, "\pOsc B2");
}
	/*  SPLIT QUICKIES Menu  */
	SplitQuickiesMenu = NewMenu (SPLIT_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (SplitQuickiesMenu, CtoPstr("6 Equal Splits;5 Octave Splits"));
	AppendMenu (SplitQuickiesMenu, CtoPstr("4 Equal Splits;3 Equal Splits"));
	AppendMenu (SplitQuickiesMenu, CtoPstr("2 Equal Splits;Whole Keyboard"));

	/*  LFO QUICKIES Menu  */
	LFOQuickiesMenu = NewMenu (LFO_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (LFOQuickiesMenu, CtoPstr("Saw Tooth;Triangle;Square"));
	AppendMenu (LFOQuickiesMenu, CtoPstr("10% Pulse;Sine"));

	/*  MP QUICKIES Menu  */
	MPQuickiesMenu = NewMenu (MP_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (MPQuickiesMenu, CtoPstr("Prog # = channel #;All Channels = Prog 1"));

	/*  DSP Menu  */
	DSPMenu = NewMenu (DSP_ID, CtoPstr("DSP"));
	AppendMenu (DSPMenu, CtoPstr("LPF;FFT"));

	/*  Hamonics Menu  */
	HarmonicsMenu = NewMenu (HARMONICS_ID, CtoPstr("Harmonics"));
	AppendMenu (HarmonicsMenu, CtoPstr("Hello"));

	/*  Amplitude Envelope QUICKIES Menu  */
	AmpEnvQuickiesMenu = NewMenu (AMP_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (AmpEnvQuickiesMenu, CtoPstr("Brass;Percussion;Strings;Piano;Organ"));

	/*  Filter Envelope QUICKIES Menu  */
	FiltEnvQuickiesMenu = NewMenu (FILTER_QUICKIES_ID, CtoPstr("Quickies"));
	AppendMenu (FiltEnvQuickiesMenu, CtoPstr("Brass;Percussion;Strings;Piano;Organ"));
	AppendMenu (FiltEnvQuickiesMenu, CtoPstr("(-;Long Sweep - Long Release"));
	AppendMenu (FiltEnvQuickiesMenu, CtoPstr("Long Sweep - Short Release"));
	AppendMenu (FiltEnvQuickiesMenu, CtoPstr("Short Sweep - Long Release"));

	/*  Harmonics QUICKIES Menu  */
	HarmonicsQuickiesMenu = NewMenu (HARMONICS_ID, CtoPstr("Quickies"));
	AppendMenu (HarmonicsQuickiesMenu, CtoPstr("Saw Tooth;Triangle;Square"));
	AppendMenu (HarmonicsQuickiesMenu, CtoPstr("10% Pulse;Sine"));

	/*  WINDOWS Menu  */
	WindowsMenu= NewMenu (WINDOWS_ID, CtoPstr("Windows"));
	AppendMenu (WindowsMenu, CtoPstr("Hide Front Window;Show Hidden Windows"));

	/*DialogsMenu*/
	DialogsMenu = NewMenu (DIALOGS_ID, CtoPstr("Dialogs"));
	AppendMenu (DialogsMenu, CtoPstr("Wave Dump/D;Mirage KeyPad/R;-);C note;All Notes Off"));
	
	/*  Configs Menu  */
	ConfigsMenu = NewMenu (MIDI_ID, CtoPstr("Configurations"));
	AppendMenu (ConfigsMenu, CtoPstr("Serial Port...;MIDI..."));

	/*  Timer Menu  */
	TimerMenu = NewMenu (TIMER_ID, CtoPstr("Timer"));
	AppendMenu (TimerMenu, CtoPstr("Init Timer;Load Timer;Start Counter;Get Counter;Quit Timer"));


if(OldMac){
		SkelMenu (NonHFileMenu, &DoNHFile, nil,false, false);
}
else{
		SkelMenu (FileMenu, &DoFile, nil,false, false);
		SkelMenu (LoadMenu, &DoLoad, nil, true, false);

		SetItemCmd (FileMenu, 3, 0x1B);
		SetItemMark (FileMenu, 3, (char) LOAD_MENU_ID);
}
	(void) SkelMenu (EditMenu, &DoEdit, nil,false, false);
	if(DebugOn)	(void) SkelMenu (DebugMenu, &DoDebug, nil,false, false);
	(void) SkelMenu (OptionsMenu, &DoOptions, nil,false, false);
	/*(void) SkelMenu (SplitQuickiesMenu, &DoSplitQuickies, nil,false, false);*/
	/*(void) SkelMenu (AmpEnvQuickiesMenu, &DoAmpQuickies, nil,false, false);*/
	/*(void) SkelMenu (FiltEnvQuickiesMenu, &DoFiltQuickies, nil,false, false);*/
	(void) SkelMenu (ConfigsMenu, &DoConfigs, nil,false, true);
/*	(void) SkelMenu (ColorMenu, &DoColor, nil,false, false);
	(void) SkelMenu (TestMenu, &DoTest, nil,false, false);*/
/*	(void) SkelMenu (GraphicsMenu, &DoGraphics, nil,false, false);
	(void) SkelMenu (WindowsMenu, &DoWindows, nil,false, false);	
	(void) SkelMenu (DialogsMenu, &DoDialogs, nil,false, false);
	(void) SkelMenu (TimerMenu, &DoTimer, nil,false, true);*/
}
DoAbout ()
{
	DialogPtr	aboutDialog;		/*/ Dialog pointer for "Calculator Dialog"/*/
	unsigned short about_hit;	/*/ Dialog item that was hit/*/
	short	type;
	Rect	box;
	Handle	item;
		SetDAFont(geneva);
		TextSize (9);
	
					aboutDialog=GetNewDialog(ABOUT_ID, 0, (WindowPtr)-1); 
		SetDAFont(systemFont);	
		TextSize (12);
					about_hit=0;
	say("Welcome to the sound process editor, for the Mehrahj.");
						while((about_hit !=1)) {
							ModalDialog(0, &about_hit);	
							}
					DisposDialog(aboutDialog);	
					/*clear_screen();*/
}

DoFile (item)
Integer	item;
{
	WindowPeek	wPeek;
	WindowPtr		theWindow;
	extern	WindowPtr	ArchWind,PaletteWind,KeysWind;
	switch (item)
	{
		case	NEW: break;
		case	OPEN: break;
		case CLOSE:
			if ((wPeek = (WindowPeek) FrontWindow ()) != nil)
			{
				if (wPeek->windowKind < 0)
					CloseDeskAcc (wPeek->windowKind);
				else
					theWindow=FrontWindow ();
					if((theWindow!=ArchWind)&&
						(theWindow!=PaletteWind)&&
							(theWindow!=KeysWind)){
					SkelRmveWind (theWindow);
					}
			}
		break;
		case SAVE: SaveParameters(); break;
		case QUIT: Quit_Program(); break;
		default: break;
	}
}
DoLoad (item)
Integer	item;
{
	switch (item)
	{
		case	LOAD_WAVE: DoLoadWave(); break;
		case	LOAD_PTCH: DoLoadPatch(); break;
		case	LOAD_MASOS: DoLoadMASOS(); break;
		default: break;
	}
}
DoNHFile (item)/*Non-Hierarchial Version of the File menu*/
Integer	item;
{
	WindowPeek	wPeek;
	WindowPtr		theWindow;
	extern	WindowPtr	ArchWind,PaletteWind,KeysWind;
	switch (item)
	{
		case	NEW_NH: break;
		case	OPEN_NH: break;
		case	LOAD_WAVE_NH: DoLoadWave(); break;
		case	LOAD_PTCH_NH: DoLoadPatch(); break;
		case	LOAD_MASOS_NH: DoLoadMASOS();break;
		case 	CLOSE_NH:
		{
			if ((wPeek = (WindowPeek) FrontWindow ()) != nil)
			{
				if (wPeek->windowKind < 0)
					CloseDeskAcc (wPeek->windowKind);
				else
					theWindow=FrontWindow ();
					if((theWindow!=ArchWind)&&
						(theWindow!=PaletteWind)&&
							(theWindow!=KeysWind)){
					SkelRmveWind (theWindow);
					}
			}
			break;
		}
		case SAVE_NH: SaveParameters(); break;
		case QUIT_NH: Quit_Program(); break;
		default: break;
	}
}
DoEdit (item)
Integer item;
{
			DialogPtr	theDialog;
	extern	DialogPtr	EnvDlg[3];
	extern	DialogPtr	MakeSplitDlg();
	extern	DialogPtr 	EditEnvelope();
	extern	DialogPtr 	ChooseWaveForm(),MakeTuner();
	extern	DialogPtr	MakeMidiProgDlg();
			int			x,y;
	extern	GrafPtr		PaletteWind;
	extern	Boolean		PaletteWindIsVisible;
	extern	int			left;/*left of screen*/
	
	if (!SystemEdit (item - 1))		/* check DA edit choice */
	{
		switch(item){
			case UNDO_ITEM:
			break;
			case CUT_ITEM:
			break;
			case COPY_ITEM:
				if ((FrontWindow () == EnvDlg[0])||
					(FrontWindow () == EnvDlg[1])||
					(FrontWindow () == EnvDlg[2])){
				CopyEnvParms();
				EnableItem(EditMenu,5);
				}
			break;
			case PASTE_ITEM:
				if ((FrontWindow () == EnvDlg[0])||
					(FrontWindow () == EnvDlg[1])||
					(FrontWindow () == EnvDlg[2])){
				PasteEnvParms();
				}
			break;
			case 8:/*key splits*/
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				y=40;
				theDialog=MakeSplitDlg(x,y);
			break;
			case 9:/* choose waveforms */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				y=40;
				theDialog=ChooseWaveForm(0,x,y);
				theDialog=ChooseWaveForm(1,theDialog->portRect.right,y);
				theDialog=ChooseWaveForm(2,x,theDialog->portRect.bottom+20);
				theDialog=ChooseWaveForm(3,theDialog->portRect.right,
							theDialog->portRect.bottom+20);
			break;
			case 10:/* DCA Envelopes */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				y=40;
				theDialog=EditEnvelope(0,x,y);
				x=theDialog->portRect.right;
				theDialog=EditEnvelope(1,x,y);
			break;
			case 11:/* VCF Envelopes */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				y=(PaletteWind->portRect.bottom-
					PaletteWind->portRect.top)/2;
				theDialog=EditEnvelope(2,x,y);
			break;
			case 12:/* Oscillator Tunings */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				theDialog=MakeTuner(0,x,40);
				theDialog=MakeTuner(1,theDialog->portRect.right,40);
				theDialog=MakeTuner(2,x,theDialog->portRect.bottom);
				theDialog=MakeTuner(3,theDialog->portRect.right,
									theDialog->portRect.top);
			break;
			case 13:/* Algorithm Selections */
				AlgSelectWindInit (0);
				AlgSelectWindInit (1);
			break;
			case 14:/* Filter Parameters */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				EditFilters(x,40);
			break;
			case 15:/* LFO Wave */
				if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
				else	x=left;
				DefineLFOWaveForm(x,40);
			break;
			case 16:/* MIDI-to-Program */
				MakeMidiProgDlg();
			break;
			default:
			break;
		}/*end sw*/
	}
}


DoDebug (item)
Integer	item;
{
	GrafPtr	theDialog;
	DialogPtr	MakeMIDIStrDlg();
	int		dlogitem=0;
	int	i,n,theByte;
	extern	char	MIDIString[256];
	char	hexstr[255];
	
	switch (item) {			
		case DEFINE_REGION: 
			DefinetheRgn();
		break;
		case CLOSE_REGION: 
			ClosetheRgn();
		break;
		case 3: 
			theDialog=MakeMIDIStrDlg();
			while((dlogitem !=1)&&(dlogitem !=2)) {
				ModalDialog(nil, &dlogitem);	
			}
			if(dlogitem==1){
				CtoPstr(MIDIString);
				GetDText (theDialog, 3, MIDIString);
				PtoCstr(MIDIString);
				SkelRmveDlog(theDialog);
				/*DBG"MIDI String is:%s\n",MIDIString);*/
				i=0;
				while(MIDIString[i]!='\0'){
					/*start gathering legal characters*/
					n=0;
					while((MIDIString[i] >= '0' && MIDIString[i] <= '9') ||
						 (toupper(MIDIString[i]) >= 'A' &&
						 		 (toupper(MIDIString[i]) <= 'F'))){
						hexstr[n]=MIDIString[i];
						/*DBG"MIDIString[%d]=%c\n",i,MIDIString[i]);*/
						++n;
						++i;
					}
					++i;
					if(n>0){
						hexstr[n]='\0';
						theByte=HexStrToNum(hexstr);
						/*DBG"theByte is %x\n",theByte);*/
						TxMIDIA(theByte);
					}
				}
			}/*end  if*/
		SkelRmveDlog (theDialog);
		break;
		default:
		break;
	}/*end sw*/	
}/*end DoDebug*/

DoSplitQuickies (item)
Integer	item;
{
	extern	int		TopKey[6];
	int	i;
	switch (item) {			
		case 1: /*6 equal splits*/
			TopKey[0]=40;
			TopKey[1]=48;
			TopKey[2]=60;
			TopKey[3]=72;
			TopKey[4]=84;
			TopKey[5]=96;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		case 2:/*5 octave splits*/
			TopKey[0]=47;
			TopKey[1]=59;
			TopKey[2]=71;
			TopKey[3]=83;
			TopKey[4]=96;
			TopKey[5]=36;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		case 3:/*4 equal splits*/
			TopKey[0]=50;
			TopKey[1]=65;
			TopKey[2]=80;
			TopKey[3]=96;
			TopKey[4]=36;
			TopKey[5]=36;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		case 4:/*3 equal splits*/
			TopKey[0]=55;
			TopKey[1]=75;
			TopKey[2]=96;
			TopKey[3]=36;
			TopKey[4]=36;
			TopKey[5]=36;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		case 5:/*2 equal splits*/
			TopKey[0]=66;
			TopKey[1]=96;
			TopKey[2]=36;
			TopKey[3]=36;
			TopKey[4]=36;
			TopKey[5]=36;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		case 6:/*Whole keyboard splits*/
			TopKey[0]=96;
			TopKey[1]=36;
			TopKey[2]=36;
			TopKey[3]=36;
			TopKey[4]=36;
			TopKey[5]=36;
				for(i=0;i<6;i++){
					WriteParameter((i*2),TopKey[i]);
				}
			RestoreSplitItems();
		break;
		default:
		break;
	}/*end sw*/	
}/*end DoSplitQuickies*/

DoMPQuickies (item)
Integer	item;
{
	extern	int MIDI_Prog[16];
	extern	int	PolyCh,OmniMode,MasterTune,OverFlow;
	extern	int	PitchBend,MultiMode,LocalMode;
	int	ch,Temp[25];
	Rect	itemRect;
	Handle	itemHandle;
	int		itemType;
	GrafPtr	theDialog;
	
	GetPort(&theDialog);
	GetDItem(theDialog, 4, &itemType,
							&itemHandle,&itemRect);
	switch (item) {			
		case 1: 
			for(ch=0;ch<16;++ch){
				MIDI_Prog[ch]=ch+1;
				Temp[ch]=MIDI_Prog[ch];
			}
			Temp[16]=PolyCh;/*parm 47 Poly channel 01-16*/
			Temp[17]=OmniMode;/*parm 48 OmniMode On-Off*/
			Temp[18]=MasterTune;/*parm 49 MasterTune 00-99*/
			Temp[19]=OverFlow;/*parm 50 OverFlow On-Off*/
			Temp[20]=PitchBend;/*parm 51 PitchBend 00-12*/
			Temp[21]=MultiMode;/*parm 52 MultiMode On-Off*/
			Temp[22]=LocalMode;/*parm 53 LocalMode On-Off*/
			if(!SendOnlyOnOK){
			WriteConfigParms(Temp);
			}
			InvalRect(&itemRect);
		break;
		case 2:
			for(ch=0;ch<16;++ch){
				MIDI_Prog[ch]=1;
				Temp[ch]=MIDI_Prog[ch];
			}
			Temp[16]=PolyCh;/*parm 47 Poly channel 01-16*/
			Temp[17]=OmniMode;/*parm 48 OmniMode On-Off*/
			Temp[18]=MasterTune;/*parm 49 MasterTune 00-99*/
			Temp[19]=OverFlow;/*parm 50 OverFlow On-Off*/
			Temp[20]=PitchBend;/*parm 51 PitchBend 00-12*/
			Temp[21]=MultiMode;/*parm 52 MultiMode On-Off*/
			Temp[22]=LocalMode;/*parm 53 LocalMode On-Off*/
			if(!SendOnlyOnOK){
			WriteConfigParms(Temp);
			}
			InvalRect(&itemRect);
		break;
		default:
		break;
	}/*end sw*/	
}/*end DoMPQuickies*/

DoWindows(item)
{
	switch (item) {			

		case 	1: 
		/*	HideFrontWind();*/
		break;
		case 	2: 
		/*	ShowHiddenWind();*/
		break;
		default:
		break;
	}/*end sw*/

}
DoDialogs(item)
{
	switch (item) {			

		case 	WAVE_DUMP_ITEM: 
			wave_dump();
		break;

		case	MIRAGE_ITEM:
			KEY_PAD();
		break;

		case	NOTE_ON_ITEM:
			TxMIDIA(0x90);
			TxMIDIA(0x48);
			TxMIDIA(0x64);
		break;

		case	NOTE_OFF_ITEM:
			AllNotesOff();
		break;

		default:
		break;
	}/*end sw*/
}/*End DoDialog*/

DoConfigs(item)
{
	DialogPtr	theDialog;
	extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/
	Boolean		origPort=SerialPort;
	extern	int			ConnectStatus;
			int			origConnectStatus=ConnectStatus;
	int			dlogitem=0;
	extern	DialogPtr	MakeMidiProgDlg();
	char		str[256];
	extern	DialogPtr	MakeConfig();
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	int			itemType;
	Rect		box,itemRect;
	
	switch (item) {			
		case PREFS_ITEM:	
			theDialog=MakeConfig();
			GetDItem(theDialog, RAD1, &itemType,&radHand1,&itemRect);
			GetDItem(theDialog, RAD2, &itemType,&radHand2,&itemRect);
			GetDItem(theDialog, RAD3, &itemType,&radHand3,&itemRect);
			GetDItem(theDialog, RAD4, &itemType,&radHand4,&itemRect);
			origPort=SerialPort;
			while((dlogitem !=1)&&(dlogitem !=2)) {
				ModalDialog(nil, &dlogitem);	
				switch (dlogitem)
				{			
					case RAD1:
						SetCtlValue(radHand1,1);
						SetCtlValue(radHand2,0);
						SerialPort=MODEM;
					break;
					case RAD2:
						SetCtlValue(radHand1,0);
						SetCtlValue(radHand2,1);
						SerialPort=PRINTER;
					break;
					case RAD3:
						ConnectStatus=ASSUMED_CONNECTED;/*needed so Connected()
						 								will respond*/
						if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
							SetCtlValue(radHand3,1);
							SetCtlValue(radHand4,0);
						}
					break;
					case RAD4:
						SetCtlValue(radHand3,0);
						SetCtlValue(radHand4,1);
						ConnectStatus=CONTINUE_ANYWAY;
					break;
					default:
					break;
				}/*end sw dlogitem hit*/
			}
			if(dlogitem==2){/*cancel*/
				SerialPort=origPort;
				ConnectStatus=origConnectStatus;
			}
			SkelRmveDlog (theDialog);
		break;
		case	2:
			MakeMidiProgDlg();
		break;
		default:
		break;
	}/*end sw*/
}/*End DoConfigs*/

DoTimer(item)
{
	switch (item) {			
		case INITTIMER_ITEM:	
			InitTimer(782);
			SysBeep(1);
		break;
		case LOADTIMER_ITEM:	
			LoadTimer(782);
			SysBeep(1);
		break;
		case STARTCOUNT_ITEM:
			StartCounter();
			SysBeep(1);
		break;
		case GETCOUNTER_ITEM:
			counter_value=GetCounter();
			SysBeep(1);
		break;
		case QUITTIMER_ITEM: 
			QuitTimer();
			SysBeep(1);
		break;
		default:
		break;
	}/*end sw*/
}/*End DoTimer*/

DoOption (item)
Integer	item;
{
	GrafPtr	thePort;
	Rect	windRect;
	long	theRefCon;
	
	switch (item) {			
		case REFRESH: 
			/*GetPort (&thePort);
			windRect=thePort->portRect;
			theRefCon=GetWRefCon((WindowPtr)thePort);
			if(theRefCon==MouseWRefCon){
				EraseRect (&windRect);
				DrawControls((WindowPtr)thePort);
				
			}*//*end else*/
			break;
		case ERASE_SCREEN:
			GetPort (&thePort);
			EraseRect (&thePort->portRect);	/* repaint w/background pattern */
			break;
		default:
			break;
	}/*end sw*/	
}

DoColor (item)
Integer	item;
{
	switch (item) {			
		case BACK_BLACK:
			BackColor(blackColor);
			break;
		case BACK_WHITE:
			BackColor(whiteColor);
			break;
		case BACK_RED:
			BackColor(redColor);
			break;
		case BACK_GREEN:
			BackColor(greenColor);
			break;
		case BACK_BLUE:
			BackColor(blueColor);
			break;
		case BACK_CYAN:
			BackColor(cyanColor);
			break;
		case BACK_MAGENTA:
			BackColor(magentaColor);
			break;
		case BACK_YELLOW:
			BackColor(yellowColor);
			break;

		case FORE_BLACK:
			ForeColor(blackColor);
			break;
		case FORE_WHITE:
			ForeColor(whiteColor);
			break;
		case FORE_RED:
			ForeColor(redColor);
			break;
		case FORE_GREEN:
			ForeColor(greenColor);
			break;
		case FORE_BLUE:
			ForeColor(blueColor);
			break;
		case FORE_CYAN:
			ForeColor(cyanColor);
			break;
		case FORE_MAGENTA:
			ForeColor(magentaColor);
			break;
		case FORE_YELLOW:
			ForeColor(yellowColor);
			break;
		default:break;
				}/*end sw*/
}/*end DOCOLOR*/


DoTest (item)
Integer	item;
{
			switch (item) {			
				case TEST: 
					/*test();*/
					break;
				default:
					break;
				}/*end sw*/	
}/*end dotest*/


/*
	Show a window if it's not visible.  Select the window FIRST, then
	show it, so that it comes up in front.  Otherwise it will be drawn
	in back then brought to the front, which is ugly.

	The test for visibility must be done carefully:  the window manager
	stores 255 and 0 for true and false, not real boolean values.
*/

MyShowWindow (wind)
WindowPeek	wind;
{

	if (wind->visible == 0)
	{
		SelectWindow (wind);
		ShowWindow (wind);
	}
}


