/***********Sound Process Editor****************/
/*			Barry Kirsch	2/18/90				*/
/*	Options.c module							*/
/*					CODE HISTORY				*/
/*2/18/90	Made this module					*/
#include"SP.h"

extern	int			SendOnlyOnOK;
#define	SENDWHEN_MITEM	1
#define	CLEANUP_MITEM	2
#define	HIDEPAL_MITEM	3

DoOptions(item)
{
	extern	MenuHandle	OptionsMenu;
	extern	Boolean		PaletteWindIsVisible;
	
	extern	GrafPtr		MouseWind;
	extern	GrafPtr		KeysWind;
	extern	GrafPtr		SplitDlg;
	extern	GrafPtr		PaletteWind;
	extern	GrafPtr		AlgSelectWind[2];
	extern	GrafPtr		MidiProgDlg;
	extern	GrafPtr		ConfigDlg;
	extern	GrafPtr		ArchWind;
	extern	GrafPtr		ConfigDlg;
	extern	GrafPtr		EnvDlg[3];
	extern	DialogPtr	WaveDlg[4];
	
	switch (item) {			
		case SENDWHEN_MITEM:	
			if(SendOnlyOnOK){
				SendOnlyOnOK=FALSE;
				SetItem(OptionsMenu,SENDWHEN_MITEM,"\pSend on every change");
			}
			else{
				SendOnlyOnOK=TRUE;
				SetItem(OptionsMenu,SENDWHEN_MITEM,"\pSend Only on O.K.");
			}
		break;
		case CLEANUP_MITEM:/*Cleanup All Windows that Are open*/	
			CleanUpWindows();
		break;
		case HIDEPAL_MITEM:/*Hide/Show Palette*/	
			if(!PaletteWindIsVisible){
				ShowHide(PaletteWind,TRUE);/*Make it visible*/
				PaletteWindIsVisible=TRUE;
				SetItem(OptionsMenu,HIDEPAL_MITEM,"\pHide Palette");
				CleanUpWindows();
			}
			else if(PaletteWindIsVisible){
				ShowHide(PaletteWind,FALSE);/*Make it invisible*/
				PaletteWindIsVisible=FALSE;
				SetItem(OptionsMenu,HIDEPAL_MITEM,"\pShow Palette");
				CleanUpWindows();
			}
		break;
		default:
		break;
	}/*end sw*/
}/*End DoOptions*/

CleanUpWindows()
{
	Rect	theRect;
	int		l,t,r,b;
	GrafPtr	thePort;
	extern	int	left,top,right,bottom;
	
	GetPort(&thePort);
	l=screenBits.bounds.left;
	r=screenBits.bounds.right;
	t=screenBits.bounds.top;
	b=screenBits.bounds.bottom;
	if(PaletteWindIsVisible){/*Base it on PaletteWind*/
		if(WaveDlg[0]!=nil)
			MoveWindow (WaveDlg[0],
				PaletteWind->portRect.right,top+40,false);
		if(WaveDlg[1]!=nil)
			MoveWindow (WaveDlg[1],
				PaletteWind->portRect.right+100,top+40,false);
		if(WaveDlg[2]!=nil)
			MoveWindow (WaveDlg[2],
				PaletteWind->portRect.right,top+200,false);
		if(WaveDlg[3]!=nil)
			MoveWindow (WaveDlg[3],
				PaletteWind->portRect.right+100,top+200,false);
		if(SplitDlg!=nil)
			MoveWindow (SplitDlg,
				PaletteWind->portRect.right,top+40,false);
		if(AlgSelectWind[0]!=nil)
			MoveWindow (AlgSelectWind[0],
				PaletteWind->portRect.right,top+40,false);
		if(AlgSelectWind[1]!=nil)
			MoveWindow (AlgSelectWind[1],
				PaletteWind->portRect.right,top+40,false);
		if(MidiProgDlg!=nil)
			MoveWindow (MidiProgDlg,
				PaletteWind->portRect.right,top+40,false);
		if(ConfigDlg!=nil)
			MoveWindow (ConfigDlg,
				PaletteWind->portRect.right,top+40,false);
		if(ArchWind!=nil){
			MoveWindow (ArchWind,
				PaletteWind->portRect.right,top+40,false);
			/*problem with updating resized window
			 (resized is not passed to update()*/
			/*SetRect (&theRect, l+PaletteWind->portRect.right,t+40, r,b-70);
			SizeWindow(ArchWind,theRect.right-theRect.left,
									theRect.bottom-theRect.top,TRUE);*/
		}
		if(ConfigDlg!=nil)
			MoveWindow (ConfigDlg,
				PaletteWind->portRect.right,top+40,false);
		if(EnvDlg[0]!=nil)
			MoveWindow (EnvDlg[0],
				PaletteWind->portRect.right,top+40,false);
		if(EnvDlg[1]!=nil){
			if(EnvDlg[0]!=nil){/*Base Osc 2's on Osc 1's env*/
				MoveWindow (EnvDlg[1],
				EnvDlg[0]->portRect.right,top+40,false);
			}
			else {
				MoveWindow (EnvDlg[1],PaletteWind->portRect.right,
						top+40,false);
			}
		}
		if(EnvDlg[2]!=nil)
			MoveWindow (EnvDlg[2],
				PaletteWind->portRect.right,
				EnvDlg[0]->portRect.bottom+20,false);
	}/*End if Palette Visible*/
	if(!PaletteWindIsVisible){/*Leftof Screen*/
		if(WaveDlg[0]!=nil)
			MoveWindow (WaveDlg[0],0,top+40,false);
		if(WaveDlg[1]!=nil)
			MoveWindow (WaveDlg[1],100,top+40,false);
		if(WaveDlg[2]!=nil)
			MoveWindow (WaveDlg[2],0,top+200,false);
		if(WaveDlg[3]!=nil)
			MoveWindow (WaveDlg[3],100,top+200,false);
		if(SplitDlg!=nil)
			MoveWindow (SplitDlg,0,top+40,false);
		if(AlgSelectWind[0]!=nil)
			MoveWindow (AlgSelectWind[0],0,top+40,false);
		if(AlgSelectWind[1]!=nil)
			MoveWindow (AlgSelectWind[1],0,top+40,false);
		if(MidiProgDlg!=nil)
			MoveWindow (MidiProgDlg,0,top+40,false);
		if(ArchWind!=nil){
			MoveWindow (ArchWind,0,top+40,false);
			SetRect (&theRect, l,t+40, r,b-70);
			SizeWindow(&ArchWind,theRect.right-theRect.left,
									theRect.bottom-theRect.top,TRUE);
		}
		if(ConfigDlg!=nil)
			MoveWindow (ConfigDlg,0,top+40,false);
		if(EnvDlg[0]!=nil)
			MoveWindow (EnvDlg[0],0,top+40,false);
		if(EnvDlg[1]!=nil){
			if(EnvDlg[0]!=nil){/*Base Osc 2's on Osc 1's env*/
				MoveWindow (EnvDlg[1],
				EnvDlg[0]->portRect.right,top+40,false);
			}
			else {
				MoveWindow (EnvDlg[1],0,top+40,false);
			}
		}
		if(EnvDlg[2]!=nil)
			MoveWindow (EnvDlg[2],
				0,EnvDlg[0]->portRect.bottom+20,false);
	}/*End if Palette InVisible*/
}