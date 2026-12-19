/*Wave Edit.c by Barry Kirsch 3/4/90*/
#include "SP.h"
#include <math.h>
#include <stdlib.h>/*needed for m alloc*/

#define	WLOC				1021
#define	PALETTE_PICT		149
#define	HORIZ				1
#define	AREA_R				16
#define	AREA_B				16
#define	STEP_H				40.0
#define	SMLSTEP_H			10.0
#define	MAXPOINTS			1000
#define	MAXPALITEMS			5
/*wave window types*/
#define	UNKNOWN				0
#define	HARMONICWAVE		1
#define	MASOSONEPAGE		2
#define	MASOSTWOPAGE		3
#define	MASOSFOURPAGE		4
#define	WAVESAMPLEWINDOW	5
/*Cursor types*/
#define	ARROW				1
#define	IBEAM				2

typedef struct Wave	Wave;

struct Wave
{
	int			*Wave;			/* the wave sample data array*/
	int			pages;		/* how many pages mke up this wave */
	int			ZoomLevel;	
};

Wave	GetWave(),GetWaveSamp();/*function returning value of type Wave*/

extern	FILE			*fp,*fopen();
extern	int				DebugOn;
extern	int 			left,right,top,bottom;
extern	Point			mouseLoc;
extern	WindowPtr		KeysWind;
		WindowPtr		WaveEdWind[4];
extern	Boolean			IsDefiningRgn,IsFirstPoint;
		ControlHandle	WaveEdScrollH[4];
		short			WaveEdStart,WaveEdEnd;
		int				WaveEddhGraf[4];
		int				WaveEdoffseth[4];
static	int				isize;
static	int				smallsteph;

extern					Rect	aBigRect;
static	Rect			UpdateRect;
extern	PicHandle		thePicture;
		double			x[100];
		int				numpts;
static	long			direction;
		Rect			WavePalRect,WaveContentRect;
		Rect			WavePalItemRect[MAXPALITEMS];
		int				*Data;
		Wave			myWave[4];
extern	int				OscWave[4];
static	int				*theWave[4];/* will be dynamically allocated*/
static	int				CurType=ARROW;

static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	int		WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	if(IsDefiningRgn){
		pt.h+=WaveEdoffseth[WhichWaveEd];
		MakeRgn(pt,WaveEdoffseth[WhichWaveEd],0);
	}
	else if(PtInRect(pt,&WavePalRect)){
		CheckWavePalette(pt);
	}
	else if(PtInRect(pt,&WaveContentRect)){
		if(WaveWindType(OscWave[WhichWaveEd])!=HARMONICWAVE){
			ZoomWave(TRUE);
		}
		else{/*a harmonically defined wave*/
			SysBeep(1);
		}
	}
	else{/*in a scroll bar*/
		FollowMASOSScroll(pt);
		/*
		if(WaveWindType(OscWave[WhichWaveEd])!=HARMONICWAVE){
			FollowMASOSScroll(pt);
		}
		*/
	}
}

static Idle()
{
	GrafPtr	TempPort;
	Point	pt;
	GetPort(&TempPort);
	Display_Mouse();
	if(PtInRect(mouseLoc,&WaveContentRect)){
		if(CurType!=IBEAM){/*first time in*/
			ICursor();
			CurType=IBEAM;
		}
	}
	else if(PtInRect(mouseLoc,&WavePalRect)){
		if(CurType!=ARROW){/*first time in*/
			InitCursor();
			CurType=ARROW;
		}
	}
	else{/*default*/
		InitCursor();
		CurType=ARROW;
	}
/*	SetPort(TempPort);*/
/*	FlushMIDI(SerialPort);*/
	SetPort(KeysWind);
	KeysIdle();
	SetPort(TempPort);
}


