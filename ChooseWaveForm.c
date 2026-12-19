/*ChooseWaveForm.c by Barry Kirsch 10/31/89*/
#include"SP.h"
#define	LOC					1002
#define	WAVE_DIALOG			141
#define	OK_ITEM				1
#define	CANCEL_ITEM			2
#define	RENAME_ITEM			5
#define	EDIT_ITEM			6
#define	LOAD_ITEM			8
#define	CHOICE_PICT_ITEM	7
#define	HARM_RAD			9
#define	ONE_MASOS_RAD		10
#define	TWO_MASOS_RAD		11
#define	FOUR_MASOS_RAD		12
#define	INFO_STAT			13

#define	RENAME_DIALOG		142
#define	EDTEXT_ITEM			3

extern	FILE		*fp,*fopen();
extern	int				DebugOn;
/*----Prototypes------*/
extern	int			*ReadParameter();
extern	int			*ParmData;
pascal	void 		RedrawPict ();
		DialogPtr 	ChooseWaveForm(),RenameWave();

		int			OldOscWave;/*stored wave number to be used for cancel*/
		int			OscWave[4];
		RgnHandle	WaveRgn[80];/*regions in the waveform choice dialog box*/
extern	Boolean		IsDefiningRgn,IsFirstPoint;
		DialogPtr	WaveDlg[4];
extern	int			SourceNum[3],DestinationNum[3];
		DialogPtr	RenameDlg=nil;
		char		WaveName[255];
		
static	Event (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt;
	extern		int			PaletteWindIsVisible,left;
				int			x,y;
	extern		GrafPtr		PaletteWind;
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	int			itemType,WhichWaveDlg;
	Rect		box,itemRect;

	WhichWaveDlg=WhichWaveDlgIsThis();
	GetMouse(&pt);
	GetPort (&theDialog);
	GetDItem(theDialog, HARM_RAD, &itemType,&radHand1,&itemRect);
	GetDItem(theDialog, ONE_MASOS_RAD, &itemType,&radHand2,&itemRect);
	GetDItem(theDialog, TWO_MASOS_RAD, &itemType,&radHand3,&itemRect);
	GetDItem(theDialog, FOUR_MASOS_RAD, &itemType,&radHand4,&itemRect);
	switch (item)
	{
		case	HARM_RAD:
			if(OscWave[WhichWaveDlg]>16){
				SetCtlValue(radHand1,1);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,0);
				SetCtlValue(radHand4,0);
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,255);
				SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
				WriteParameter(18,OscWave[WhichWaveDlg]);
				WriteParameter(20,1);
			}
		break;	
		case	ONE_MASOS_RAD:
			if(OscWave[WhichWaveDlgIsThis()]>16){
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,1);
				SetCtlValue(radHand3,0);
				SetCtlValue(radHand4,0);
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
				SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
				WriteParameter(18,OscWave[WhichWaveDlg]);
				WriteParameter(20,2);
			}
		break;	
		case	TWO_MASOS_RAD:
			if(OscWave[WhichWaveDlgIsThis()]>16){
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,1);
				SetCtlValue(radHand4,0);
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
				SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
				WriteParameter(18,OscWave[WhichWaveDlg]);
				WriteParameter(20,3);
			}
		break;	
		case	FOUR_MASOS_RAD:
			if(OscWave[WhichWaveDlgIsThis()]>16){
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,0);
				SetCtlValue(radHand4,1);
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
				SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
				WriteParameter(18,OscWave[WhichWaveDlg]);
				WriteParameter(20,4);
			}
		break;	
		case OK_ITEM:
			SkelRmveDlog(theDialog);
		break;
		case CANCEL_ITEM:
			OscWave[WhichWaveDlgIsThis()]=OldOscWave;
			SkelRmveDlog(theDialog);
		break;
		case RENAME_ITEM:
			RenameWave();
		break;
		case EDIT_ITEM:
			if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
			else	x=left;
			y=40;
			/*EditHarmonics(x,y);*//*temporary*/
			WaveEdWindInit (WhichWaveDlgIsThis());
		break;
		case	LOAD_ITEM:
			DestinationNum[2]=OscWave[WhichWaveDlgIsThis()];
			DoLoadMASOS();
		break;
		case	CHOICE_PICT_ITEM:
			GetMouse(&pt);
			if(IsDefiningRgn){
				MakeRgn(pt,0,0);
			}	
			else{
				Check_WaveRgn(pt);
			}
		break;
		default:
		break;
	}/*end sw item hit*/
}

