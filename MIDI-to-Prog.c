/*setup MIDI Channel /Program assignments*/
/*MIDI-to-Prog.c by Barry Kirsch 1/24/90*/
#include"SP.h"
#define	LOC					1011
#define	MIDIPROG_DIALOG		151
#define	MIDIPROG_PICT		142
#define	OK_ITEM				1
#define	CANCEL_ITEM			2
#define	REVERT_ITEM			3
#define	USR_ITEM			4
#define	SQ					12	/*square size*/
#define	SQMK				9	/*square marker size*/
#define	OMNI_RAD			5
#define	POLY_RAD			6
#define	MULTI_CHK			9
#define	LOCAL_CHK			10
#define	POLY_STAT			7
#define	POLYCHAN_ED			8
#define	POLY_MODE			0
#define	OMNI_MODE			1

extern	FILE	*fp,*fopen();
extern	int		DebugOn;
		int		MIDI_Prog[16];
		int		Orig_MIDI_Prog[16];
		int		OmniMode;/*parameter for 1=Omni or 2=Poly mode*/
		int		PolyCh,MasterTune,OverFlow;
		int		PitchBend,MultiMode,LocalMode;
		int		OrigPolyCh,OrigOmniMode,OrigMasterTune,OrigOverFlow;
		int		OrigPitchBend,OrigMultiMode,OrigLocalMode;
extern	int		SendOnlyOnOK;
extern	Boolean	IsDefiningRgn,IsFirstPoint;
		DialogPtr			MidiProgDlg;

/*----Prototypes------*/
pascal	void RedrawChartPict ();
		int	*ReadConfigParms();
		DialogPtr 	MakeMidiProgDlg();


static	Event (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	char		str[255];
	int			theNum;
	Point		pt;
	Rect	itemRect;
	Handle	itemHandle;
	int		itemType;
	ControlHandle	OmniRadHand,PolyRadHand,MultiButHand,LocalButHand;
	Rect		box,dummyRect;
	
	GetPort(&theDialog);
	GetDItem(theDialog, USR_ITEM, &itemType,&itemHandle,&itemRect);
	GetDItem(theDialog, OMNI_RAD, &itemType,&OmniRadHand,&dummyRect);
	GetDItem(theDialog, POLY_RAD, &itemType,&PolyRadHand,&dummyRect);
	GetDItem(theDialog, MULTI_CHK, &itemType,&MultiButHand,&dummyRect);
	GetDItem(theDialog, LOCAL_CHK, &itemType,&LocalButHand,&dummyRect);
	switch (item)
	{
		case OK_ITEM:
			SendConfigParms();
			SkelRmveDlog(theDialog);
		break;
		case CANCEL_ITEM:
			RestoreOrigConfig();
			SendConfigParms();
			SkelRmveDlog(theDialog);
		break;
		case REVERT_ITEM:
			RestoreOrigConfig();
			SendConfigParms();
			InvalRect(&itemRect);
		break;
		case	USR_ITEM:
			GetMouse(&pt);
			if(IsDefiningRgn){
				MakeRgn(pt,0,0);
			}	
			else{
				Check_ChartRgn(pt);
			}
		break;
		case POLYCHAN_ED:
			GetDText (theDialog, POLYCHAN_ED, str);
			PtoCstr(str);
			theNum=StringToNums(str);
			CtoPstr(str);
			if((theNum>=1)&&(theNum<=16)){
				PolyCh=theNum;
				if(!SendOnlyOnOK) WriteParameter(47,PolyCh);
			}
			else {
				SelIText(theDialog,POLYCHAN_ED,0,100);
			}
		break;
		case	OMNI_RAD:
			SetCtlValue(OmniRadHand,1);
			SetCtlValue(PolyRadHand,0);
			OmniMode=OMNI_MODE;
			HideDItem (theDialog,POLYCHAN_ED);	
			HideDItem (theDialog,POLY_STAT);
			if(!SendOnlyOnOK) WriteParameter(48,OmniMode);
		break;
		case	POLY_RAD:
			SetCtlValue(OmniRadHand,0);
			SetCtlValue(PolyRadHand,1);
			OmniMode=POLY_MODE;
			ShowDItem (theDialog,POLYCHAN_ED);	
			ShowDItem (theDialog,POLY_STAT);
			SelIText(theDialog,POLYCHAN_ED,0,100);
			if(!SendOnlyOnOK) WriteParameter(48,OmniMode);
		break;
		case	MULTI_CHK:
			if(MultiMode == 1){
				SetCtlValue(MultiButHand,0);
				MultiMode=0;
			}
			else{
				SetCtlValue(MultiButHand,1);
				MultiMode=1;
			}
			if(!SendOnlyOnOK) WriteParameter(52,MultiMode);
		break;
		case	LOCAL_CHK:
			if(LocalMode == 1){
				SetCtlValue(LocalButHand,0);
				LocalMode=0;
			}
			else{
				SetCtlValue(LocalButHand,1);
				LocalMode=1;
			}
			if(!SendOnlyOnOK) WriteParameter(53,LocalMode);
		break;
		default:
		break;
	}/*end sw item hit*/
}