static Update (resized)
Boolean	resized;
{
GrafPtr	thePort;
Rect	tempRect;
int		i,k,l,t,r,b,step,maxindex;
int		WhichWaveEd;

	GetPort(&thePort);
	WhichWaveEd=WhichWaveEdIsThis();
	if(TRUE){
	/*if(WaveWindType(OscWave[WhichWaveEd])!=HARMONICWAVE){*/
		l=WaveContentRect.left;
		t=WaveContentRect.top;
		r=WaveContentRect.right;
		b=WaveContentRect.bottom;
		EraseRect (&thePort->portRect);
		ReDrawWavePalette();
		MoveScrollBars(thePort);/*moves defn but does not draw cntls*/
		SetOrigin(WavePalRect.left+WaveEddhGraf[WhichWaveEd], 0);
		ClipRect(&UpdateRect);
		MoveTo(l,(b-t)/2);
/*DBG"In Update (myWave[%d].pages)=%d\n",WhichWaveEd,
	(myWave[WhichWaveEd].pages));*/
		k=0;
		step=pow(2,myWave[WhichWaveEd].ZoomLevel-1);
		maxindex=min(256*myWave[WhichWaveEd].pages,r*step);
		for(i=0;i<maxindex;i=i+step){
			LineTo(k,b-myWave[WhichWaveEd].Wave[i]);	
			++k;
			/*DBG"myWave[WhichWaveEd].Wave[%d]=%d\n",i,myWave[WhichWaveEd].Wave[i]);*/
		}
		SetOrigin(WavePalRect.left, 0);
		ClipRect(&aBigRect);
		DrawControls((WindowPtr)thePort);
	}
	else{/*Harmonically defined wave*/
		EraseRect (&thePort->portRect);
		ReDrawHarmonics();	
	}
}	

ReDrawHarmonics()
{
GrafPtr	thePort;
Rect	tempRect;
int		i,l,t,r,b;

	GetPort(&thePort);
	l=thePort->portRect.left;
	t=thePort->portRect.top;
	r=thePort->portRect.right;
	b=thePort->portRect.bottom;
	EraseRect (&thePort->portRect);
	MoveTo(l,(b-t)/2);
	LineTo(r,(b-t)/2);
	MoveToDrawCstr(((r-l)/2)-StringWidth("\pHarmonics Go Here")/2,
				(b-t)/2,"Harmonics Go Here");
}
static	Activate(active)
Boolean	active;
{
	extern	MenuHandle	DSPMenu;
	Integer	DoDSP ();
	if(active){
		PrintWindow();
		(void) SkelMenu (DSPMenu, &DoDSP, nil,false, true);
	}
	else{
		SkelRmveMenu (DSPMenu);
	}

}
static Close ()
{
	GrafPtr		thePort;

	GetPort (&thePort);				/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}

static Clobber ()
{
	GrafPtr	thePort;

	extern	MenuHandle	DSPMenu;

	GetPort (&thePort);
	SkelRmveMenu (DSPMenu);
	WaveEdWind[WhichWaveEdIsThis()]=nil;
	DisposeWindow ((WindowPtr) thePort);
}

WaveEdWindInit (WhichWaveEd)
int	WhichWaveEd;
{	
	extern		int			PaletteWindIsVisible,left;
	extern		GrafPtr		PaletteWind;
	int			x,y;

	if(WaveEdWind[WhichWaveEd]==nil){/*Pass WhichWaveEd into WaveEd()*/
		if(WaveWindType(OscWave[WhichWaveEd])!=HARMONICWAVE){
			MakeMASOSWindow(WhichWaveEd);		
		}
		else{/*Harmonically defined wave*/
			if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
			else	x=left;
			y=40;
			EditHarmonics(x,y);
			/*MakeHarmonicWindow(WhichWaveEd);*/
			/*SysBeep(1);*/
		}
		InitCursor();
	}/*end if window doesn't exist*/
	else{/*bring it up front*/
		SelectWindow(WaveEdWind[WhichWaveEd]);
	}
}	


