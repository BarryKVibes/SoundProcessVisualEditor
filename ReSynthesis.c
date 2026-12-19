/*ReSynthesis.c by Barry Kirsch 2/28/90*/
#include"SP.h"
#include<math.h>
#define	PALETTE_PICT		149
#define	HORIZ	1
#define	AREA_R	16
#define	AREA_B	16
#define	STEP_H	40.0
#define	SMLSTEP_H	10.0
#define	MAXPOINTS	1000

int	*GetFFTHarmonics();

extern	FILE			*fp,*fopen();
extern	int 			left,right,top,bottom;
extern	Point			mouseLoc;
extern	WindowPtr		KeysWind;
		WindowPtr		FFTWind;
		Boolean			FFTWindExists;
extern	Boolean			IsDefiningRgn,IsFirstPoint;
		ControlHandle	FFTScrollH;
		short			FFTStart,FFTEnd;
		short			FFTdhGraf;
		int				FFToffseth;
		Rect			FFThScrollRect;
static	int				isize;
static	int				minh,maxh;
static	int				Hdiff;/*difference between picture width and window width*/
							/*This is the amount to scroll*/
static	int				smallsteph;

extern					Rect	aBigRect;
static	Rect			UpdateRect;
extern	PicHandle		thePicture;
static	double			x[1000];
static	int				numpts;
static	long			direction;
		Rect			FFTPalRect,FFTContentRect;
static		int				*Data;
static		int				*FFT;
static		int				numpages;
static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	ControlHandle	ctl;
	GrafPtr	thePort;
	pascal void	DoScroll();
	short	partcode,bogus;
	long	direction;
	int		NumPix;/*number of pixels to scroll*/
	
	GetPort(&thePort);
	if (partcode=FindControl(pt, thePort, &ctl)){ /*if mousedown in the control*/
		if(ctl==FFTScrollH){
			direction=GetCRefCon(ctl);
			if	(partcode==inThumb){
				FFTStart = GetCtlValue(ctl);
				direction = GetCRefCon(ctl);
				bogus = TrackControl(ctl,pt,nil);
	            FFTEnd = GetCtlValue(ctl);
				/*DBG"FFTStart=%d  FFTEnd=%d\n",FFTStart,FFTEnd);*/
				NumPix=(int)((long)((maxh-15-minh)-(thePort->portRect.right-thePort->portRect.left))
						*(FFTStart-FFTEnd)/((long)(maxh-15-minh)));
				ScrollContents(NumPix,0);
				/*DBG"thePort->portRect.right=%d thePort->portRect.left=%d,\n",
					thePort->portRect.right,thePort->portRect.left);
				DBG"NumPix=%d\n",NumPix);*/
			}/*end if in thumb*/
			else if(partcode!=0){
				FFTStart = GetCtlValue(ctl);
				direction = GetCRefCon(ctl);
				DBG"FFTStart=%d\n",FFTStart);
				bogus = TrackControl (ctl, pt, DoScroll);
			}/*end else !0*/
		}/*end if in scroll*/
	}/*end if find*/
	else{
		if(IsDefiningRgn){
			pt.h+=FFToffseth;
			MakeRgn(pt,FFToffseth,0);
		}	
		else{
			/*Check_FFTRgn(pt);*/
			SysBeep(1);
		}
	}/*end else*/
}

static Idle()
{
	GrafPtr	TempPort;
	GetPort(&TempPort);
	Display_Mouse();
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
int		i,l,t,r,b;

	GetPort(&thePort);
	l=FFTContentRect.left;
	t=FFTContentRect.top;
	r=FFTContentRect.right;
	b=FFTContentRect.bottom;
	EraseRect (&thePort->portRect);
	ReDrawFFTPalette();
	MoveScrollBars(thePort);/*moves definition but does not draw cntls*/
	UpdateRect=FFTContentRect;
	UpdateRect.bottom-=AREA_B;
	SetOrigin(FFTPalRect.left+FFTdhGraf, 0);
	ClipRect(&UpdateRect);
	MoveTo(l,(b-t)/2);
	for(i=0;i<numpages*256;++i){
		/*LineTo(i,(int)(((b-t-15)/2)-x[i]*(b-t-15)/2));*/	
		LineTo(i,(int)FFT[i]);	
	}
	SetOrigin(FFTPalRect.left, 0);
	ClipRect(&FFTContentRect);
	DrawControls((WindowPtr)thePort);
	ClipRect(&aBigRect);
}

static	Activate(active)
Boolean	active;
{
	if(active){
		PrintWindow();
	}
	else{
	}

}
static Close ()
{
	GrafPtr		thePort;

	GetPort (&thePort);				/* grafport of window to be closed */
	FFTWindExists=FALSE;
	SkelRmveWind ((WindowPtr) thePort);
}

