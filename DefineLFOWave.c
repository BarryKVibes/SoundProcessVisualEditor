/*DefineLFOWave.c by Barry Kirsch 4/17/90*/
#include	"SP.h"
#include 	<stdlib.h>/*needed for malloc*/
#include	<math.h>
#define	LOC					1006
#define	LFO_WAVE_DIALOG		156
#define	OK_ITEM				1
#define	CANCEL_ITEM			2
#define	REVERT_ITEM			3
#define	USR_ITEM			4

extern	FILE		*fp,*fopen();
extern	int				DebugOn;
/*----Prototypes------*/
		DialogPtr 	DefineLFOWaveForm();
extern	int	*ReadLFOTable();
		int			*LFOWave,*OrigLFOWave;/*need to dynamically allocate 256 bytes*/
extern	Boolean		IsDefiningRgn,IsFirstPoint;
		DialogPtr	LFOWaveDlg;

static	Event (item, event)
Integer		item;
EventRecord	*event;
{
DialogPtr	theDialog;
Boolean		value;
Point		pt;
extern		int			PaletteWindIsVisible,left;
			int			x,y,n,temp;
extern		GrafPtr		PaletteWind;

	GetPort (&theDialog);
			switch (item)
			{
				case OK_ITEM:
					WriteLFOTable(LFOWave);
					SkelRmveDlog(theDialog);
				break;
				case CANCEL_ITEM:
					SkelRmveDlog(theDialog);
					for(n=0;n<256;++n){
						LFOWave[n]=OrigLFOWave[n];
					}
				break;
				case REVERT_ITEM:
					for(n=0;n<256;++n){
						temp=LFOWave[n];
						LFOWave[n]=OrigLFOWave[n];
						OrigLFOWave[n]=temp;
					}
					UpdateLFO();
				break;
				case	USR_ITEM:
					GetMouse(&pt);
					if(IsDefiningRgn){
						MakeRgn(pt,0,0);
					}	
					else{
						FollowLFODrawing(pt);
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
	extern	MenuHandle	LFOQuickiesMenu;

	GetPort (&theDialog);
	SkelRmveMenu(LFOQuickiesMenu);
	LFOWaveDlg=nil;
	DisposDialog (theDialog);
	free(LFOWave);
	free(OrigLFOWave);
}

pascal void RedrawLFO (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateLFO();
}

UpdateLFO()
{
	short	itemType;
	Rect	itemRect;
	Handle	theHandle;
	int		l,t,r,b,n,y;
	
	GetDItem(LFOWaveDlg, USR_ITEM, &itemType,&theHandle,&itemRect);
	l=itemRect.left;t=itemRect.top;r=itemRect.right;b=itemRect.bottom;
	EraseRect(&itemRect);
	FrameRect(&itemRect);
	MoveTo(l,(b-t)/2);
	LineTo(r,(b-t)/2);
	for(n=0;n<256;++n){
		if(LFOWave[n]<=128)	y=128-LFOWave[n];
		if(LFOWave[n]>128)	y=384-LFOWave[n];
		MoveTo(l+n,y);
		LineTo(l+n,y);
	}
}
DialogPtr DefineLFOWaveForm(x,y)
int	x,y;
{
	int		l,t,r,b,n,v;
	int		*thePtr;
	short	itemType;
	Rect	itemRect;
	Handle	theHandle;
	
	if(LFOWaveDlg==nil){/* if it doesn't exist*/
		if (!(LFOWave = (int *)malloc(256*sizeof(int)))){
			DoError("The LFOWave can't be allocated.");
		}
		if (!(OrigLFOWave = (int *)malloc(256*sizeof(int)))){
			DoError("The OrigLFOWave can't be allocated.");
		}
		LFOWaveDlg = GetNewDialog (LFO_WAVE_DIALOG, nil, -1L);
		GetDItem(LFOWaveDlg, USR_ITEM, &itemType,&theHandle,&itemRect);
		l=itemRect.left;t=itemRect.top;r=itemRect.right;b=itemRect.bottom;
		if((thePtr=ReadLFOTable())==NULL){
			/*Stuff with dummy LFO Data*/
			for(n=0;n<256;++n){
				if((n%10)==0)	AnimateCursor(200,205);
				v=(int)(128-128*sin(n*2.0*PI/256.0));
				if(v<=128)	LFOWave[n]=128-v;
				if(v>128)	LFOWave[n]=384-v;
				OrigLFOWave[n]=LFOWave[n];
			}
			InitCursor();
		}
		else{
			LFOWave=thePtr;
			/*copy it*/
			for(n=0;n<256;++n){
				OrigLFOWave[n]=LFOWave[n];
			}
		}
		(void) SkelDialog (LFOWaveDlg, Event, Close, Clobber);
		SetDProc (LFOWaveDlg, 4, RedrawLFO);
		MoveWindowToLOC (LFOWaveDlg, x, y, false,LOC);
		ShowWindow(LFOWaveDlg);/*make it visible*/
		return (LFOWaveDlg);
	}
	else{
		SelectWindow(LFOWaveDlg);/*Bring to front*/	
	}
}


/*--------------FollowLFODrawing is called after a mousedown--------*/
FollowLFODrawing(pt)
Point	pt;
{
	int		n;
	Point	thePoint,oldPt;
	short	itemType;
	Rect	itemRect;
	Handle	theHandle;
	int		l,t,r,b,x,y;
	
	GetDItem(LFOWaveDlg, USR_ITEM, &itemType,&theHandle,&itemRect);
	l=itemRect.left;t=itemRect.top;r=itemRect.right;b=itemRect.bottom;

	MoveTo(0,0);
	while(StillDown()){
		GetMouse(&thePoint);
		KeepInRect(itemRect,&thePoint);
		if((thePoint.h!=oldPt.h)||(thePoint.v!=oldPt.v)){
			PenMode(patXor);/*erase old point*/
			if(LFOWave[thePoint.h-l]<=128)	y=128-LFOWave[thePoint.h-l];
			if(LFOWave[thePoint.h-l]>128)	y=384-LFOWave[thePoint.h-l];
			MoveTo(thePoint.h,y);
			LineTo(thePoint.h,y);
			
			PenNormal();
			MoveTo(thePoint.h,thePoint.v);
			LineTo(thePoint.h,thePoint.v);
			oldPt=thePoint;
			if(thePoint.v<=128)	LFOWave[thePoint.h-l]=128-thePoint.v;
			if(thePoint.v>128)	LFOWave[thePoint.h-l]=384-thePoint.v;
			/*LFOWave[thePoint.h-l]=thePoint.v;*/
		}
	}/*end while down*/
}
KeepInRect(theRect,thePoint)
Rect	theRect;
Point	*thePoint;
{
	if((thePoint->h)<theRect.left)	(thePoint->h)=theRect.left;
	if((thePoint->h)>theRect.right)	(thePoint->h)=theRect.right;
	if((thePoint->v)<theRect.top)		(thePoint->v)=theRect.top;
	if((thePoint->v)>theRect.bottom)	(thePoint->v)=theRect.bottom;
}

DoLFOQuickies(item)
{
	int	n,y;
	
	switch (item) {			
		case 1:/*Ramp Up Wave*/
			for(n=0;n<256;++n){
				y=255-n;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			UpdateLFO();
		break;
		case 2:/*Triangle Wave*/
			for(n=0;n<128;++n){
				y=255-2*n;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			for(n=128;n<256;++n){
				y=2*(n-128);
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			UpdateLFO();
		break;
		case 3:/*Square Wave*/
			for(n=0;n<128;++n){
				y=2;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			for(n=128;n<256;++n){
				y=252;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			UpdateLFO();
		break;
		case 4:/*10% Pulse Wave*/
			for(n=0;n<25;++n){
				y=2;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			for(n=25;n<256;++n){
				y=252;
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			UpdateLFO();
		break;
		case 5:/*Sine Wave*/
			for(n=0;n<256;++n){
				if((n%10)==0)	AnimateCursor(200,205);
				y=(int)(128-128*sin(n*2.0*PI/256.0));
				if(y<=128)	LFOWave[n]=128-y;
				if(y>128)	LFOWave[n]=384-y;
			}
			UpdateLFO();
			InitCursor();
		break;
		default:
		break;
	}/*end sw*/	
}/*DoLFOQuickies*/