static	Close ()
{
GrafPtr		thePort;

	GetPort (&thePort);			/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}


static	Clobber ()
{
DialogPtr	theDialog;
extern	MenuHandle	MPQuickiesMenu;

	GetPort (&theDialog);
	DisposDialog (theDialog);
	MidiProgDlg=nil;
	SkelRmveMenu (MPQuickiesMenu);
}

DialogPtr MakeMidiProgDlg()
{
	short	type;
	Rect	box;
	Rect	itemRect;
	Handle	itemHandle;
	int		itemType;
	ControlHandle	OmniRadHand,PolyRadHand,MultiButHand,LocalButHand;
	Rect	dummyRect;
	char	str[255];
	extern		int			PaletteWindIsVisible,left;
				int			x,y;
	extern		GrafPtr		PaletteWind;
	
	if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
	else	x=left;
			y=40;

	if(MidiProgDlg==nil){/*only create if it doesn't exist*/	
		GetConfigurationParms();
		MidiProgDlg = GetNewDialog (MIDIPROG_DIALOG, nil, -1L);
		SetDProc (MidiProgDlg, USR_ITEM, RedrawChartPict);
		GetDItem(MidiProgDlg, OMNI_RAD, &itemType,&OmniRadHand,&dummyRect);
		GetDItem(MidiProgDlg, POLY_RAD, &itemType,&PolyRadHand,&dummyRect);
		GetDItem(MidiProgDlg, MULTI_CHK, &itemType,&MultiButHand,&dummyRect);
		GetDItem(MidiProgDlg, LOCAL_CHK, &itemType,&LocalButHand,&dummyRect);

		if(OmniMode==1){
			HideDItem (MidiProgDlg,POLYCHAN_ED);	
			HideDItem (MidiProgDlg,POLY_STAT);
			SetCtlValue(OmniRadHand,1);
			}
		else{
			SetCtlValue(PolyRadHand,1);
			SelIText(MidiProgDlg,POLYCHAN_ED,0,100);
		}

		if(MultiMode==1)	SetCtlValue(MultiButHand,1);
		if(LocalMode==1)	SetCtlValue(LocalButHand,1);
		sprintf(str,"%d",PolyCh);
		CtoPstr(str);
		SetDText (MidiProgDlg, POLYCHAN_ED, str);
		PtoCstr(str);
		(void) SkelDialog (MidiProgDlg, Event, Close, Clobber);
		MoveWindowToLOC (MidiProgDlg, x, y, false,LOC);
		ShowWindow(MidiProgDlg);/*make it visible*/
		return (MidiProgDlg );
	}
	else{/*already exists*/
		SelectWindow(MidiProgDlg);
	}

}

pascal void RedrawChartPict (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Rect	theRect;
	int		ch,GridL,GridT,GridR,GridB,l,t,r,b;
	
	GridR=419;
	GridB=223;
	GridL=419-(32*SQ)+1;
	GridT=223-(15*SQ)+1;
	SetRect(&theRect,0,0,419,223);
	EraseRect(&theRect);
	DisplaythePict(MIDIPROG_PICT,theRect);
	for(ch=0;ch<16;++ch){
		if(MIDI_Prog[ch]!=0){
			InvertMarkerRect(ch,MIDI_Prog[ch]);
		}
	}
}

