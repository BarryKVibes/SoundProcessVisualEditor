/*AlgSelect.c by Barry Kirsch 2/8/90*/
/*Added Mickey Mouse for Repeat time 3/15/90*/
#include"SP.h"
#include"algorithms.h"
#define	LOC				1007
#define	VOLPICT				144
#define	VOLSLIDERPICT		145

extern	int			ConnectStatus;
extern	int			SendOnlyOnOK;
extern	int			*ReadParameter();
extern	int			*ParmData;

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	Boolean		IsDefiningRgn,IsFirstPoint;
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/
extern	int 		left,right,top,bottom;
extern	Point		mouseLoc;
extern	WindowPtr	AlgSelectWind[2];
extern	int			ReTrigTime[2],RepeatCntr[2];
extern	int			OscAlg[2];
		Rect		AlgPictRect;
extern	int			RegionHit;/*indicates the last region 
								in the archwind was hit*/
		Rect		AlgRect[MAXALG_RECTS];
extern	Rect		pictrect;
extern	PicHandle	thePicture;
extern	GrafPtr 	NewOffPort ();
		Rect		CoarseHandRect[16];
		Point		CoarseOffset[16];
		Rect		FineHandRect[16];
		Point		FineOffset[16];
		Rect		MickeyPictRect,TimeRect;
		RgnHandle	CoarseRgn,FineRgn;
		RgnHandle	tempFineRgn,tempCoarseRgn;
		Rect		tempMickeyPictRect,tempFineHandRect,tempCoarseHandRect;
		Rect		tempAlgRect12,tempTimeRect;
		Rect		MickeyOffRect,DRect;
		Rect		MouseAngleRect;
		Rect		RepeatOffRect;
		Rect		CountSliderRect,VolPictRect;
		Rect		TempCountSliderRect,TempVolPictRect;
		Rect		RetriggerTimeRect,RepeatCountRect;/*the rect where
												those parameter picts go*/
static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	if(IsDefiningRgn){
		/*pt.h+=Archoffseth;
		pt.v+=Archoffsetv;
		MakeRgn(pt,Archoffseth,Archoffsetv);*/
		MakeRgn(pt,0,0);
	}	
	else{
		Check_AlgRect(pt);
	}
}

static Idle()
{
#ifdef	DONTCOMPILE
	GrafPtr	TempPort;
	GetPort(&TempPort);
	SetPort(ArchWind);
	Display_Mouse();
/*	SetPort(TempPort);*/
/*	FlushMIDI(SerialPort);*/
	SetPort(KeysWind);
	KeysIdle();
	SetPort(TempPort);
#endif
}


static DoWUpdate (resized)
Boolean	resized;
{
	int		n,l,t,r,b,WhichAlg;
	char	theStr[255];
	
	/*find out which window is being updated and associate it w/ WhichAlg*/
	/*do I need to store the current WhichAlg?*/
	WhichAlg=WhichAlgIsThis();
	DisplaythePict(ALGPICT,AlgPictRect);
	if(OscAlg[WhichAlg]!=11){
		InvertRect(&AlgRect[OscAlg[WhichAlg]-1]);/*select it */
	}
	ReDrawMickey();
	ReDrawSlider();
}

static	DoWActivate(active)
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
int	WhichAlg;

	GetPort (&thePort);				/* grafport of window to be closed */
	WhichAlg=WhichAlgIsThis();
	SkelRmveWind ((WindowPtr) thePort);
}



static Clobber ()
{
	GrafPtr	thePort;
	int	WhichAlg;
	
	GetPort (&thePort);				/* grafport of window to dispose of */
	WhichAlg=WhichAlgIsThis();
	AlgSelectWind[WhichAlg]=nil;
/*	DisposeRgn(FineRgn);
	DisposeRgn(CoarseRgn);
	DisposeRgn(tempFineRgn);
	DisposeRgn(tempCoarseRgn);*//*Do I need?*/
	DisposeWindow ((WindowPtr) thePort);
}

