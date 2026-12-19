/***********Sound Process Editor****************/
/*			Barry Kirsch	4/17/90				*/
/*	Disk Functions.c module						*/

#include"SP.h"
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	int			SendOnlyOnOK;
		int			SourceNum[3],DestinationNum[3];
pascal 	void 		DrawSrc ();
pascal 	void 		DrawDest ();
extern	DialogPtr	LoadDlg[3];
static	int			MinSrc[3],MaxSrc[3];
static	int			MinDest[3],MaxDest[3];

#define	LOAD_ID			155

#define	LOAD_TXT		3
#define	LB1				4/*Lower Bank 1 radio button*/
#define	LB2				5
#define	LB3				6
#define	UB1				7/*Upper Bank 1 radio button*/
#define	UB2				8
#define	UB3				9
#define	SRC_TXT			10
#define	SRC_USR			11
#define	DEST_TXT		12
#define	DEST_USR		13
#define	SRC_NUM_TXT		14
#define	DEST_NUM_TXT	15
#define	HEX				1
#define	DEC				2

static Clobber()
{
	DialogPtr	theDialog;
	int			WhichLoadDlg;
	
	GetPort (&theDialog);
	LoadDlg[WhichLoadDlg]=nil;
	DisposeWindow (theDialog);
}

DoLoadWave()
{
	unsigned short itemHit;
	Handle		SrcHandle,DestHandle;
	ControlHandle	radHand1,radHand2,radHand3,radHand4,radHand5,radHand6;
	int			itemType;
	Rect		box,itemRect,SrcRect,DestRect;
	char		theStr[255];
	
	WriteParameter(13,1);
	WriteParameter(14,1);
	WriteParameter(15,SourceNum[0]);
	WriteParameter(16,DestinationNum[0]);
	LoadDlg[0]=GetNewDialog(LOAD_ID, 0, (WindowPtr)-1);
	MinSrc[0]=1;MaxSrc[0]=72;
	MinDest[0]=1;MaxDest[0]=72;
	SetDProc (LoadDlg[0], SRC_USR, DrawSrc);
	SetDProc (LoadDlg[0], DEST_USR, DrawDest);
	(void) SkelDialog (LoadDlg[0], nil, nil, Clobber);
	GetDItem(LoadDlg[0], LB1, &itemType,&radHand1,&itemRect);
	GetDItem(LoadDlg[0], LB2, &itemType,&radHand2,&itemRect);
	GetDItem(LoadDlg[0], LB3, &itemType,&radHand3,&itemRect);
	GetDItem(LoadDlg[0], UB1, &itemType,&radHand4,&itemRect);
	GetDItem(LoadDlg[0], UB2, &itemType,&radHand5,&itemRect);
	GetDItem(LoadDlg[0], UB3, &itemType,&radHand6,&itemRect);
	GetDItem(LoadDlg[0], SRC_USR, &itemType,&SrcHandle,&SrcRect);
	GetDItem(LoadDlg[0], DEST_USR, &itemType,&DestHandle,&DestRect);
	
	SetDText (LoadDlg[0], LOAD_TXT, "\pLoad Wave from Soundprocess:");
	SetDText (LoadDlg[0], SRC_TXT, "\pSource:  Enter Soundprocess wave number, 1 to 72.");
	SetDText (LoadDlg[0], DEST_TXT, "\pDestination:  Enter Soundprocess wave number 1 to 72.");
	sprintf(theStr,"%d",SourceNum[0]);CtoPstr(theStr);
	SetDText (LoadDlg[0], SRC_NUM_TXT, theStr);PtoCstr(theStr);
	sprintf(theStr,"%d",DestinationNum[0]);CtoPstr(theStr);
	SetDText (LoadDlg[0], DEST_NUM_TXT, theStr);PtoCstr(theStr);

	SetCTitle(radHand1,"\pBank #1");
	SetCTitle(radHand2,"\pBank #2");
	SetCTitle(radHand3,"\pBank #3");
	HideControl(radHand4);
	HideControl(radHand5);
	HideControl(radHand6);
	SetCtlValue(radHand1,1);
	ShowWindow(LoadDlg[0]);

	itemHit=0;
	while((itemHit !=1)&&(itemHit !=2)) {
		ModalDialog(0, &itemHit);	
		switch (itemHit)
		{		
			case LB1:
				SetCtlValue(radHand1,1);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,0);
				WriteParameter(14,1);
			break;
			case LB2:
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,1);
				SetCtlValue(radHand3,0);
				WriteParameter(14,2);
			break;
			case LB3:
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,1);
				WriteParameter(14,3);
			break;
			case SRC_USR:
				FollowSrc();
			break;
			case DEST_USR:
				FollowDest();
			break;
			default:
			break;
		}/*end sw item hit*/
	}/*end while not OK button*/
	if(itemHit==1){
		WriteParameter(15,SourceNum[0]);
		WriteParameter(16,DestinationNum[0]);
		ExecuteDiskFunction();
	}
	SkelRmveDlog(LoadDlg[0]);
}/*end doLoadWave*/