/*--------------Check_ChartRgn is called after a mousedown--------*/
Check_ChartRgn(pt)
Point	pt;
{
	int	n;
	Point	thePoint;
	Rect	MarkRect;
	int		l,t,r,b;
	int		GridL,GridT,GridR,GridB;
	int		channel,program;
	
	GridR=419;
	GridB=223;
	GridL=419-(32*SQ);
	GridT=223-(16*SQ);
	if((pt.h>GridL)&&(pt.v>GridT)&&(pt.h<GridR)&&(pt.v<GridB)){
		l=pt.h-(pt.h%SQ);/*move to left border*/
		r=l+SQMK;
		t=pt.v-((pt.v+4)%SQ);
		b=t+SQMK;
		channel=((t-GridT)/SQ)/*+1*/;
		program=((l-GridL)/SQ)+1;
		/*DBG"channel=%d	program=%d\n",channel,program);*/
		/*SetRect(&MarkRect,l,t,r,b);
		InvertRect(&MarkRect);*/
		if(MIDI_Prog[channel]!=0){
			InvertMarkerRect(channel,MIDI_Prog[channel]);/*de-select*/
		}
		if(MIDI_Prog[channel]==program){
			MIDI_Prog[channel]=0;
		}
		else{
			MIDI_Prog[channel]=program;
			InvertMarkerRect(channel,MIDI_Prog[channel]);/*select*/
		}
		if(!SendOnlyOnOK){
			WriteParameter(31+channel,MIDI_Prog[channel]);
		}
		/*DBG"pt=(%d,%d)  l,t,r,b=(%d,%d,%d,%d)\n",pt.h,pt.v,l,t,r,b);*/
	}
}


InvertMarkerRect(channel,program)
int	channel,program;
{
	int		ch,GridL,GridT,GridR,GridB,l,t,r,b;
	Rect	theRect;
	
	GridR=419;
	GridB=223;
	GridL=419-(32*SQ)+1;
	GridT=223-(15*SQ)+1;
	l=GridL+(program-1)*SQ;/*move to left border*/
	r=l+SQMK;
	t=GridT+(channel-1)*SQ;
	b=t+SQMK;
	SetRect(&theRect,l,t,r,b);
	InvertRect(&theRect);
}

GetConfigurationParms()
{
	int		ch;
	int		*Data;

	if((Data=ReadConfigParms())!=NULL){/*if Data OK*/
		/*parameter 31-53*/
		for(ch=0;ch<16;++ch){
			MIDI_Prog[ch]=Data[ch];/*Midi channel ch plays program x*/
			Orig_MIDI_Prog[ch]=MIDI_Prog[ch];/*Save for revert or cancel*/
		}
		PolyCh=Data[16];/*parm 47 Poly channel 01-16*/
		OmniMode=Data[17];/*parm 48 OmniMode On-Off*/
		MasterTune=Data[18];/*parm 49 MasterTune 00-99*/
		OverFlow=Data[19];/*parm 50 OverFlow On-Off*/
		PitchBend=Data[20];/*parm 51 PitchBend 00-12*/
		MultiMode=Data[21];/*parm 52 MultiMode On-Of*/
		LocalMode=Data[22];/*parm 53 LocalMode On-Of*/
		OrigPolyCh=PolyCh;
		OrigOmniMode=OmniMode;
		OrigMasterTune=MasterTune;
		OrigOverFlow=OverFlow;
		OrigPitchBend=PitchBend;
		OrigMultiMode=MultiMode;
		OrigLocalMode=LocalMode;
	}
}
SendConfigParms()
{
	int	ch,Temp[25];

	for(ch=0;ch<16;++ch){
		Temp[ch]=MIDI_Prog[ch];
	}
	Temp[16]=PolyCh;/*parm 47 Poly channel 01-16*/
	Temp[17]=OmniMode;/*parm 48 OmniMode On-Off*/
	Temp[18]=MasterTune;/*parm 49 MasterTune 00-99*/
	Temp[19]=OverFlow;/*parm 50 OverFlow On-Off*/
	Temp[20]=PitchBend;/*parm 51 PitchBend 00-12*/
	Temp[21]=MultiMode;/*parm 52 MultiMode On-Off*/
	Temp[22]=LocalMode;/*parm 53 LocalMode On-Off*/
	WriteConfigParms(Temp);
}

RestoreOrigConfig()
{
	int	ch;
	
	for(ch=0;ch<16;++ch){
		MIDI_Prog[ch]=Orig_MIDI_Prog[ch];
	}
	PolyCh=OrigPolyCh;
	OmniMode=OrigOmniMode;
	MasterTune=OrigMasterTune;
	OverFlow=OrigOverFlow;
	PitchBend=OrigPitchBend;
	MultiMode=OrigMultiMode;
	LocalMode=OrigLocalMode;
}