AlgSelectWindInit (WhichAlg)
int	WhichAlg;
{
	Rect		windRect,r2;
	short	n;
	int				l,t,r,b,GetOK;
	int			x,y;

	GetOK=GetLOC(LOC+WhichAlg,&x,&y);

	if(AlgSelectWind[WhichAlg]==nil){/*Don't make WhichAlg global, pass
										it into init(WhichAlg)*/
		thePicture = GetPicture(ALGPICT);
		HLock(thePicture);
		/*DrawPicture(thePicture,&dstRect);*/
		AlgPictRect.left=0;
		AlgPictRect.top=0;
		AlgPictRect.right=(**thePicture).picFrame.right-
								(**thePicture).picFrame.left;
		AlgPictRect.bottom=(**thePicture).picFrame.bottom-
								(**thePicture).picFrame.top;
		HUnlock(thePicture);
		l=((right-left)/2)-((AlgPictRect.right-AlgPictRect.left)/2);
		t=((bottom-top)/2)-((AlgPictRect.bottom-AlgPictRect.top)/2);
		r=l+(AlgPictRect.right-AlgPictRect.left);
		b=t+(AlgPictRect.bottom-AlgPictRect.top);
		if( (!GetOK || (x+r)>right)||((y+b)>bottom) ){/*out of window bounds*/
			SetRect (&windRect, l,t,r,b);/*default*/
		}
		else{
			SetRect (&windRect, x, y,
				 x+(AlgPictRect.right-AlgPictRect.left),
				 y+(AlgPictRect.bottom-AlgPictRect.top));/*stored location*/
		}
		AlgSelectWind[WhichAlg] = NewWindow (nil, &windRect, "\pAlgorithm Selection", true,
					 noGrowDocProc, -1L, true, nil);
		(void) SkelWindow (AlgSelectWind[WhichAlg],
					Mouse,		/* mouseclicks */
					nil,		/* key clicks */
					DoWUpdate,	/* updates */
					DoWActivate,		/* activate/deactivate events */
					Close,	/* close window, remove from menu */
					Clobber,	/* dispose of window */
					Idle,		/* idle proc */
					true);		/* irrelevant, since no idle proc */
		
		WaitCursor();
		/*Define_AlgRect();*/
		InitCursor();
		SelectWindow(AlgSelectWind[WhichAlg]);
	}/*end if ==nil*/
	else{
		SelectWindow(AlgSelectWind[WhichAlg]);
	}
		GetAlgInfo(WhichAlg);
}	


Check_AlgRect(pt)
Point	pt;
{
	int	n;
	PicHandle	thePicture;
	Integer	theMask;
	short	item_hit;
	DialogPtr	theDialog;

	for(n=0;n<MAXALG_RECTS;n++){
		if(PtInRect(pt,&AlgRect[n])){
			if(n==11){
				FollowMickey();
				FollowRepeatCountSlider();
			}
			else	FollowAlgSelect(n);
		}/*end if*/
	}/*end for*/
}

FollowAlgSelect(RectHiLited)
int		RectHiLited;/* 0 to n-1 the region that is already highlighted*/
{
Point	pt;
int		n,WhichAlg;
GrafPtr	thePort;
	
	GetPort(&thePort);
	if(RectHiLited!=11){
		WhichAlg=WhichAlgIsThis();	
		if(RectHiLited!=OscAlg[WhichAlg]-1){
			InvertRect(&AlgRect[OscAlg[WhichAlg]-1]);/*deselect old one*/
			InvertRect(&AlgRect[RectHiLited]);/*select new one for the first time*/
			OscAlg[WhichAlg]=RectHiLited+1;
		}
		while(StillDown()){
			GetMouse(&pt);
			if(!PtInRect(pt,&AlgRect[RectHiLited])){/*not in hilited region anymore*/
				for(n=0;n<MAXALG_RECTS-1;n++){/*check which one it is in*/
					if(PtInRect(pt,&AlgRect[n])){
						InvertRect(&AlgRect[RectHiLited]);/*deselect old one */
						RectHiLited=n;
						InvertRect(&AlgRect[RectHiLited]);/*select new one */
						OscAlg[WhichAlg]=n+1;
						break;
					}
				}/*end for*/
			}/*end if not in the region anymore*/
		}/*end while*/
		SetOscPair(WhichAlg+1);/*set osc pair*/
		WriteParameter(75,OscAlg[WhichAlg]);/*set the osc alg select*/
	}/*end if !=11*/	
}