DoLoadPatch()
{
	unsigned short itemHit;
	Handle		SrcHandle,DestHandle;
	ControlHandle	radHand1,radHand2,radHand3,radHand4,radHand5,radHand6;
	int			itemType;
	Rect		box,itemRect,SrcRect,DestRect;
	char		theStr[255];

	WriteParameter(13,2);
	WriteParameter(14,1);
	WriteParameter(15,SourceNum[1]);
	WriteParameter(16,DestinationNum[1]);
	LoadDlg[1]=GetNewDialog(LOAD_ID, 0, (WindowPtr)-1); 
	MinSrc[1]=1;MaxSrc[1]=48;
	MinDest[1]=1;MaxDest[1]=48;
	SetDProc (LoadDlg[1], SRC_USR, DrawSrc);
	SetDProc (LoadDlg[1], DEST_USR, DrawDest);
	(void) SkelDialog (LoadDlg[1], nil, nil, Clobber);
	GetDItem(LoadDlg[1], LB1, &itemType,&radHand1,&itemRect);
	GetDItem(LoadDlg[1], LB2, &itemType,&radHand2,&itemRect);
	GetDItem(LoadDlg[1], LB3, &itemType,&radHand3,&itemRect);
	GetDItem(LoadDlg[1], UB1, &itemType,&radHand4,&itemRect);
	GetDItem(LoadDlg[1], UB2, &itemType,&radHand5,&itemRect);
	GetDItem(LoadDlg[1], UB3, &itemType,&radHand6,&itemRect);
	GetDItem(LoadDlg[1], SRC_USR, &itemType,&SrcHandle,&SrcRect);
	GetDItem(LoadDlg[1], DEST_USR, &itemType,&DestHandle,&DestRect);
		
	SetDText (LoadDlg[1], LOAD_TXT, "\pLoad Patch from Soundprocess:");
	SetDText (LoadDlg[1], SRC_TXT, "\pSource:  Enter Soundprocess patch number, 1 to 48.");
	SetDText (LoadDlg[1], DEST_TXT, "\pDestination:  Enter Soundprocess patch number, 1 to 48.");
	sprintf(theStr,"%d",SourceNum[1]);CtoPstr(theStr);
	SetDText (LoadDlg[1], SRC_NUM_TXT, theStr);PtoCstr(theStr);
	sprintf(theStr,"%d",DestinationNum[1]);CtoPstr(theStr);
	SetDText (LoadDlg[1], DEST_NUM_TXT, theStr);PtoCstr(theStr);

	SetCTitle(radHand1,"\pBank #1");
	SetCTitle(radHand2,"\pBank #2");
	SetCTitle(radHand3,"\pBank #3");
	HideControl(radHand4);
	HideControl(radHand5);
	HideControl(radHand6);
	SetCtlValue(radHand1,1);
	ShowWindow(LoadDlg[1]);
	FrameRect(&SrcRect);
	FrameRect(&DestRect);
	itemHit=0;
	while((itemHit !=1)&&(itemHit !=2)) {
		ModalDialog(0, &itemHit);	
		switch (itemHit)
		{		
			case LB1:
				SetCtlValue(radHand1,1);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,0);
				WriteParameter(14,1);
			break;
			case LB2:
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,1);
				SetCtlValue(radHand3,0);
				WriteParameter(14,2);
			break;
			case LB3:
				SetCtlValue(radHand1,0);
				SetCtlValue(radHand2,0);
				SetCtlValue(radHand3,1);
				WriteParameter(14,3);
			break;
			case SRC_USR:
				FollowSrc();
			break;
			case DEST_USR:
				FollowDest();
			break;
			default:
			break;
		}/*end sw item hit*/
	}/*end while not OK button*/
	if(itemHit==1){
		WriteParameter(15,SourceNum[1]);
		WriteParameter(16,DestinationNum[1]);
		ExecuteDiskFunction();
	}
	SkelRmveDlog(LoadDlg[1]);
}/*end doloadPatch*/