/*Moves values of the scroll bars but does not redraws them*/
static	MoveScrollBars(whichWindow)
WindowPtr	whichWindow;
{
	Rect	hScrollRect;
	int		WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	SetRect(&hScrollRect,WaveContentRect.left,WaveContentRect.bottom,
				WaveContentRect.right,WaveContentRect.bottom+AREA_B);
	HLock(WaveEdScrollH[WhichWaveEd]);
	(**WaveEdScrollH[WhichWaveEd]).contrlRect=hScrollRect;
	HUnlock(WaveEdScrollH[WhichWaveEd]);
}
static	pascal void DoScroll(theControl,partcode)
	ControlHandle		theControl;
	short				partcode;
{	
	GrafPtr		thePort;
	int			delta,pagesize;
	Point		S,dS;
	Rect		viewBnds;
   	RgnHandle   updateRgn;
	int			i,l,t,b,r;
	int			WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	l=WaveContentRect.left;
	t=WaveContentRect.top;
	r=WaveContentRect.right;
	b=WaveContentRect.bottom;

	WaveEdStart = GetCtlValue(theControl);
	direction = GetCRefCon(theControl);
	/*DBG"WaveEdStart=%d,",WaveEdStart);*/
	
	GetPort(&thePort);
	pagesize=r-l;
	delta=0;
	if(theControl==WaveEdScrollH[WhichWaveEd]){
		switch(partcode) {
			case	inUpButton:
				if(WaveEdStart-isize>=GetCtlMin(WaveEdScrollH[WhichWaveEd])){
					delta=-isize; 
				}
				else{
					delta=GetCtlMin(WaveEdScrollH[WhichWaveEd])-WaveEdStart; 					
				}
			break;
			case	inDownButton:
				if(WaveEdStart+isize<=GetCtlMax(WaveEdScrollH[WhichWaveEd])){
					delta=isize;
				}
				else{
					delta=GetCtlMax(WaveEdScrollH[WhichWaveEd])-WaveEdStart; 					
				}
			break;
			case	inPageUp:		
				if(WaveEdStart-pagesize>=GetCtlMin(WaveEdScrollH[WhichWaveEd])){
					delta=-pagesize;
				} 
				else{
					delta=GetCtlMin(WaveEdScrollH[WhichWaveEd])-WaveEdStart; 					
				}
			break;
			case	inPageDown:
				if(WaveEdStart+pagesize<=GetCtlMax(WaveEdScrollH[WhichWaveEd])){
					delta=pagesize;
				}
				else{
					delta=GetCtlMax(WaveEdScrollH[WhichWaveEd])-WaveEdStart;
				}				
			break;
			default:	break;
		}/*end sw*/
	}/*end if*/
	SetPt(&S,GetCtlValue(theControl),0);
	SetCtlValue(theControl, GetCtlValue(theControl)+delta);
	SetPt(&dS,S.h-GetCtlValue(theControl),0);
	updateRgn = NewRgn();/*the region that the UpdateRect is scrolled out of*/
	ScrollRect(&UpdateRect,dS.h,dS.v,updateRgn);
	UpdateWaveEd(dS.h, dS.v,updateRgn);
	WaveEdEnd = GetCtlValue(theControl);
}	
/* ScrollContents scrolls the text and graphics that
   are in the content region of the window */