static	Close ()
{
GrafPtr		thePort;

	GetPort(&thePort);
	SkelRmveWind ((WindowPtr) thePort);
}

static	Clobber ()
{
	DialogPtr	theDialog;
	
	GetPort (&theDialog);
	if(theDialog==WaveDlg[0]) {WaveDlg[0]=nil;}
	else if(theDialog==WaveDlg[1]) {WaveDlg[1]=nil;}
	else if(theDialog==WaveDlg[2]) {WaveDlg[2]=nil;}
	else if(theDialog==WaveDlg[3]) {WaveDlg[3]=nil;}

	else if(theDialog==RenameDlg)	RenameDlg=nil;	
	DisposDialog (theDialog);
}

DialogPtr ChooseWaveForm(WhichWaveDlg,x,y)
int	WhichWaveDlg;
int	x,y;
{
	short	type;
	Rect	box;
	extern		int			left;
	
	/*DBG"in ChooseWaveForm, WhichWaveDlg=%d\n",WhichWaveDlg);*/
	if(WaveDlg[WhichWaveDlg]==nil){/* if it doesn't exist*/
		/*DBG"WaveDlg[WhichWaveDlg]==nil\n");*/
		SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
		if((WhichWaveDlg==0)||(WhichWaveDlg==2)){
			if(PARM_NOT_NULL(73))	OscWave[WhichWaveDlg]=ParmData[0];
		}
		else{
			if(PARM_NOT_NULL(74))	OscWave[WhichWaveDlg]=ParmData[0];
		}
		OldOscWave=OscWave[WhichWaveDlg];/*save value for cancel*/
		WaveDlg[WhichWaveDlg] = GetNewDialog (WAVE_DIALOG, nil, -1L);
		/*DBG"WaveDlg[WhichWaveDlg] Created OK.\n");*/
		(void) SkelDialog (WaveDlg[WhichWaveDlg], Event, Close, Clobber);
		SetDProc (WaveDlg[WhichWaveDlg], 7, RedrawPict);
		DisplayWaveType(WhichWaveDlg);
		

		MoveWindowToLOC (WaveDlg[WhichWaveDlg], x, y, false,
						LOC+WhichWaveDlg);
		if(WhichWaveDlg==0){
			SetWTitle(WaveDlg[WhichWaveDlg],"\pOsc A Pair 1 Waveform");
		}
		else if(WhichWaveDlg==1){
			SetWTitle(WaveDlg[WhichWaveDlg],"\pOsc B Pair 1 Waveform");
		}
		else if(WhichWaveDlg==2){
			SetWTitle(WaveDlg[WhichWaveDlg],"\pOsc A Pair 2 Waveform");
		}
		else if(WhichWaveDlg==3){
			SetWTitle(WaveDlg[WhichWaveDlg],"\pOsc B Pair 2 Waveform");
		}
		ShowWindow(WaveDlg[WhichWaveDlg]);/*make it visible*/
		return (WaveDlg[WhichWaveDlg] );
	}
	else{
		SelectWindow(WaveDlg[WhichWaveDlg]);/*Bring to front*/	
	}
}

pascal void RedrawPict (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Rect	theRect;
	
	SetRect(&theRect,8,24,297,187);
	EraseRect(&theRect);
	DisplaythePict(143,theRect);
	InvertRgn(WaveRgn[OscWave[WhichWaveDlgIsThis()]-1]);
}

/*--------------Check_WaveRgn is called after a mousedown--------*/
Check_WaveRgn(pt)
Point	pt;
{
	int		n;
	Point	thePoint;
	int		WhichWaveDlg;

	/*DBG"In Check_WaveRgn\n");*/
	WhichWaveDlg=WhichWaveDlgIsThis();
	while(StillDown()){
	GetMouse(&thePoint);
		for(n=1;n<=72;n++){
			if(PtInRgn(thePoint,WaveRgn[n-1])){
				if(OscWave[WhichWaveDlg]!=n){
					InvertRgn(WaveRgn[OscWave[WhichWaveDlg]-1]);/*erases old*/
					InvertRgn(WaveRgn[n-1]);
					OscWave[WhichWaveDlg]=n;
					DisplayWaveType(WhichWaveDlg);
				}
				break;
			}
		}
	}/*end while down*/
	SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
	if((WhichWaveDlg==0)||(WhichWaveDlg==2)){
		WriteParameter(73,OscWave[WhichWaveDlg]);
	}
	else{
		WriteParameter(74,OscWave[WhichWaveDlg]);
	}
}