Define_AlgRect()
{
	int	l,t,r,b,n,ArmLength;
	PicHandle	PictF,PictC;/*Fine and Coarse pictures*/
	RgnHandle	TempRgn1,TempRgn2;
	Rect		CircRect;
	
	SetRect(&AlgRect[ALG1_RECT],0,0,68,76);
	SetRect(&AlgRect[ALG2_RECT],68,0,137,75);
	SetRect(&AlgRect[ALG3_RECT],137,0,193,76);
	SetRect(&AlgRect[ALG4_RECT],193,0,257,76);
	SetRect(&AlgRect[ALG5_RECT],258,0,336,76);
	SetRect(&AlgRect[ALG6_RECT],0,76,92,161);
	SetRect(&AlgRect[ALG7_RECT],92,76,171,161);
	SetRect(&AlgRect[ALG8_RECT],171,76,253,160);
	SetRect(&AlgRect[ALG9_RECT],253,76,336,160);
	SetRect(&AlgRect[ALG10_RECT],1,162,90,264);
	SetRect(&AlgRect[ALG11_RECT],240,162,333,264);
	SetRect(&AlgRect[ALG12_RECT],92,162,238,264);
	SetPt(&FineOffset[0],17,-9);
	SetPt(&FineOffset[1],22,-7);
	SetPt(&FineOffset[2],22,0);
	SetPt(&FineOffset[3],22,12);
	SetPt(&FineOffset[4],22,27);
	SetPt(&FineOffset[5],22,31);
	SetPt(&FineOffset[6],22,31);
	SetPt(&FineOffset[7],22,31);
	SetPt(&FineOffset[8],14,31);
	SetPt(&FineOffset[9],2,31);
	SetPt(&FineOffset[10],-8,31);
	SetPt(&FineOffset[11],-15,31);
	SetPt(&FineOffset[12],-17,24);
	SetPt(&FineOffset[13],-16,12);
	SetPt(&FineOffset[14],-9,1);
	SetPt(&FineOffset[15],2,-6);

	SetPt(&CoarseOffset[0],7,-2);
	SetPt(&CoarseOffset[1],15,-2);
	SetPt(&CoarseOffset[2],21,1);
	SetPt(&CoarseOffset[3],21,8);
	SetPt(&CoarseOffset[4],21,16);
	SetPt(&CoarseOffset[5],21,24);
	SetPt(&CoarseOffset[6],21,30);
	SetPt(&CoarseOffset[7],21,30);
	SetPt(&CoarseOffset[8],21,30);
	SetPt(&CoarseOffset[9],15,31);
	SetPt(&CoarseOffset[10],3,31);
	SetPt(&CoarseOffset[11],-5,31);
	SetPt(&CoarseOffset[12],-12,31);
	SetPt(&CoarseOffset[13],-12,25);
	SetPt(&CoarseOffset[14],-8,13);
	SetPt(&CoarseOffset[15],-2,5);

	SetRect(&TimeRect,AlgRect[ALG12_RECT].left+20,
		AlgRect[ALG12_RECT].bottom-10,
		AlgRect[ALG12_RECT].left+60,AlgRect[ALG12_RECT].bottom);
	thePicture = GetPicture(MICKEY_PICT);
	HLock(thePicture);
	SetRect (&MickeyPictRect, 0,0,(**thePicture).picFrame.right-
								(**thePicture).picFrame.left,
							   (**thePicture).picFrame.bottom-
								(**thePicture).picFrame.top);
	OffsetRect(&MickeyPictRect,AlgRect[ALG12_RECT].left+20,
							AlgRect[ALG12_RECT].top+20);
	
	HUnlock(thePicture);
	for(n=0;n<16;++n){
		PictF = GetPicture(3000+n);/*fine arm*/
		PictC = GetPicture(4000+n);/*coarse arm*/
		HLock(PictF);
			l=0;t=0;
			r=(**PictF).picFrame.right-(**PictF).picFrame.left;
			b =(**PictF).picFrame.bottom-(**PictF).picFrame.top;
			SetRect (&FineHandRect[n], l,t,r,b);
			OffsetRect(&FineHandRect[n],MickeyPictRect.left+FineOffset[n].h,
										MickeyPictRect.top+FineOffset[n].v);
		HUnlock(PictF);
		HLock(PictC);
			l=0;t=0;
			r=(**PictC).picFrame.right-(**PictC).picFrame.left;
			b =(**PictC).picFrame.bottom-(**PictC).picFrame.top;
			SetRect (&CoarseHandRect[n], l,t,r,b);
			OffsetRect(&CoarseHandRect[n],MickeyPictRect.left+CoarseOffset[n].h,
										MickeyPictRect.top+CoarseOffset[n].v);
		HUnlock(PictC);
	}
	ArmLength=(FineHandRect[0].bottom-FineHandRect[0].top);
	l=FineHandRect[12].left;
	t=FineHandRect[0].top;
	r=FineHandRect[4].right;
	b=FineHandRect[8].bottom;
	SetRect(&CircRect,l,t,r,b);
	MouseAngleRect=CircRect;
	/*-------Define FineRgn------*/
	InsetRect(&CircRect,-4,-4);
	TempRgn1 = NewRgn();
	OpenRgn();
		FrameOval(&CircRect);
	CloseRgn(TempRgn1);
	InsetRect(&CircRect,10,10);
	TempRgn2 = NewRgn();
	OpenRgn();
		FrameOval(&CircRect);
	CloseRgn(TempRgn2);
	FineRgn = NewRgn();
		DiffRgn(TempRgn1,TempRgn2,FineRgn);
	DisposeRgn(TempRgn1);
	DisposeRgn(TempRgn2);
	/*-------Define CoarseRgn------*/
	TempRgn1 = NewRgn();
	OpenRgn();
		FrameOval(&CircRect);
	CloseRgn(TempRgn1);
	TempRgn2 = NewRgn();
	InsetRect(&CircRect,10,10);
	OpenRgn();
		FrameOval(&CircRect);
	CloseRgn(TempRgn2);
	CoarseRgn = NewRgn();
		DiffRgn(TempRgn1,TempRgn2,CoarseRgn);
	DisposeRgn(TempRgn1);
	DisposeRgn(TempRgn2);
	

	thePicture = GetPicture(VOLPICT);
	HLock(thePicture);
	VolPictRect.left=0;
	VolPictRect.top=0;
	VolPictRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left;
	VolPictRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top;
	HUnlock(thePicture);
	OffsetRect(&VolPictRect,AlgRect[ALG12_RECT].left+95,
							AlgRect[ALG12_RECT].top+1);
	
	thePicture = GetPicture(VOLSLIDERPICT);
	HLock(thePicture);
	CountSliderRect.left=0;
	CountSliderRect.top=0;
	CountSliderRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left;
	CountSliderRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top;
	HUnlock(thePicture);
	OffsetRect(&CountSliderRect,VolPictRect.left+1,VolPictRect.top+5);
	RetriggerTimeRect=AlgRect[ALG12_RECT];
	RetriggerTimeRect.right=AlgRect[ALG12_RECT].left+95;
	RepeatCountRect=AlgRect[ALG12_RECT];
	RepeatCountRect.left=RetriggerTimeRect.right;
	DefineOffsets();
}