static	ScrollContents(dh, dv)
	short   dh,dv;
{
   RgnHandle   updateRgn;
	
	updateRgn = NewRgn();/*the region that the UpdateRect is scrolled out of*/
	ScrollRect(&UpdateRect, dh, dv, updateRgn);
	UpdateWaveEd(dh, dv,updateRgn);
	DisposeRgn(updateRgn);
}
static	UpdateWaveEd(dh, dv,updateRgn)
short   dh, dv;
RgnHandle   updateRgn;
{
	Point	S;
	Rect	tempRect;
	int		i,k,l,t,b,r;
	int		startx,step;
	int		WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	SetPt(&S,GetCtlValue(WaveEdScrollH[WhichWaveEd]),0);
	/*DBG"S=(%d,%d)\n",S.h,S.v);*/
	l=WaveContentRect.left;
	t=WaveContentRect.top;
	r=WaveContentRect.right;
	b=WaveContentRect.bottom;
	
	WaveEddhGraf[WhichWaveEd] -= dh;
	WaveEdoffseth[WhichWaveEd] -= dh;
	SetOrigin(WavePalRect.left+S.h,S.v);
	OffsetRgn(updateRgn, S.h, S.v);
	SetClip(updateRgn);/*allows drawing only in shifted area*/
	EraseRgn(updateRgn);
	
	if(dh<0){/*image moves left fix right side*/
		startx=S.h+(r-l)+dh;
	}
	else{/*scroll up arrow (left) moves image right Fix left side*/
		startx=S.h;
	}
	MoveTo(l,(b-t)/2);
/*	DBG"In UpdateWaveEd (myWave[WhichWaveEd].pages)=%d\n",(myWave[WhichWaveEd].pages));
	DBG"WaveEdoffseth[WhichWaveEd]=%d startx=%d\n",WaveEdoffseth[WhichWaveEd],startx);*/
	k=startx;
	step=pow(2,myWave[WhichWaveEd].ZoomLevel-1);
	for(i=startx;i<startx+abs(dh);i=i+step){
		LineTo(k,b-myWave[WhichWaveEd].Wave[i]);	
		++k;
	}
	SetOrigin(WavePalRect.left, 0);
	ClipRect(&aBigRect); 
}

BuildArray(npts)
int	npts;
{
int		i;
int		WhichWaveEd;
	WhichWaveEd=WhichWaveEdIsThis();
	numpts=npts;/*update global variable*/
	for(i=0;i<numpts;++i){
		/*DBG"i=%d\t",i);*/
		/*x[i]=(double)sin((((double)i)/numpts)*2*PI);*/
		x[i]=(double)(WaveContentRect.bottom-WaveContentRect.top-16-
					i%(WaveContentRect.bottom-WaveContentRect.top-16));
		
		/*DBG"Sin[%lf]=%lf\n",(((double)i)/numpts)*2*PI,x[i]);*/
	}
	WaveEdoffseth[WhichWaveEd]=0;
	WaveEddhGraf[WhichWaveEd]=0;
	SetCtlMax(WaveEdScrollH[WhichWaveEd],numpts-(WaveContentRect.right-
									WaveContentRect.left));
	SetCtlValue(WaveEdScrollH[WhichWaveEd], 0);
	isize=(int)((float)(numpts-
				(WaveContentRect.right-WaveContentRect.left))/5);
	/*DBG"in BuildArray isize=%d\n",isize);*/
}

MakeWavePalette()
{
	GrafPtr	thePort;
	int		i,l,t,r,b;
	int		WhichWaveEd;

	GetPort(&thePort);
	WhichWaveEd=WhichWaveEdIsThis();
	l=WaveEdWind[WhichWaveEd]->portRect.left-32;
	t=WaveEdWind[WhichWaveEd]->portRect.top;
	r=WaveEdWind[WhichWaveEd]->portRect.left;
	b=WaveEdWind[WhichWaveEd]->portRect.top+5*32;
	/*DBG"In make Pal l,t,r,b=(%d,%d,%d,%d)\n",l,t,r,b);*/
	SetRect(&WavePalRect,l,t,r,b);
	/*define wavePalItems*/
	for(i=0;i<MAXPALITEMS;++i){
		SetRect(&WavePalItemRect[i],l,t+i*32,r,t+i*32+32);
	}
}
CheckWavePalette(pt)
Point	pt;
{
	int	i;
	for(i=0;i<MAXPALITEMS;++i){
		if(PtInRect(pt,&WavePalItemRect[i])){
			switch(i){
				case	0:/*zoom in*/
					ZoomWave(TRUE);
				break;
				case	1:/*zoom out*/
					ZoomWave(FALSE);
				break;
				case	2:/*draw wave*/
					InvertRect(&WavePalItemRect[i]);
				break;
				case	3:/**/
					InvertRect(&WavePalItemRect[i]);
				break;
				case	4:/**/
					InvertRect(&WavePalItemRect[i]);
				break;
				default:break;
			}/*end sw*/
			break;
		}/*end if in which pal item*/
	}/*end for*/
}
ReDrawWavePalette()
{
	int	i;
	Handle	Icon;

	FrameRect(&WavePalRect);
	for(i=0;i<MAXPALITEMS;++i){
		FrameRect(&WavePalItemRect[i]);
		if((Icon=GetIcon(201+i))!=NULL){
			PlotIcon(&WavePalItemRect[i],Icon);
		}
		else{
			/*DBG"Icon %d Does not exist\n",201+i);*/
		}
	}

}