Define_WaveRgn()
{
	Rect	r1,r2,r3,r4;
	int		n;
	
	SetRect(&r1,9,25,80,33);
	SetRect(&r2,81,25,152,33);
	SetRect(&r3,153,25,224,33);
	SetRect(&r4,225,25,296,33);

	for(n=0;n<=17;n++){
		WaveRgn[n+0] = NewRgn();
		OpenRgn();
			FrameRect(&r1);
		CloseRgn(WaveRgn[n+0]);
	
		WaveRgn[n+18] = NewRgn();
		OpenRgn();
			FrameRect(&r2);
		CloseRgn(WaveRgn[n+18]);
	
		WaveRgn[n+36] = NewRgn();
		OpenRgn();
			FrameRect(&r3);
		CloseRgn(WaveRgn[n+36]);
	
		WaveRgn[n+54] = NewRgn();
		OpenRgn();
			FrameRect(&r4);
		CloseRgn(WaveRgn[n+54]);

		OffsetRect(&r1,0,9);
		OffsetRect(&r2,0,9);
		OffsetRect(&r3,0,9);
		OffsetRect(&r4,0,9);
	}/*end for n*/
}

DialogPtr RenameWave()
{
	unsigned short itemHit;
	char		dlogtext[255];
	int		x,y;
	extern	int 	left,right,top,bottom;

	RenameDlg = GetNewDialog (RENAME_DIALOG, nil, -1L);
	SelIText(RenameDlg,EDTEXT_ITEM,0,100);
	x=left+((right-left)-(RenameDlg->portRect.right-
						RenameDlg->portRect.left))/2;
	y=top+((bottom-top)-(RenameDlg->portRect.bottom-
						RenameDlg->portRect.top))/2;
	MoveWindow (RenameDlg, x, y, false);
	ShowWindow(RenameDlg);
	(void) SkelDialog (RenameDlg, nil, nil, Clobber);
	itemHit=0;
	while((itemHit !=1)&&(itemHit !=2)) {
		ModalDialog(0, &itemHit);	
	}
	if(itemHit==1){
		GetDText (RenameDlg, EDTEXT_ITEM, dlogtext);
		PtoCstr(dlogtext);
		strcpy(WaveName,dlogtext);
		/*DBG"the WaveName =%s\n",WaveName);*/
		CtoPstr(dlogtext);
	}
	SkelRmveDlog(RenameDlg);
}


int	WhichWaveDlgIsThis()
{
	GrafPtr	thePort;
	int	WhichWaveDlg;
	
	GetPort(&thePort);
	if(WaveDlg[0]!=nil) if(thePort == WaveDlg[0]) WhichWaveDlg=0;
	if(WaveDlg[1]!=nil) if(thePort == WaveDlg[1]) WhichWaveDlg=1;
	if(WaveDlg[2]!=nil) if(thePort == WaveDlg[2]) WhichWaveDlg=2;
	if(WaveDlg[3]!=nil) if(thePort == WaveDlg[3]) WhichWaveDlg=3;
	return	WhichWaveDlg;
}