static Clobber ()
{
	GrafPtr	thePort;

	GetPort (&thePort);				/* grafport of window to dispose of */
	FFTWindExists=FALSE;
	DisposeWindow ((WindowPtr) thePort);
}

FFTWindInit ()
{
			Rect		r,r2;
			CursHandle	theCursor;
			short		n;
			int			PaletteLeft,PaletteRight;

	thePicture = GetPicture(PALETTE_PICT);
	HLock(thePicture);
	PaletteLeft=(**thePicture).picFrame.left;
	PaletteRight=(**thePicture).picFrame.right-PaletteLeft;
	HUnlock(thePicture);

	SetRect (&r,PaletteRight, top+40, right,top+40+256+16);
	FFTWind = NewWindow (nil, &r, "\pFFT Edit Window", true,
				 noGrowDocProc, -1L, true, nil);
	(void) SkelWindow (FFTWind,
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				Update,		/* updates */
				Activate,	/* activate/deactivate events */
				Close,		/* close window, remove from menu */
				Clobber,	/* dispose of window */
				Idle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	/*DrawGrowIcon(FFTWind);*/
	MakeFFTPalette();
	FFTContentRect=FFTWind->portRect;
	SetOrigin(FFTPalRect.left, 0);
	FFTContentRect.left=FFTPalRect.right,
	FFTContentRect.right-=abs(FFTPalRect.right-FFTPalRect.left);
	DBG"In FFTinit FFTContentRect l,t,r,b=(%d,%d,%d,%d)\n",
			FFTContentRect.left,
			FFTContentRect.top,
			FFTContentRect.right,
			FFTContentRect.bottom);
	UpdateRect=FFTContentRect;
	UpdateRect.bottom-=AREA_B;
	minh=0;
	maxh=MAXPOINTS;

	FFToffseth=0;
	isize=(int)((float)MAXPOINTS/STEP_H);
	
	SetRect(&r2,FFTContentRect.left,FFTContentRect.bottom-AREA_B,
				FFTContentRect.right,FFTContentRect.bottom);
	FFTScrollH = NewControl (FFTWind, &r2, "\p", true,
								0,/*minimum control value*/
								0,/*current srcoll bar value*/
								MAXPOINTS,/*maximum control value*/
								scrollBarProc, HORIZ);
	
	FFT=GetFFTHarmonics(17);
	DBG"returned from GetFFTHarmonics\n");

	InitCursor();
	FFTWindExists=TRUE;
}


