/*Transpose.c by Barry Kirsch 3/25/89*/
/*uses offscreen bitmaps to avoid flicker*/
#include"SP.h"
#define	SLIDER_BKGD_PICT		144
#define	SLIDER_PICT				145
#define	VOLUME_DIALOG			144
#define	VOL_USR_ITEM			1
#define	SLIDER_BKGD_H_OFFSET	9

extern	int			*ReadParameter();
extern	int			*ParmData;
extern	FILE			*fp,*fopen();
extern	int				DebugOn;
extern	GrafPtr 		NewOffPort ();
		DialogPtr		TransposeDlg[2];
		DialogPtr 		MakeTransposeSlider();
		int				Transpose[2];
extern	int				Archoffseth,Archoffsetv;
static	Rect			SliderRect,VolPictRect;
extern	int				ConnectStatus;
DoModalTranspose(WhichTrans,pt)
Point	pt;
int	WhichTrans;
{
	int	item = 0;	
	pascal	Boolean	TransposeFilterProc();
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
	OffsetRect(&SliderRect,10,5);
	HUnlock(thePicture);
	
	LocalToGlobal(&pt);
	TransposeDlg[WhichTrans]=MakeTransposeSlider(WhichTrans,pt.h-Archoffseth,pt.v-Archoffsetv);
	HideCursor();
	item=0;
	while((item !=1)) {
		ModalDialog(TransposeFilterProc, &item);	
	}
	SkelRmveDlog (TransposeDlg[WhichTrans]);
	InitCursor();
}
static Close ()
{
	GrafPtr		thePort;

	GetPort (&thePort);				/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}

static	Clobber ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	TransposeDlg[WhichTransIsThis()]=nil;
	DisposeWindow (theDialog);
}

pascal	Boolean	TransposeFilterProc(theDialogPtr,theEvent,item)
DialogPtr		theDialogPtr;
EventRecord    	*theEvent;
int		*item;
{
int		WhichTrans;

	WhichTrans=WhichTransIsThis();
	FollowTransposeSlider(WhichTrans);
	/*get which wave was selected*/
	*item=1;
	return	TRUE;
}


pascal void MakeTransCntl (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	str[255];
	int		WhichTrans;
	
	WhichTrans=WhichTransIsThis();
	GetDItem(TransposeDlg[WhichTrans], VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	ReDrawTransSlider();
}

DialogPtr MakeTransposeSlider(WhichTrans,x,y)
int	WhichTrans,x, y;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];

	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichTrans){
			case	0:
				SetOscPair(1);
				if(PARM_NOT_NULL(97))
					Transpose[WhichTrans]=ParmData[0];
			break;
			case	1:
				SetOscPair(2);
				if(PARM_NOT_NULL(97))
					Transpose[WhichTrans]=ParmData[0];
			break;
			default:	break;
		}
	}
	TransposeDlg[WhichTrans] = GetNewDialog (VOLUME_DIALOG, nil, -1L);
	GetDItem(TransposeDlg[WhichTrans], VOL_USR_ITEM, &itemType,&itemHandle,&itemRect);
	MoveWindow (TransposeDlg[WhichTrans], x-(itemRect.right-itemRect.left)/2, y-(60-Transpose[WhichTrans]+13), false);
	SetDProc (TransposeDlg[WhichTrans], VOL_USR_ITEM, MakeTransCntl);
	ShowHide(TransposeDlg[WhichTrans],TRUE);
	(void) SkelDialog (TransposeDlg[WhichTrans], nil, Close, Clobber);
	return (TransposeDlg[WhichTrans]);
}

FollowTransposeSlider(WhichTrans)
int	WhichTrans;
{
	Point	pt,SliderPt;
	GrafPtr	thePort;
	Handle	itemHandle;
	int		itemType;

	GetPort(&thePort);
	while(StillDown()){
		GetMouse(&SliderPt);
		if(SliderPt.v<VolPictRect.top+13) SliderPt.v=VolPictRect.top+13;
		if(SliderPt.v>=VolPictRect.bottom-9) SliderPt.v=VolPictRect.bottom-9;
		if(pt.v!=SliderPt.v){
			pt.v=SliderPt.v;/*save old point*/
		Transpose[WhichTrans]=60-(pt.v-VolPictRect.top)+13;
		ReDrawTransSlider();
		}
		GetMouse(&SliderPt);
	}/*end while still down*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		switch(WhichTrans){
			case	0:
				SetOscPair(1);
				WriteParameter(97,Transpose[WhichTrans]);break;
			case	1:
				SetOscPair(2);
				WriteParameter(97,Transpose[WhichTrans]);break;
			default:	break;
		}/*end sw*/
	}/*end if connected*/
}
ReDrawTransSlider()
{	
	int	n,l,t,r,b;
	char	str[255],tempstr[255];
	Point	pt;
	GrafPtr	myOffPort,thePort;
	Handle	itemHandle;
	int		itemType;
	Rect	tempRect,offRect;
	int		WhichTrans,octave;
	
	GetPort(&thePort);
	WhichTrans=WhichTransIsThis();
	n=Transpose[WhichTrans];
	tempRect=SliderRect;
	OffsetRect(&tempRect,0,60-n);
	offRect=thePort->portRect;
	myOffPort = NewOffPort (offRect);
	SetPort(myOffPort);/*draw to offscreen*/
		DisplaythePict(SLIDER_BKGD_PICT,VolPictRect);
		DisplaythePict(SLIDER_PICT,tempRect);
		tempstr[0]='\0';
		strcat(tempstr,"C4>");
		octave=5-Transpose[WhichTrans]/12;
		switch(Transpose[WhichTrans]%12){
			case	0:	sprintf(str,"%s%c%d",tempstr,'C',octave);break;
			case	1:	sprintf(str,"%s%c%d",tempstr,'B',octave);break;
			case	2:	sprintf(str,"%s%c%d%c",tempstr,'A',octave,'+');break;
			case	3:	sprintf(str,"%s%c%d",tempstr,'A',octave);break;
			case	4:	sprintf(str,"%s%c%d%c",tempstr,'G',octave,'+');break;
			case	5:	sprintf(str,"%s%c%d",tempstr,'G',octave);break;
			case	6:	sprintf(str,"%s%c%d%c",tempstr,'F',octave,'+');break;
			case	7:	sprintf(str,"%s%c%d",tempstr,'F',octave);break;
			case	8:	sprintf(str,"%s%c%d",tempstr,'E',octave);break;
			case	9:	sprintf(str,"%s%c%d%c",tempstr,'D',octave,'+');break;
			case	10:	sprintf(str,"%s%c%d",tempstr,'D',octave);break;
			case	11:	sprintf(str,"%s%c%d%c",tempstr,'C',octave,'+');break;
		}
	TextFont(geneva);
	TextSize(9);
	MoveToDrawCstr(tempRect.right+2,tempRect.bottom,str);
	SetPort(thePort);/*give back old port (must be before copybits)*/
	/*copy from offscreen to window port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&offRect,&thePort->portRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}
WhichTransIsThis()
{
	int	n,WhichTrans=0;/*0=Osc1,1=Osc2*/
	GrafPtr	thePort;
	
	GetPort(&thePort);
	for(n=0;n<=1;++n){
		if(TransposeDlg[n]!=nil){
			if(thePort == TransposeDlg[n]){
				return	n;
			}
		}
	}
	return	0;
}