DisplayWaveType(WhichWaveDlg)
int	WhichWaveDlg;
{
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	int			itemType;
	Rect		box,itemRect;
	char		theStr[255];
	
	GetDItem(WaveDlg[WhichWaveDlg], HARM_RAD, &itemType,&radHand1,&itemRect);
	GetDItem(WaveDlg[WhichWaveDlg], ONE_MASOS_RAD, &itemType,&radHand2,&itemRect);
	GetDItem(WaveDlg[WhichWaveDlg], TWO_MASOS_RAD, &itemType,&radHand3,&itemRect);
	GetDItem(WaveDlg[WhichWaveDlg], FOUR_MASOS_RAD, &itemType,&radHand4,&itemRect);
	sprintf(theStr,"WaveWindType(OscWave[WhichWaveDlg]=%d",WaveWindType(OscWave[WhichWaveDlg]));
	switch(WaveWindType(OscWave[WhichWaveDlg])){
		case 1:
			SetCtlValue(radHand1,1);
			SetCtlValue(radHand2,0);
			SetCtlValue(radHand3,0);
			SetCtlValue(radHand4,0);
			strcpy(theStr,"1 Page, Harmonically Defined");
			HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,255);
		break;
		case 2:
			SetCtlValue(radHand1,0);
			SetCtlValue(radHand2,1);
			SetCtlValue(radHand3,0);
			SetCtlValue(radHand4,0);
			strcpy(theStr,"1 Page, Loaded From MASOS Disk");
			HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
			break;
		case 3:
			SetCtlValue(radHand1,0);
			SetCtlValue(radHand2,0);
			SetCtlValue(radHand3,1);
			SetCtlValue(radHand4,0);
			strcpy(theStr,"2 Pages, Loaded From MASOS Disk");
			HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
			break;
		case 4:
			SetCtlValue(radHand1,0);
			SetCtlValue(radHand2,0);
			SetCtlValue(radHand3,0);
			SetCtlValue(radHand4,1);
			strcpy(theStr,"4 Pages, Loaded From MASOS Disk");
			HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
			break;
		case 5:
			SetCtlValue(radHand1,0);
			SetCtlValue(radHand2,0);
			SetCtlValue(radHand3,0);
			SetCtlValue(radHand4,0);
			if(OscWave[WhichWaveDlg]<=8){
				strcpy(theStr,"16 Pages, Loaded From MASOS Disk");
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
				break;
			}
			else{
				strcpy(theStr,"32 Pages, Loaded From MASOS Disk");
				HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,0);
				break;						
			}
		break;
		default:
			strcpy(theStr,"UNKNOWN WAVE SIZE and TYPE");
			HiliteDItem (WaveDlg[WhichWaveDlg],LOAD_ITEM,255);
		break;
	}
	CtoPstr(theStr);
	SetDText (WaveDlg[WhichWaveDlg], INFO_STAT, theStr);
	PtoCstr(theStr);
}

UpdateWaveChoice(n)
int	n;
{
	int	WhichWaveDlg;
	
	WhichWaveDlg=WhichWaveDlgIsThis();
	if(OscWave[WhichWaveDlg]!=n){
		InvertRgn(WaveRgn[OscWave[WhichWaveDlg]-1]);/*erases old*/
		InvertRgn(WaveRgn[n-1]);
		OscWave[WhichWaveDlg]=n;
		DisplayWaveType(WhichWaveDlg);
	}
	SetOscPair(1+WhichWaveDlg/2);/*osc pair*/
	if((WhichWaveDlg==0)||(WhichWaveDlg==2)){
		WriteParameter(73,OscWave[WhichWaveDlg]);
	}
	else{
		WriteParameter(74,OscWave[WhichWaveDlg]);
	}
}

DoWaveDlgFilter(theEvent)
EventRecord	*theEvent;
{
	int	evtMods,what,theKey;
	int			WhichWaveDlg,n;

	evtMods = theEvent->modifiers;
	what = theEvent->what;
	theKey = theEvent->message & charCodeMask;
	if((what == keyDown || what == autoKey)){
		WhichWaveDlg=WhichWaveDlgIsThis();
		/*allow cursor keys*/
		n=OscWave[WhichWaveDlg];
		if(theKey==0x1c){/*Left arrow*/
			n-=18;if(n<1) n+=72;
			UpdateWaveChoice(n);
			return false;			
		}
		else if(theKey==0x1d){/*right arrow*/
			n+=18;if(n>72) n-=72;
			UpdateWaveChoice(n);
			return false;			
		}
		else if(theKey==0x1e){/*up arrow*/
			n-=1;if(n<1) n=72;
			UpdateWaveChoice(n);
			return false;			
		}
		else if(theKey==0x1f){/*down arrow*/
			n+=1;if(n>72) n=1;
			UpdateWaveChoice(n);
			return false;			
		}
		else if((theKey==0x0d)||(theKey==0x08)||/*return,Backspace*/
			(theKey==0x03)||(theKey==0x09)){/*enter,tab*/
			return false;
		}
		else{
			SysBeep(1);
			return true;/*did not change event*/
		}
	}
	return false;			
}