/*Moves values of the scroll bars but does not redraws them*/
static	MoveScrollBars(whichWindow)
WindowPtr	whichWindow;
{
	Rect	hScrollRect;
	
	SetRect(&hScrollRect,FFTContentRect.left,FFTContentRect.bottom-AREA_B,
				FFTContentRect.right,FFTContentRect.bottom);
	HLock(FFTScrollH);
	(**FFTScrollH).contrlRect=hScrollRect;
	HUnlock(FFTScrollH);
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
	
	l=FFTContentRect.left;
	t=FFTContentRect.top;
	r=FFTContentRect.right;
	b=FFTContentRect.bottom;

	FFTStart = GetCtlValue(theControl);
	direction = GetCRefCon(theControl);
	DBG"FFTStart=%d,",FFTStart);
	DBG"GetCtlMin=%d,",GetCtlMin(FFTScrollH));
	DBG"GetCtlMax=%d\n",GetCtlMax(FFTScrollH));
	
	GetPort(&thePort);
	pagesize=r-l;
	delta=0;
	if(theControl==FFTScrollH){
		switch(partcode) {
			case	inUpButton:
				if(FFTStart-isize>=GetCtlMin(FFTScrollH)){
					delta=-isize; 
				}
				else{
					delta=GetCtlMin(FFTScrollH)-FFTStart; 					
				}
			break;
			case	inDownButton:
				if(FFTStart+isize<=GetCtlMax(FFTScrollH)){
					delta=isize;
				}
				else{
					delta=GetCtlMax(FFTScrollH)-FFTStart; 					
				}
			break;
			case	inPageUp:		
				if(FFTStart-pagesize>=GetCtlMin(FFTScrollH)){
					delta=-pagesize;
				} 
				else{
					delta=GetCtlMin(FFTScrollH)-FFTStart; 					
				}
			break;
			case	inPageDown:
				if(FFTStart+pagesize<=GetCtlMax(FFTScrollH)){
					delta=pagesize;
				}
				else{
					delta=GetCtlMax(FFTScrollH)-FFTStart;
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
	UpdateFFT(dS.h, dS.v,updateRgn);
	/*ScrollContents(-smallsteph, 0);*/
	FFTEnd = GetCtlValue(theControl);
}	
/* ScrollContents scrolls the text and graphics that
   are in the content region of the window */
static	ScrollContents(dh, dv)
	short   dh,dv;
{
   RgnHandle   updateRgn;
	
	updateRgn = NewRgn();/*the region that the UpdateRect is scrolled out of*/
	ScrollRect(&UpdateRect, dh, dv, updateRgn);
	UpdateFFT(dh, dv,updateRgn);
	DisposeRgn(updateRgn);
}
static	UpdateFFT(dh, dv,updateRgn)
short   dh, dv;
RgnHandle   updateRgn;
{
	Point	S;
	Rect	tempRect;
	int		i,l,t,b,r;
	int		startx;
	
	SetPt(&S,GetCtlValue(FFTScrollH),0);
	DBG"S=(%d,%d)\n",S.h,S.v);
	l=FFTContentRect.left;
	t=FFTContentRect.top;
	r=FFTContentRect.right;
	b=FFTContentRect.bottom;
	
	FFTdhGraf -= dh;
	FFToffseth -= dh;
	SetOrigin(FFTPalRect.left+S.h,S.v);
	OffsetRgn(updateRgn, S.h, S.v);
	/*SetOrigin(FFTPalRect.left+FFTdhGraf, 0);*//*See I-187 In IM*/
	/*OffsetRgn(updateRgn, FFTdhGraf, 0);*/
	SetClip(updateRgn);/*allows drawing only in shifted area*/
	EraseRgn(updateRgn);
	
	if(dh<0){/*image moves left fix right side*/
		/*startx=r-l+FFToffseth+dh;*/
		startx=S.h+(r-l)+dh;
	}
	else{/*scroll up arrow (left) moves image right Fix left side*/
		/*startx=FFTdhGraf+dh;*/
		startx=S.h;
	}
	MoveTo(l,(b-t)/2);
	DBG"FFToffseth=%d startx=%d\n",FFToffseth,startx);
	for(i=startx;i<startx+abs(dh);++i){
		/*LineTo(i,(int)(((b-t-15)/2)-x[i]*(b-t-15)/2));*/
		LineTo(i,(int)FFT[i]);	
	}
	SetOrigin(FFTPalRect.left, 0);
	ClipRect(&aBigRect); 
}

MakeFFTPalette()
{
	GrafPtr	thePort;
	int		l,t,r,b;
	
	GetPort(&thePort);
	l=FFTWind->portRect.left-32;
	t=FFTWind->portRect.top;
	r=FFTWind->portRect.left;
	b=FFTWind->portRect.top+5*32;
	DBG"In make Pal l,t,r,b=(%d,%d,%d,%d)\n",l,t,r,b);
	/*SetRect(&FFTPalRect,l,t,r,b);*/
	SetRect(&FFTPalRect,0,t,r,b);
}

ReDrawFFTPalette()
{
	FrameRect(&FFTPalRect);
}

int	*GetFFTHarmonics(FFTSelect)
int	FFTSelect;/*FFTSelect 17-72*/
{
	int	i,j;
	int	*Data;/*pointers to array of data*/
	/*int	*ReadFFT(),*ReadFFTParms();*/
	int	FFT_Select,FFTType_Size;
	int	theFFT[2000];
	
#ifdef	DONTCOMPILE
	if((Data=ReadFFTParms(FFTSelect))!=NULL){
		DBG"We got FFT parms\n");
		for(i=0;i<=12;++i){
			DBG"Parm %d=%d\n",i+19,Data[i]);
		}
	}
	FFT_Select=Data[0];
	FFTType_Size=Data[1];
	switch(FFTType_Size){
		case	2:	numpages=1;break;
		case	3:	numpages=2;break;
		case	4:	numpages=4;break;
		default:	numpages=0;break;
	}
	for(i=0;i<numpages;++i){
		if((Data=ReadFFT(FFTSelect))!=NULL){
			/*copy the data into a larger array*/
			for(j=0;j<256;++j){
				theFFT[256*i+j]=Data[j];
			}
		}
	}
	FFToffseth=0;
	DBG"Before SetCtlMax\n");
	SetCtlMax(FFTScrollH,max(256,
				(256-(FFTContentRect.right-FFTContentRect.left))));
/*	SetCtlMax(FFTScrollH,(FFTContentRect.right-
									FFTContentRect.left));*/
	DBG"SetCtlMax OK\n");
	SetCtlValue(FFTScrollH, 0);
	DBG"SetCtlValue OK\n");
	isize=(int)((float)(max(256/5,
				(256-(FFTContentRect.right-FFTContentRect.left))))/5);
	DBG"in GetFFTHarmonics isize=%d\n",isize);
#endif
	return(&theFFT[0]);
}