int	WhichWaveEdIsThis()
{
	GrafPtr	thePort;
	int	WhichWaveEd=0;
	
	GetPort(&thePort);
	if(WaveEdWind[0]!=nil) if(thePort == WaveEdWind[0]) WhichWaveEd=0;
	if(WaveEdWind[1]!=nil) if(thePort == WaveEdWind[1]) WhichWaveEd=1;
	if(WaveEdWind[2]!=nil) if(thePort == WaveEdWind[2]) WhichWaveEd=2;
	if(WaveEdWind[3]!=nil) if(thePort == WaveEdWind[3]) WhichWaveEd=3;
	return	WhichWaveEd;
}


MakeMASOSWindow(WhichWaveEd)
int	WhichWaveEd;
{
	Rect		windowRect,r2;
	int			PaletteLeft,PaletteRight;
	int			l,t,r,b,GetOK;
	int			x,y;
		
	thePicture = GetPicture(PALETTE_PICT);
	HLock(thePicture);
	PaletteLeft=(**thePicture).picFrame.left;
	PaletteRight=(**thePicture).picFrame.right-PaletteLeft;
	HUnlock(thePicture);
	
	GetOK=GetLOC(WLOC+WhichWaveEd,&x,&y);
	l=PaletteRight;
	t=top+40;
	r=l+256;
	b=top+40+256+16;
	if( (!GetOK || (x+r)>right)||((y+b)>bottom) ){/*out of window bounds*/
		SetRect (&windowRect,l, top+40, l+256,top+40+256+16);
	}
	else{
		SetRect (&windowRect,x, y, x+256,y+40+256+16);
	}
	WaveEdWind[WhichWaveEd] = NewWindow (nil, &windowRect, "\pMASOS Wave", true,
				 noGrowDocProc, -1L, true, nil);
	(void) SkelWindow (WaveEdWind[WhichWaveEd],
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				Update,		/* updates */
				Activate,	/* activate/deactivate events */
				Close,		/* close window, remove from menu */
				Clobber,	/* dispose of window */
				Idle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	MakeWavePalette();
	WaveContentRect=WaveEdWind[WhichWaveEd]->portRect;
	SetOrigin(WavePalRect.left, 0);
	WaveContentRect.left=WavePalRect.right,
	WaveContentRect.right-=abs(WavePalRect.right-WavePalRect.left);
	WaveContentRect.bottom-=AREA_B;
	/*DBG"In Waveinit WaveContentRect l,t,r,b=(%d,%d,%d,%d)\n",
			WaveContentRect.left,WaveContentRect.top,
			WaveContentRect.right,WaveContentRect.bottom);*/
	UpdateRect=WaveContentRect;
	WaveEdoffseth[WhichWaveEd]=0;
	WaveEddhGraf[WhichWaveEd]=0;
	SetRect(&r2,WaveContentRect.left,WaveContentRect.bottom,
				WaveContentRect.right,WaveContentRect.bottom+AREA_B);
	WaveEdScrollH[WhichWaveEd] =
			 NewControl (WaveEdWind[WhichWaveEd], &r2, "\p", true,
								0,/*minimum control value*/
								0,/*current srcoll bar value*/
								MAXPOINTS,/*maximum control value*/
								scrollBarProc, HORIZ);
	/*DBG"OscWave[%d]=%d\n",WhichWaveEd,OscWave[WhichWaveEd]);*/
	EditTheWave(OscWave[WhichWaveEd]);
}

MakeHarmonicWindow(WhichWaveEd)
int	WhichWaveEd;
{
	Rect		windowRect,r2;
	int			PaletteLeft,PaletteRight;
	
	/*TEMPORARY*/
	MakeMASOSWindow(WhichWaveEd);
	return;

	thePicture = GetPicture(PALETTE_PICT);
	HLock(thePicture);
	PaletteLeft=(**thePicture).picFrame.left;
	PaletteRight=(**thePicture).picFrame.right-PaletteLeft;
	HUnlock(thePicture);
	
	SetRect (&windowRect,PaletteRight, top+40, right,top+40+256+16);
	WaveEdWind[WhichWaveEd] = NewWindow (nil, &windowRect, "\pHarmonic Wave", true,
				 noGrowDocProc, -1L, true, nil);
	(void) SkelWindow (WaveEdWind[WhichWaveEd],
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				Update,		/* updates */
				Activate,	/* activate/deactivate events */
				Close,		/* close window, remove from menu */
				Clobber,	/* dispose of window */
				Idle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	GetHarmonics(OscWave[WhichWaveEd]);
}


EditTheWave(WaveNum)
int	WaveNum;
{
	int		WhichWaveEd;
	
	/*DBG"in EditTheWave, WaveNum=%d\n",WaveNum);*/
	WhichWaveEd=WhichWaveEdIsThis();
	if((WaveNum>=1)&&(WaveNum<=16)){
		myWave[WhichWaveEd]=GetWaveSamp(WaveNum);
	}
	else if((WaveNum>=17)&&(WaveNum<=72)){
		myWave[WhichWaveEd]=GetWave(WaveNum);
	}
	myWave[WhichWaveEd].ZoomLevel=1;
}/*end editthewave*/

Wave	GetWave(WaveSelect)
int	WaveSelect;/*WaveSelect 17-72*/
{
	int			i,j;
	int			*Data;/*pointers to array of data*/
	int			*ReadWave(),*ReadWaveParms();
	int			numpages;/*to be passed back to calling function in structure*/
	Wave		theWaveStruct;
	int			WhichWaveEd;
	char		theStr[255];
	/*DBG"in GetWave, WaveSelect=%d\n",WaveSelect);*/
	WhichWaveEd=WhichWaveEdIsThis();
	/*DBG"WhichWaveEd=%d\n",WhichWaveEd);*/
	switch(WaveType_Size(WaveSelect)){
		case	1:	numpages=1;break;
		case	2:	numpages=1;break;
		case	3:	numpages=2;break;
		case	4:	numpages=4;break;
		default:	numpages=0;break;
	}
	/*DBG"WaveType_Size=%d\n",WaveType_Size(WaveSelect));
	DBG"256*numpages=%ld WhichWaveEd=%d\n",(long)(256*numpages),WhichWaveEd);*/
/*	theWave[0] = (int *)malloc(256*numpages*sizeof(int));
	theWave[1] = (int *)malloc(256*numpages*sizeof(int));
	DBG"&theWave[0][0] = 0x%lx &theWave[1][0] = 0x%lx\n",
				&theWave[0][0],&theWave[1][0]);
	return;
*/	
	if (!(theWave[WhichWaveEd] = (int *)malloc(256*numpages*sizeof(int)))){
		DoError("The wave is too big to load.");
	}
	
	if((theWave[WhichWaveEd]=ReadWave(WaveSelect))==NULL){
		sprintf(theStr,"Couldn't read wave %d",WaveSelect);
		DoError(theStr);
	}
	WaveEdoffseth[WhichWaveEd]=0;
	WaveEddhGraf[WhichWaveEd]=0;
	/*DBG"Before SetCtlMax\n");*/
	SetCtlMax(WaveEdScrollH[WhichWaveEd],(256*numpages-
					(WaveContentRect.right-WaveContentRect.left)));
	/*DBG"SetCtlMax OK=%d\n",GetCtlMax(WaveEdScrollH[WhichWaveEd]));*/
	SetCtlValue(WaveEdScrollH[WhichWaveEd], 0);
	/*DBG"SetCtlValue OK\n");*/
	isize=(int)((float)(256*numpages-
				(WaveContentRect.right-WaveContentRect.left))/5);
	/*DBG"in GetWave isize=%d\n",isize);*/
	theWaveStruct.Wave=&theWave[WhichWaveEd][0];
	/*DBG"&theWave[%d][0]=0x%lx\n\n",WhichWaveEd,&theWave[WhichWaveEd][0]);*/
	theWaveStruct.pages=numpages;
	return(theWaveStruct);
}

Wave	GetWaveSamp(WaveSelect)
int	WaveSelect;/*WaveSelect 1-16*/
{
	int			i,j;
	int			*Data;/*pointers to array of data*/
	int			*ReadWavesamp(),*ReadWavesampParms();
	int			numpages;/*to be passed back to calling function in structure*/
	Wave		theWaveStruct;
	int			WhichWaveEd;
	char		theStr[255];
	
	WhichWaveEd=WhichWaveEdIsThis();
	if((WaveSelect>=1)&&(WaveSelect<=8)){
		numpages=16;
	}
	else if((WaveSelect>=9)&&(WaveSelect<=16)){
		numpages=32;
	}
	/*DBG"256*numpages=%ld WhichWaveEd=%d\n",(long)(256*numpages),WhichWaveEd);*/
/*	theWave[0] = (int *)malloc(256*numpages*sizeof(int));
	theWave[1] = (int *)malloc(256*numpages*sizeof(int));
	DBG"&theWave[0][0] = 0x%lx &theWave[1][0] = 0x%lx\n",
			&theWave[0][0],&theWave[1][0]);
	return;
*/
	if (!(theWave[WhichWaveEd] = (int *)malloc(256*numpages*sizeof(int)))){
		DoError("The wave is too big to load");
	}
	if((theWave[WhichWaveEd]=ReadWavesamp(WaveSelect))==NULL){
		sprintf(theStr,"Couldn't read wave sample %d",WaveSelect);
		DoError(theStr);
	}
	WaveEdoffseth[WhichWaveEd]=0;
	WaveEddhGraf[WhichWaveEd]=0;
	/*DBG"Before SetCtlMax\n");*/
	SetCtlMax(WaveEdScrollH[WhichWaveEd],(256*numpages-
					(WaveContentRect.right-WaveContentRect.left)));
	/*DBG"SetCtlMax OK=%d\n",GetCtlMax(WaveEdScrollH[WhichWaveEd]));*/
	SetCtlValue(WaveEdScrollH[WhichWaveEd], 0);
	/*DBG"SetCtlValue OK\n");*/
	isize=(int)((float)(256*numpages-
				(WaveContentRect.right-WaveContentRect.left))/5);
	/*DBG"in GetWaveSamp isize=%d\n",isize);*/
	theWaveStruct.Wave=&theWave[WhichWaveEd][0];
	/*DBG"&theWave[%d][0]=0x%lx\n\n",WhichWaveEd,&theWave[WhichWaveEd][0]);*/
	theWaveStruct.pages=numpages;
	return(theWaveStruct);
}

FollowMASOSScroll(pt)
Point	pt;
{
	ControlHandle	ctl;
	GrafPtr	thePort;
	pascal void	DoScroll();
	short	partcode,bogus;
	long	direction;
	int		NumPix;/*number of pixels to scroll*/
	int		WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	GetPort(&thePort);
	if (partcode=FindControl(pt, thePort, &ctl)){ /*if mousedown in the control*/
		if(ctl==WaveEdScrollH[WhichWaveEd]){
			direction=GetCRefCon(ctl);
			if	(partcode==inThumb){
				WaveEdStart = GetCtlValue(ctl);
				direction = GetCRefCon(ctl);
				bogus = TrackControl(ctl,pt,nil);
	            WaveEdEnd = GetCtlValue(ctl);
				NumPix=WaveEdStart-WaveEdEnd;
				ScrollContents(NumPix,0);
			}/*end if in thumb*/
			else if(partcode!=0){
				WaveEdStart = GetCtlValue(ctl);
				direction = GetCRefCon(ctl);
				/*DBG"WaveEdStart=%d\n",WaveEdStart);*/
				bogus = TrackControl (ctl, pt, DoScroll);
			}/*end else !0*/
		}/*end if in scroll*/
	}/*end if find*/
}

GetHarmonics(WaveNum)
int	WaveNum;
{
	SysBeep(1);
}

ZoomWave(In)
Boolean	In;/*In is TRUE, Out is FALSE*/
{
	int	numpages,ZoomOK=FALSE;
	int	WhichWaveEd;
	
	WhichWaveEd=WhichWaveEdIsThis();
	numpages=myWave[WhichWaveEd].pages;
	if(In){
		if(pow(2,myWave[WhichWaveEd].ZoomLevel-1)<numpages){
			++myWave[WhichWaveEd].ZoomLevel;
			ZoomOK=TRUE;
		}
		else{
			SysBeep(1);
		}
	}
	else{
		if(myWave[WhichWaveEd].ZoomLevel>1){
			--myWave[WhichWaveEd].ZoomLevel;
			ZoomOK=TRUE;
		}
		else{
			SysBeep(1);
		}
	}
	if(ZoomOK){
		WaveEdoffseth[WhichWaveEd]=0;
		WaveEddhGraf[WhichWaveEd]=0;
		SetCtlMax(WaveEdScrollH[WhichWaveEd],(256*numpages-
						(WaveContentRect.right-WaveContentRect.left)));
		SetCtlValue(WaveEdScrollH[WhichWaveEd], 0);
		isize=(int)((float)(256*numpages-
					(WaveContentRect.right-WaveContentRect.left))/5);
		/*DBG"in ZoomWave isize=%d\n",isize);*/
		InvalRect(&WaveContentRect);
	}
}

DoDSP (item)
Integer	item;
{
	int	i;
	int	WhichEnv;
	switch (item) {			
		case 1:/*Low Pass Filter*/
			SysBeep(1);
		break;
		case 2:/*FFT*/
			SysBeep(1);
		break;
		default:
		break;
	}/*end sw*/	
}/*end DoDSP*/

WaveWindType(WaveSelect)
int	WaveSelect;
{
	int	WindType,WaveType;
	
	if(WaveSelect>=17){/*only call WaveType_Size() if >16*/
		WaveType=WaveType_Size(WaveSelect);
		switch(WaveType){
			case	1:	WindType=HARMONICWAVE;break;
			case	2:	WindType=MASOSONEPAGE;break;
			case	3:	WindType=MASOSTWOPAGE;break;
			case	4:	WindType=MASOSFOURPAGE;break;
			default:	WindType=UNKNOWN;break;
		}
	}
	else{
		WindType=WAVESAMPLEWINDOW;
	}
	return	WindType;
}

WaveType_Size(WaveSelect)
int	WaveSelect;
{
	int			*Data;/*pointers to array of data*/
	int			*ReadWaveParms();
	int			Type_Size;
	
	if((Data=ReadWaveParms(WaveSelect))==NULL){
			DoError("ReadWaveParms returned NULL");
	}
	Type_Size=Data[1];
	return(Type_Size);
}