DoLoadMASOS()
{
	unsigned short itemHit;
	Handle		SrcHandle,DestHandle;
	ControlHandle	radHand1,radHand2,radHand3,radHand4,radHand5,radHand6;
	int			itemType;
	Rect		box,itemRect,SrcRect,DestRect;
	char		theStr[255];

	WriteParameter(13,3);
	WriteParameter(14,1);
	WriteParameter(15,SourceNum[2]);
	WriteParameter(16,DestinationNum[2]);
	LoadDlg[2]=GetNewDialog(LOAD_ID, 0, (WindowPtr)-1); 
	MinSrc[2]=0;MaxSrc[2]=0xFF;
	MinDest[2]=1;MaxDest[2]=72;
	SetDProc (LoadDlg[2], SRC_USR, DrawSrc);
	SetDProc (LoadDlg[2], DEST_USR, DrawDest);
	(void) SkelDialog (LoadDlg[2], nil, nil, Clobber);
	GetDItem(LoadDlg[2], LB1, &itemType,&radHand1,&itemRect);
	GetDItem(LoadDlg[2], LB2, &itemType,&radHand2,&itemRect);
	GetDItem(LoadDlg[2], LB3, &itemType,&radHand3,&itemRect);
	GetDItem(LoadDlg[2], UB1, &itemType,&radHand4,&itemRect);
	GetDItem(LoadDlg[2], UB2, &itemType,&radHand5,&itemRect);
	GetDItem(LoadDlg[2], UB3, &itemType,&radHand6,&itemRect);
	GetDItem(LoadDlg[2], SRC_USR, &itemType,&SrcHandle,&SrcRect);
	GetDItem(LoadDlg[2], DEST_USR, &itemType,&DestHandle,&DestRect);
	sprintf(theStr,"%d",SourceNum[2]);CtoPstr(theStr);
	SetDText (LoadDlg[2], SRC_NUM_TXT, theStr);PtoCstr(theStr);
	sprintf(theStr,"%d",DestinationNum[2]);CtoPstr(theStr);
	SetDText (LoadDlg[2], DEST_NUM_TXT, theStr);PtoCstr(theStr);

	SetCtlValue(radHand1,1);
	ShowWindow(LoadDlg[2]);
	FrameRect(&SrcRect);
	FrameRect(&DestRect);
	itemHit=0;
	while((itemHit !=1)&&(itemHit !=2)) {
		ModalDialog(0, &itemHit);	
		switch (itemHit)
		{		
			case LB1:
				SetCtlValue(radHand1,1);SetCtlValue(radHand4,0);
				SetCtlValue(radHand2,0);SetCtlValue(radHand5,0);
				SetCtlValue(radHand3,0);SetCtlValue(radHand6,0);
				WriteParameter(14,1);
			break;
			case LB2:
				SetCtlValue(radHand1,0);SetCtlValue(radHand4,0);
				SetCtlValue(radHand2,1);SetCtlValue(radHand5,0);
				SetCtlValue(radHand3,0);SetCtlValue(radHand6,0);
				WriteParameter(14,2);
			break;
			case LB3:
				SetCtlValue(radHand1,0);SetCtlValue(radHand4,0);
				SetCtlValue(radHand2,0);SetCtlValue(radHand5,0);
				SetCtlValue(radHand3,1);SetCtlValue(radHand6,0);
				WriteParameter(14,3);
			break;
			case UB1:
				SetCtlValue(radHand1,0);SetCtlValue(radHand4,1);
				SetCtlValue(radHand2,0);SetCtlValue(radHand5,0);
				SetCtlValue(radHand3,0);SetCtlValue(radHand6,0);
				WriteParameter(14,4);
			break;
			case UB2:
				SetCtlValue(radHand1,0);SetCtlValue(radHand4,0);
				SetCtlValue(radHand2,0);SetCtlValue(radHand5,1);
				SetCtlValue(radHand3,0);SetCtlValue(radHand6,0);
				WriteParameter(14,5);
			break;
			case UB3:
				SetCtlValue(radHand1,0);SetCtlValue(radHand4,0);
				SetCtlValue(radHand2,0);SetCtlValue(radHand5,0);
				SetCtlValue(radHand3,0);SetCtlValue(radHand6,1);
				WriteParameter(14,6);
			break;
			case SRC_USR:
				FollowSrc();
			break;
			case DEST_USR:
				FollowDest();
			break;
			default:
			break;
		}/*end sw item hit*/
	}/*end while not OK button*/
	if(itemHit==1){
		WriteParameter(15,SourceNum[2]);
		WriteParameter(16,DestinationNum[2]);
		ExecuteDiskFunction();
	}
	SkelRmveDlog(LoadDlg[2]);
}

FollowSrc()
{
	Point	pt,oldPt;
	int			itemType,WhichLoadDlg;
	Handle		SrcHandle;
	Rect		SrcRect;

	WhichLoadDlg=WhichLoadDlgIsThis();
	GetDItem(LoadDlg[WhichLoadDlg], SRC_USR, &itemType,&SrcHandle,&SrcRect);
	while(StillDown()){
		GetMouse(&pt);
		if(pt.h<SrcRect.left)	SourceNum[WhichLoadDlg]=MinSrc[WhichLoadDlg];
		else if(pt.h>SrcRect.right)	SourceNum[WhichLoadDlg]=MaxSrc[WhichLoadDlg];
		else SourceNum[WhichLoadDlg]=MaxSrc[WhichLoadDlg]*(float)(pt.h-SrcRect.left)/
									(float)(SrcRect.right-SrcRect.left);
		if(oldPt.h!=pt.h){
			UpdateSourceRect();
			oldPt=pt;
		}
	}
}

