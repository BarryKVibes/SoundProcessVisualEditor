/*LFO's.c by Barry Kirsch 3/25/89*/
/*uses offscreen bitmaps to avoid flicker*/
#include"SP.h"
#define	SLIDER_BKGD_PICT		144
#define	SLIDER_PICT				145
#define	VOLUME_DIALOG			144
#define	VOL_USR_ITEM			1
#define	SLIDER_BKGD_H_OFFSET	9

extern	int			*ReadParameter();
extern	int			*ParmData;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	GrafPtr 		NewOffPort ();
		DialogPtr		LFODlg[4];
		DialogPtr 		MakeLFOSlider();
		int				LFO[4];/*0=LFO Freq Osc1,1=LFO Depth Osc1,
									2=LFO Freq Osc2,3=LFO Depth Osc2*/
extern	int				Archoffseth,Archoffsetv;
static	Rect			SliderRect,VolPictRect;
extern	int				ConnectStatus;

DoModalLFO(WhichLFO,pt)
Point	pt;
int	WhichLFO;
{
	int	item = 0;	
	pascal	Boolean	LFOFilterProc();
	PicHandle	thePicture;

	HoldCursor();
	thePicture = GetPicture(SLIDER_BKGD_PICT);
	HLock(thePicture);
	VolPictRect.left=SLIDER_BKGD_H_OFFSET;
	VolPictRect.top=0;
	VolPictRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left+SLIDER_BKGD_H_OFFSET;
	VolPictRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top;
	HUnlock(thePicture);

	thePicture = GetPicture(SLIDER_PICT);
	HLock(thePicture);
	SliderRect.left=0;
	SliderRect.top=0;
	SliderRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left;
	SliderRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top;
	OffsetRect(&SliderRect,10,4);
	HUnlock(thePicture);
	
	LocalToGlobal(&pt);
	LFODlg[WhichLFO]=MakeLFOSlider(WhichLFO,pt.h-Archoffseth,pt.v-Archoffsetv);
	HideCursor();
	item=0;
	while((item !=1)) {
		ModalDialog(LFOFilterProc, &item);	
	}
	SkelRmveDlog (LFODlg[WhichLFO]);
	InitCursor();
}
static Close ()
{
	GrafPtr		thePort;

	GetPort (&thePort);				/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}

static	LFOClobber ()
{
	DialogPtr	theDialog;

	GetPort (&theDialog);
	LFODlg[WhichLFOIsThis()]=nil;
	DisposDialog (theDialog);
}

pascal	Boolean	LFOFilterProc(theDialogPtr,theEvent,item)
DialogPtr		theDialogPtr;
EventRecord    	*theEvent;
int		*item;
{
int		WhichLFO;

	WhichLFO=WhichLFOIsThis();
	FollowLFOSlider(WhichLFO);
	/*get which wave was selected*/
	*item=1;
	return	TRUE;
}


pascal void MakeLFOCntl (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	str[255];
	int		WhichLFO;
	
	WhichLFO=WhichLFOIsThis();
	GetDItem(LFODlg[WhichLFO], VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	ReDrawLFOSlider();
	sprintf(str,"%d",LFO[WhichLFO]);
	TextFont(geneva);
	TextSize(9);
	MoveToDrawCstr(itemRect.right-15,LFO[WhichLFO]+9,str);
}

DialogPtr MakeLFOSlider(WhichLFO,x,y)
int	WhichLFO,x, y;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];
	DialogPtr	theDialog;
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichLFO){
			case	0:
				SetOscPair(1);
				if(PARM_NOT_NULL(76))	
					LFO[WhichLFO]=ParmData[0];
			break;
			case	1:
				SetOscPair(1);
				if(PARM_NOT_NULL(77))	
					LFO[WhichLFO]=ParmData[0];
			break;
			case	2:
				SetOscPair(2);
				if(PARM_NOT_NULL(76))	
					LFO[WhichLFO]=ParmData[0];
			break;
			case	3:
				SetOscPair(2);
				if(PARM_NOT_NULL(77))	
					LFO[WhichLFO]=ParmData[0];
			break;
			default:	break;
		}
	}
	theDialog = GetNewDialog (VOLUME_DIALOG, nil, -1L);
	GetDItem(theDialog, VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	MoveWindow (theDialog, x-(itemRect.right-itemRect.left)/2, y-(63-LFO[WhichLFO]+10), false);
	SetDProc (theDialog, VOL_USR_ITEM, MakeLFOCntl);
	ShowHide(theDialog,TRUE);
	(void) SkelDialog (theDialog, nil, Close, LFOClobber);
	return (theDialog);
}