DefineOffsets()
{

	MickeyOffRect.left=0;
	MickeyOffRect.top=0;
	MickeyOffRect.right=RetriggerTimeRect.right-RetriggerTimeRect.left;
	MickeyOffRect.bottom=RetriggerTimeRect.bottom-RetriggerTimeRect.top;
	RepeatOffRect.left=0;
	RepeatOffRect.top=0;
	RepeatOffRect.right=RepeatCountRect.right-RepeatCountRect.left;
	RepeatOffRect.bottom=RepeatCountRect.bottom-RepeatCountRect.top;

	tempFineRgn=NewRgn();
	tempCoarseRgn=NewRgn();
	CopyRgn (FineRgn,tempFineRgn);
	CopyRgn (CoarseRgn,tempCoarseRgn);

	DRect=AlgRect[ALG12_RECT];
	tempMickeyPictRect=MickeyPictRect;
	tempAlgRect12=AlgRect[ALG12_RECT];
	tempTimeRect=TimeRect;
	OffsetRect(&tempMickeyPictRect,-DRect.left,-DRect.top);
	OffsetRect(&tempAlgRect12,-DRect.left,-DRect.top);
	OffsetRect(&tempTimeRect,-DRect.left,-DRect.top);
	OffsetRgn(tempFineRgn,-DRect.left,-DRect.top);
	OffsetRgn(tempCoarseRgn,-DRect.left,-DRect.top);
	
	TempCountSliderRect=CountSliderRect;
	TempVolPictRect=VolPictRect;
	OffsetRect(&TempCountSliderRect,-RepeatCountRect.left,-RepeatCountRect.top);
	OffsetRect(&TempVolPictRect,-RepeatCountRect.left,-RepeatCountRect.top);
}
ReDrawMickey()
{
	int	n,l,t,r,b,WhichAlg;
	char	theStr[255];
	GrafPtr	myOffPort,thePort;
	
	GetPort(&thePort);
	WhichAlg=WhichAlgIsThis();
	myOffPort = NewOffPort (MickeyOffRect);
	SetPort(myOffPort);/*draw to offscreen*/
	EraseRect(&MickeyOffRect);
	/*FrameRgn(tempFineRgn);
	FrameRgn(tempCoarseRgn);*/
	DisplaythePict(MICKEY_PICT,tempMickeyPictRect);
	
	n=ReTrigTime[WhichAlg]%16;/*fine value (ReTrigTime=1..ff)*/
	tempFineHandRect=FineHandRect[n];
	OffsetRect(&tempFineHandRect,-DRect.left,-DRect.top);
	DisplaythePict(FINETIME1+n,tempFineHandRect);
	
	n=ReTrigTime[WhichAlg]/16;/*coarse value*/
	tempCoarseHandRect=CoarseHandRect[n];
	OffsetRect(&tempCoarseHandRect,-DRect.left,-DRect.top);
	DisplaythePict(CRSTIME1+n,tempCoarseHandRect);
	
	TextFont(geneva);
	TextSize(9);
	l=tempAlgRect12.left+10;
	t=tempAlgRect12.top+10;
	MoveToDrawCstr(l,t,"RE-TRIGGER TIME");
	EraseRect(&tempTimeRect);
	FrameRect(&tempTimeRect);
	sprintf(theStr,"%d",ReTrigTime[WhichAlg]);
	MoveToDrawCstr(tempTimeRect.left+2,tempTimeRect.bottom-2,theStr);	
	MoveToDrawCstr(tempTimeRect.right-StringWidth("\pms"),
		tempTimeRect.bottom-2,"ms");
	
	SetPort(thePort);/*give back old port*/
	/*copy from offscreen to window port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&MickeyOffRect,&RetriggerTimeRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}

FindMouseAngle(pt)
Point	pt;
{
	int	theAngle;
	PtToAngle(&MouseAngleRect,pt,&theAngle);
	return	theAngle;
}

FollowMickey()
{
	Point	pt;
	int		theTime,ptAngle,WhichAlg;
	int		minAngle,maxAngle;

	GetMouse(&pt);
	WhichAlg=WhichAlgIsThis();
	if(PtInRgn(pt,CoarseRgn)){
		while(StillDown()){
			GetMouse(&pt);
			theTime=ReTrigTime[WhichAlg]/16;
			ptAngle=FindMouseAngle(pt);
			if((ptAngle-(int)(theTime*22.5)>=0)&&
					(ptAngle-(int)(theTime*22.5)<=180)){
				ReTrigTime[WhichAlg]+=16;
				if(ReTrigTime[WhichAlg]>0xff) ReTrigTime[WhichAlg]%=0xff;
				ReDrawMickey();
			}
			else{
				ReTrigTime[WhichAlg]-=16;
				if(ReTrigTime[WhichAlg]<0) ReTrigTime[WhichAlg]+=0xff;
				ReDrawMickey();
			}
		}/*end while*/
		if(!SendOnlyOnOK){
			if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
				SetOscPair(WhichAlgIsThis()+1);
				WriteParameter(83,ReTrigTime[WhichAlg]);
			}/*end if connected*/
		}/*end if OK*/
	}/*end if first in coarse*/
	else if(PtInRgn(pt,FineRgn)){
		while(StillDown()){
			GetMouse(&pt);
			theTime=ReTrigTime[WhichAlg]%16;/*get fine time*/
			ptAngle=FindMouseAngle(pt);
			if((ptAngle-(int)(theTime*22.5)>=0)&&
					(ptAngle-(int)(theTime*22.5)<=180)){
				ReTrigTime[WhichAlg]+=1;
				if(ReTrigTime[WhichAlg]>0xff) ReTrigTime[WhichAlg]%=0xff;
				ReDrawMickey();
			}
			else{
				ReTrigTime[WhichAlg]-=1;
				if(ReTrigTime[WhichAlg]<0) ReTrigTime[WhichAlg]+=0xff;
				ReDrawMickey();
			}
		}/*end while*/
		if(!SendOnlyOnOK){
			if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
				SetOscPair(WhichAlgIsThis()+1);
				WriteParameter(83,ReTrigTime[WhichAlg]);
			}/*end if connected*/
		}/*end if OK*/
	}/*end if first in fine*/
}
FollowRepeatCountSlider()
{
	Point	pt,SliderPt;
	GrafPtr	thePort;
	int		WhichAlg;
	
	if(PtInRect(pt,&VolPictRect)){
		GetPort(&thePort);
		WhichAlg=WhichAlgIsThis();
		GetMouse(&SliderPt);
		GetMouse(&pt);
		while(StillDown()){
			if(SliderPt.v<VolPictRect.top+10) SliderPt.v=VolPictRect.top+10;
			if(SliderPt.v>=VolPictRect.bottom-11) SliderPt.v=VolPictRect.bottom-11;
			if(pt.v!=SliderPt.v){
				pt.v=SliderPt.v;/*save old point*/
				RepeatCntr[WhichAlg]=63-(pt.v-VolPictRect.top)+10;
				ReDrawSlider();
			}	
			GetMouse(&SliderPt);
		}/*end while still down*/
		if(!SendOnlyOnOK){
			if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
				SetOscPair(WhichAlg+1);
				WriteParameter(84,RepeatCntr[WhichAlg]);
			}/*end if connected*/
		}/*end if OK*/
	}/*end if in volrect*/
}
ReDrawSlider()
{	
	int	n,l,t,r,b;
	int	WhichAlg;
	char	str[255];
	Rect	OffCountSliderRect;
	Point	pt;
	GrafPtr	myOffPort,thePort;
	
	GetPort(&thePort);
	WhichAlg=WhichAlgIsThis();
	n=RepeatCntr[WhichAlg];
	OffCountSliderRect=TempCountSliderRect;
	OffsetRect(&OffCountSliderRect,0,63-n);
	/*GetPort(&thePort);*/
	myOffPort = NewOffPort (RepeatOffRect);
	SetPort(myOffPort);/*draw to offscreen*/
	DisplaythePict(VOLPICT,TempVolPictRect);
	DisplaythePict(VOLSLIDERPICT,OffCountSliderRect);
	sprintf(str,"%d",RepeatCntr[WhichAlg]);
	TextFont(geneva);
	TextSize(9);
	MoveToDrawCstr(OffCountSliderRect.right+2,OffCountSliderRect.bottom,str);
	l=tempAlgRect12.left;
	t=TempVolPictRect.bottom+8;
	MoveToDrawCstr(l,t,"Repeat");

	l=tempAlgRect12.left;
	t=TempVolPictRect.bottom+16;
	MoveToDrawCstr(l,t,"Counter");
	SetPort(thePort);/*give back old port (must be before copybits)*/
	/*copy from offscreen to window port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&RepeatOffRect,&RepeatCountRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}

WhichAlgIsThis()
{
	int	WhichAlg=0;
	GrafPtr	thePort;
	
	GetPort(&thePort);
	if(AlgSelectWind[0]!=nil) if(thePort == AlgSelectWind[0]) WhichAlg=0;
	if(AlgSelectWind[1]!=nil) if(thePort == AlgSelectWind[1]) WhichAlg=1;
	return	WhichAlg;
}

GetAlgInfo(WhichAlg)
int	WhichAlg;
{
	SetOscPair(WhichAlg+1);/*set osc pair*/
	if(PARM_NOT_NULL(75)) OscAlg[WhichAlg]=ParmData[0];
	if(PARM_NOT_NULL(83)) ReTrigTime[WhichAlg]=ParmData[0];/*value 0x01 to 0xff*/
	if(PARM_NOT_NULL(84)) RepeatCntr[WhichAlg]=ParmData[0];/*value 00-63*/
}