pascal void DrawSrc (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateSourceRect();/*these parms have to be specific to dlg*/
}

UpdateSourceRect()
{
	int	l,t,r,b,WhichLoadDlg;
	double	x;
	char	theStr[255];

	int			itemType;
	Handle		SrcHandle;
	Rect		SrcRect;
	
	WhichLoadDlg=WhichLoadDlgIsThis();
	GetDItem(LoadDlg[WhichLoadDlg], SRC_USR, &itemType,&SrcHandle,&SrcRect);
	l=SrcRect.left;t=SrcRect.top;r=SrcRect.right;b=SrcRect.bottom;
	EraseRect(&SrcRect);
	FrameRect(&SrcRect);
	MoveTo(l,t+(b-t)/2);
	LineTo(r,t+(b-t)/2);
	
	x=SourceNum[WhichLoadDlg]*((float)(r-l)/(float)(MaxSrc[WhichLoadDlg]-
								MinSrc[WhichLoadDlg]))-MinSrc[WhichLoadDlg];
	MoveTo(l+(int)x,t+1);
	LineTo(l+(int)x,b-1);
	
	if(WhichLoadDlg==2)	sprintf(theStr,"%x",SourceNum[WhichLoadDlg]);
	else 	sprintf(theStr,"%d",SourceNum[WhichLoadDlg]);
	CtoPstr(theStr);
	SetDText (LoadDlg[WhichLoadDlg], SRC_NUM_TXT, theStr);
}

FollowDest()
{
	Point		pt,oldPt;
	int			itemType,WhichLoadDlg;
	Handle		DestHandle;
	Rect		DestRect;
	
	WhichLoadDlg=WhichLoadDlgIsThis();
	GetDItem(LoadDlg[WhichLoadDlg], DEST_USR, &itemType,&DestHandle,&DestRect);
	
	while(StillDown()){
		GetMouse(&pt);
		if(pt.h<DestRect.left)	DestinationNum[WhichLoadDlg]=MinDest[WhichLoadDlg];
		else if(pt.h>DestRect.right)	DestinationNum[WhichLoadDlg]=MaxDest[WhichLoadDlg];
		else DestinationNum[WhichLoadDlg]=MaxDest[WhichLoadDlg]*(float)(pt.h-DestRect.left)/
									(float)(DestRect.right-DestRect.left);
		if(oldPt.h!=pt.h){
			UpdateDestinationRect();
			oldPt=pt;
		}
	}
}

pascal void DrawDest (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateDestinationRect();/*these parms have to be specific to dlg*/
}

UpdateDestinationRect()
{
	int			l,t,r,b,WhichLoadDlg;
	double		x;
	char		theStr[255];
	int			itemType;
	Handle		DestHandle;
	Rect		DestRect;

	WhichLoadDlg=WhichLoadDlgIsThis();
	GetDItem(LoadDlg[WhichLoadDlg], DEST_USR, &itemType,&DestHandle,&DestRect);

	l=DestRect.left;t=DestRect.top;r=DestRect.right;b=DestRect.bottom;
	EraseRect(&DestRect);
	FrameRect(&DestRect);
	MoveTo(l,t+(b-t)/2);
	LineTo(r,t+(b-t)/2);
	
	x=DestinationNum[WhichLoadDlg]*((float)(r-l)/(float)(MaxDest[WhichLoadDlg]-
								MinDest[WhichLoadDlg]))-MinDest[WhichLoadDlg];
	MoveTo(l+(int)x,t+1);
	LineTo(l+(int)x,b-1);
	
	sprintf(theStr,"%d",DestinationNum[WhichLoadDlg]);
	CtoPstr(theStr);
	SetDText (LoadDlg[WhichLoadDlg], DEST_NUM_TXT, theStr);
}

WhichLoadDlgIsThis()
{
	int	WhichLoadDlg=0;
	GrafPtr	thePort;
	
	GetPort(&thePort);
	if(LoadDlg[0]!=nil) if(thePort == LoadDlg[0]) WhichLoadDlg=0;
	if(LoadDlg[1]!=nil) if(thePort == LoadDlg[1]) WhichLoadDlg=1;
	if(LoadDlg[2]!=nil) if(thePort == LoadDlg[2]) WhichLoadDlg=2;
	return	WhichLoadDlg;
}