FollowLFOSlider(WhichLFO)
int	WhichLFO;
{
	Point	pt,SliderPt;
	GrafPtr	thePort;
	Handle	itemHandle;
	int		itemType;

	GetPort(&thePort);
	while(StillDown()){
		GetMouse(&SliderPt);
		if(SliderPt.v<VolPictRect.top+10) SliderPt.v=VolPictRect.top+10;
		if(SliderPt.v>=VolPictRect.bottom-9) SliderPt.v=VolPictRect.bottom-9;
		if(pt.v!=SliderPt.v){
			pt.v=SliderPt.v;/*save old point*/
			LFO[WhichLFO]=63-(pt.v-VolPictRect.top)+10;
			ReDrawLFOSlider();
		}
		GetMouse(&SliderPt);
	}/*end while still down*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichLFO){
			case	0:
				SetOscPair(1);
				WriteParameter(76,LFO[WhichLFO]);break;
			case	1:
				SetOscPair(1);
				WriteParameter(77,LFO[WhichLFO]);break;
			case	2:
				SetOscPair(2);
				WriteParameter(76,LFO[WhichLFO]);break;
			case	3:
				SetOscPair(2);
				WriteParameter(77,LFO[WhichLFO]);break;
			default:	break;
		}/*end sw*/
	}/*end if connected*/
}
ReDrawLFOSlider()
{	
	int	n,l,t,r,b;
	char	str[255];
	Point	pt;
	GrafPtr	myOffPort,thePort;
	Handle	itemHandle;
	int		itemType;
	Rect	tempRect,offRect;
	int	WhichLFO;
	
	GetPort(&thePort);
	WhichLFO=WhichLFOIsThis();
	n=LFO[WhichLFO];
	tempRect=SliderRect;
	OffsetRect(&tempRect,0,63-n);
	offRect=thePort->portRect;
	myOffPort = NewOffPort (offRect);
	SetPort(myOffPort);/*draw to offscreen*/
		DisplaythePict(SLIDER_BKGD_PICT,VolPictRect);
		DisplaythePict(SLIDER_PICT,tempRect);
		if((WhichLFO==0)||(WhichLFO==2)){/*LFO Frequency*/
			if(LFO[WhichLFO]>0){
				sprintf(str,"%1.1fHz",0.3+(LFO[WhichLFO]-1)*0.399 /*0.3968253968*/);
			}
			else{
				strcpy(str,"Rnd");
			}
		}
		else	sprintf(str,"%d",LFO[WhichLFO]);
		TextFont(geneva);
		TextSize(9);
		MoveToDrawCstr(tempRect.right+2,tempRect.bottom-1,str);
	SetPort(thePort);/*give back old port (must be before copybits)*/
	/*copy from offscreen to window port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&offRect,&thePort->portRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}
WhichLFOIsThis()
{
	int	n,WhichLFO=0;/*0=LFO Freq Osc1,1=LFO Depth Osc1,
						2=LFO Freq Osc2,3=LFO Depth Osc2*/
	GrafPtr	thePort;
	
	GetPort(&thePort);
	for(n=0;n<=3;++n){
		if(LFODlg[n]!=nil){
			if(thePort == LFODlg[n]){
				return	n;
			}
		}
	}
	return	0;
}
