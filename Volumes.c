/*Volumes.c by Barry Kirsch 3/25/89*/
/*uses offscreen bitmaps to avoid flicker*/
#include"SP.h"
#define	SLIDER_BKGD_PICT		144
#define	SLIDER_PICT				145
#define	VOLUME_DIALOG			144
#define	VOL_USR_ITEM			1
#define	SLIDER_BKGD_H_OFFSET	9

extern	int			*ReadParameter();
extern	int			*ParmData;
extern	GrafPtr 		NewOffPort ();
		DialogPtr		VolDlg[7];
		DialogPtr 		MakeVolumeSlider();
		int				Volume[7];
extern	int				Archoffseth,Archoffsetv;
static	Rect			SliderRect,VolPictRect;
extern	int				ConnectStatus;

DoModalVol(WhichVol,pt)
Point	pt;
int	WhichVol;
{
	int	item = 0;	
	pascal	Boolean	VolFilterProc();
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
	VolDlg[WhichVol]=MakeVolumeSlider(WhichVol,pt.h-Archoffseth,pt.v-Archoffsetv);
	HideCursor();
	item=0;
	while((item !=1)) {
		ModalDialog(VolFilterProc, &item);	
	}
	SkelRmveDlog (VolDlg[WhichVol]);
	InitCursor();
}
static Close ()
{
	GrafPtr		thePort;

	GetPort (&thePort);				/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}

static	VolClobber ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	VolDlg[WhichVolIsThis()]=nil;
	DisposeWindow ((WindowPtr) theDialog);
}

pascal	Boolean	VolFilterProc(theDialogPtr,theEvent,item)
DialogPtr		theDialogPtr;
EventRecord    	*theEvent;
int		*item;
{
int		WhichVol;

	WhichVol=WhichVolIsThis();
	FollowVolumeSlider(WhichVol);
	/*get which wave was selected*/
	*item=1;
	return	TRUE;
}


pascal void MakeVolCntl (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	str[255];
	int		WhichVol;
	
	WhichVol=WhichVolIsThis();
	GetDItem(VolDlg[WhichVol], VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	ReDrawVolSlider();
	sprintf(str,"%d",Volume[WhichVol]);
	TextFont(geneva);
	TextSize(9);
	MoveToDrawCstr(itemRect.right-15,Volume[WhichVol]+9,str);
}

DialogPtr MakeVolumeSlider(WhichVol,x,y)
int	WhichVol,x, y;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];

	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichVol){
			case	0:
				SetOscPair(1);
				if(PARM_NOT_NULL(80))
					Volume[WhichVol]=ParmData[0];
			break;
			case	1:
				SetOscPair(1);
				if(PARM_NOT_NULL(81))
					Volume[WhichVol]=ParmData[0];
			break;
			case	2:
				SetOscPair(2);
				if(PARM_NOT_NULL(80))
					Volume[WhichVol]=ParmData[0];
			break;
			case	3:
				SetOscPair(2);
				if(PARM_NOT_NULL(81))
					Volume[WhichVol]=ParmData[0];
			break;
			case	4:
				SetOscPair(1);
				if(PARM_NOT_NULL(82))
					Volume[WhichVol]=ParmData[0];
			break;
			case	5:
				SetOscPair(2);
				if(PARM_NOT_NULL(82))
					Volume[WhichVol]=ParmData[0];
			break;
			case	6:
				if(PARM_NOT_NULL(98))
					Volume[WhichVol]=ParmData[0];
			break;
			default:	break;
		}
	}
	VolDlg[WhichVol] = GetNewDialog (VOLUME_DIALOG, nil, -1L);
	GetDItem(VolDlg[WhichVol], VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	MoveWindow (VolDlg[WhichVol], x-(itemRect.right-itemRect.left)/2, y-(63-Volume[WhichVol]+10), false);
	SetDProc (VolDlg[WhichVol], VOL_USR_ITEM, MakeVolCntl);
	ShowHide(VolDlg[WhichVol],TRUE);
	(void) SkelDialog (VolDlg[WhichVol], nil, Close, VolClobber);
	return (VolDlg[WhichVol]);
}

FollowVolumeSlider(WhichVol)
int	WhichVol;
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
			Volume[WhichVol]=63-(pt.v-VolPictRect.top)+10;
			ReDrawVolSlider();
		}
		GetMouse(&SliderPt);
	}/*end while still down*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichVol){
			case	0:
				SetOscPair(1);
				WriteParameter(80,Volume[WhichVol]);break;
			case	1:
				SetOscPair(1);
				WriteParameter(81,Volume[WhichVol]);break;
			case	2:
				SetOscPair(2);
				WriteParameter(80,Volume[WhichVol]);break;
			case	3:
				SetOscPair(2);
				WriteParameter(81,Volume[WhichVol]);break;
			case	4:
				SetOscPair(1);
				WriteParameter(82,Volume[WhichVol]);break;
			case	5:
				SetOscPair(2);
				WriteParameter(82,Volume[WhichVol]);break;
			case	6:
				WriteParameter(98,Volume[WhichVol]);break;
			default:	break;
		}/*end sw*/
	}/*end if connected*/
}
ReDrawVolSlider()
{	
	int	n,l,t,r,b;
	char	str[255];
	Point	pt;
	GrafPtr	myOffPort,thePort;
	Handle	itemHandle;
	int		itemType;
	Rect	tempRect,offRect;
	int	WhichVol;
	
	GetPort(&thePort);
	WhichVol=WhichVolIsThis();
	n=Volume[WhichVol];
	tempRect=SliderRect;
	OffsetRect(&tempRect,0,63-n);
	offRect=thePort->portRect;
	myOffPort = NewOffPort (offRect);
	SetPort(myOffPort);/*draw to offscreen*/
		DisplaythePict(SLIDER_BKGD_PICT,VolPictRect);
		DisplaythePict(SLIDER_PICT,tempRect);
		sprintf(str,"%d",Volume[WhichVol]);
		TextFont(geneva);
		TextSize(9);
		MoveToDrawCstr(tempRect.right+2,tempRect.bottom,str);
	SetPort(thePort);/*give back old port (must be before copybits)*/
	/*copy from offscreen to window port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&offRect,&thePort->portRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}
WhichVolIsThis()
{
	int	n,WhichVol=0;/*0=VolAOsc1,1=VolBOsc1,2=VolAOsc2,
						3=VolBOsc2,4=Vol1,5=Vol2,6=PCHvol*/
	GrafPtr	thePort;
	
	GetPort(&thePort);
	for(n=0;n<=6;++n){
		if(VolDlg[n]!=nil){
			if(thePort == VolDlg[n]){
				return	n;
			}
		}
	}
	return	0;
}

GetVolInfo(WhichVol)
int	WhichVol;
{
}
