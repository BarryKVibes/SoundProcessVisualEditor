/*Architecture.c by Barry Kirsch 10/31/89*/
#include"SP.h"
#include"Arch Defines.h"
#include<math.h>

#define	LOC				1016
#define	PALETTE_PICT		149
#define	SW_LENGTH			20
#define	OPEN_HEIGHT			-15
#define	CLOSED_HEIGHT		-5

extern	int			OldMac;
extern	int			*ReadParameter();
extern	int			*ParmData;
extern	WindowPtr		KeysWind;
extern	FILE			*fp,*fopen();
extern	int				DebugOn;
extern	int 			mouseLoc;
extern	int 			left,right,top,bottom;
extern	WindowPtr		ArchWind;
		Rect			PatchPictRect;
		Rect			UpdateRect;
extern	Boolean			IsDefiningRgn,IsFirstPoint;
		int				Hdiff,Vdiff;/*difference between picture width and window width*/
							/*This is the amount to scroll*/
		int				smallsteph,smallstepv,bigsteph,bigstepv;
pascal	Boolean			WaveFilterProc();
extern	Boolean			SerialPort;/*0 Modem, 1=Printer*/

		ControlHandle	ArchScrollH,ArchScrollV;
		short			ArchStart,ArchEnd;
		short			ArchdhGraf,ArchdvGraf;
		int				Archoffseth,Archoffsetv;
		Rect			ArchhScrollRect,ArchvScrollRect;
extern	Rect			aBigRect;
		int				WaveChoice=1;
		Rect			pictrect;
extern	PicHandle		thePicture;

		RgnHandle		ArchRgn[50];
extern	DialogPtr		MakeTuner(),DefineLFOWaveForm();
extern	DialogPtr 		ChooseWaveForm(),RenameWave();
extern	DialogPtr		MakeSplitDlg();
extern	DialogPtr		EditEnvelope();

		int				RegionHit;/*indicates the last region
							in the archwind was hit*/
		int				Switch[4];
		Point			SwFrom[4];/*top left point of SwRect*/
		Rect			SwRect[4];
static	long			direction;
static	int				hSmallSize,vSmallSize;/*amount to scroll w/ arrows*/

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
	GrafPtr	ArchPort;
	
	GetPort(&ArchPort);
	if (partcode=FindControl(pt, ArchPort, &ctl)) /*if mousedown in the control*/
	{
		if((ctl==ArchScrollH)||(ctl==ArchScrollV)){
			direction=GetCRefCon(ctl);
			if	(partcode==inThumb){
				ArchStart = GetCtlValue(ctl);
				bogus = TrackControl(ctl,pt,nil);
	            ArchEnd = GetCtlValue(ctl);
				/*DBG"ArchStart=%d  ArchEnd=%d\n",ArchStart,ArchEnd);*/
				if(direction == VERT){
					NumPix=(ArchStart-ArchEnd);
					ScrollContents(0,NumPix);
				}
				else if(direction == HORIZ){
					NumPix=(ArchStart-ArchEnd);
					ScrollContents(NumPix,0);
				}
			}/*end if in thumb*/
			else if(partcode!=0){
				ArchStart = GetCtlValue(ctl);
				direction = GetCRefCon(ctl);
				/*DBG"ArchStart=%d\n",ArchStart);*/
				bogus = TrackControl (ctl, pt, DoScroll);
			}/*end else !0*/
		}/*end if in scroll*/
	}/*end if find*/
	else{
		if(IsDefiningRgn){
			pt.h+=Archoffseth;
			pt.v+=Archoffsetv;
			MakeRgn(pt,Archoffseth,Archoffsetv);
		}	
		else{
			Check_ArchRgn(pt);
		}
	}/*end else*/
}

static Idle()
{
	GrafPtr	TempPort;
	GetPort(&TempPort);
	SetPort(ArchWind);
	Display_Mouse();
/*	SetPort(TempPort);*/
/*	FlushMIDI(SerialPort);*/
	SetPort(KeysWind);
	KeysIdle();
	SetPort(TempPort);
}


static DoWUpdate (resized)
Boolean	resized;
{
Rect	tempRect;
	GrafPtr		ArchPort;
	
	GetPort(&ArchPort);
	if(resized){
		SetArchWindCntlValues();
	}
	EraseRect (&ArchPort->portRect);
	tempRect=PatchPictRect;
	MoveScrollBars(ArchPort);/*moves defn but does not draw cntls*/
	UpdateRect=ArchPort->portRect;
	UpdateRect.right-=AREA_R;
	UpdateRect.bottom-=AREA_B;
	ClipRect(&UpdateRect);
	OffsetRect(&tempRect,-Archoffseth,-Archoffsetv);
	DisplaythePict(ARCHPICT,tempRect);
	UpdateSwitches();
	ClipRect(&ArchPort->portRect);
	DrawControls((WindowPtr)ArchPort);
	DrawGrowIcon((WindowPtr)ArchPort);
	ClipRect(&aBigRect);
}

/*Moves values of the scroll bars but does not redraws them*/
MoveScrollBars(whichWindow)
WindowPtr	whichWindow;
{
	Rect	hScrollRect,vScrollRect;
	
	SetRect(&hScrollRect,whichWindow->portRect.left-1,
						whichWindow->portRect.bottom-15,
						whichWindow->portRect.right-14,
						whichWindow->portRect.bottom+1);
	SetRect(&vScrollRect,whichWindow->portRect.right-15,
						whichWindow->portRect.top-1,
						whichWindow->portRect.right+1,
						whichWindow->portRect.bottom-14);
	HLock(ArchScrollH);
	HLock(ArchScrollV);
	(**ArchScrollH).contrlRect=hScrollRect;
	(**ArchScrollV).contrlRect=vScrollRect;
	HUnlock(ArchScrollH);
	HUnlock(ArchScrollV);
}
pascal void DoScroll(theControl,partcode)
	ControlHandle		theControl;
	short				partcode;
{	
	GrafPtr		thePort;
	int			delta,pagesize;
	Point		S,dS;
	Rect		viewBnds;
   	RgnHandle   updateRgn;
	int			i,l,t,b,r;
	
	GetPort(&thePort);
	l=thePort->portRect.left;
	t=thePort->portRect.top;
	r=thePort->portRect.right;
	b=thePort->portRect.bottom;

	ArchStart = GetCtlValue(theControl);
	direction = GetCRefCon(theControl);
	/*DBG"ArchStart=%d,",ArchStart);
	DBG"GetCtlMin=%d,",GetCtlMin(ArchScrollH));
	DBG"GetCtlMax=%d\n",GetCtlMax(ArchScrollH));*/
	
	pagesize=r-l;
	delta=0;

	if((theControl==ArchScrollH)||(theControl==ArchScrollV)){
		switch(partcode) {
				case	inUpButton:
				if(direction == VERT) {
					if(ArchStart-vSmallSize>=GetCtlMin(ArchScrollV)){
						delta=-vSmallSize; 
					}
					else{
						delta=GetCtlMin(ArchScrollV)-ArchStart; 					
					}
				}
				else if(direction == HORIZ){
					if(ArchStart-hSmallSize>=GetCtlMin(ArchScrollH)){
						delta=-hSmallSize; 
					}
					else{
						delta=GetCtlMin(ArchScrollH)-ArchStart; 					
					}
				}
				break;
			
			case	inDownButton:
				if(direction == VERT) {
					if(ArchStart+vSmallSize<=GetCtlMax(ArchScrollV)){
						delta=vSmallSize;
					}
					else{
						delta=GetCtlMax(ArchScrollV)-ArchStart; 					
					}
				}
				else if(direction == HORIZ){
					if(ArchStart+hSmallSize<=GetCtlMax(ArchScrollH)){
						delta=hSmallSize;
					}
					else{
						delta=GetCtlMax(ArchScrollH)-ArchStart; 					
					}
				}
				break;
				
			case	inPageUp:		
				if(direction == VERT) {
					if(ArchStart-pagesize>=GetCtlMin(ArchScrollV)){
						delta=-pagesize;
					} 
					else{
						delta=GetCtlMin(ArchScrollV)-ArchStart; 					
					}
				}
				else if(direction == HORIZ){
					if(ArchStart-pagesize>=GetCtlMin(ArchScrollH)){
						delta=-pagesize;
					} 
					else{
						delta=GetCtlMin(ArchScrollH)-ArchStart; 					
					}
				}
				break;
				
			case	inPageDown:
				if(direction == VERT) {
					if(ArchStart+pagesize<=GetCtlMax(ArchScrollV)){
						delta=pagesize;
					}
					else{
						delta=GetCtlMax(ArchScrollV)-ArchStart;
					}				
				}
				else if(direction == HORIZ){
					if(ArchStart+pagesize<=GetCtlMax(ArchScrollV)){
						delta=pagesize;
					}
					else{
						delta=GetCtlMax(ArchScrollV)-ArchStart;
					}				
				}
				break;
			default:	break;
		}/*end sw*/
	}/*end if*/
	SetPt(&S,GetCtlValue(ArchScrollH),GetCtlValue(ArchScrollV));
	SetCtlValue(theControl, GetCtlValue(theControl)+delta);
	SetPt(&dS,S.h-GetCtlValue(ArchScrollH),S.v-GetCtlValue(ArchScrollV));
	updateRgn = NewRgn();/*the region that the UpdateRect is scrolled out of*/
	ScrollRect(&UpdateRect,dS.h,dS.v,updateRgn);
	UpdateArch(dS.h, dS.v,updateRgn);
	/*ScrollContents(-smallsteph, 0);*/
	ArchEnd = GetCtlValue(theControl);
}	
/* ScrollContents scrolls the text and graphics that
   are in the content region of the window */
static	ScrollContents(dh, dv)
	short   dh,dv;
{
   RgnHandle   updateRgn;
	
	updateRgn = NewRgn();/*the region that the UpdateRect is scrolled out of*/
	ScrollRect(&UpdateRect, dh, dv, updateRgn);
	UpdateArch(dh, dv,updateRgn);
	DisposeRgn(updateRgn);
}
static	UpdateArch(dh, dv,updateRgn)
   short   dh, dv;
	RgnHandle   updateRgn;
{
	Point	S;
	Rect	tempRect;
	
	SetPt(&S,GetCtlValue(ArchScrollH),GetCtlValue(ArchScrollV));
/*	DBG"S=(%d,%d)\n",S.h,S.v);*/
	
	ArchdhGraf -= dh;
	ArchdvGraf -= dv;
	Archoffseth -=dh;
	Archoffsetv -=dv;

	tempRect = UpdateRect;
	SetOrigin(S.h,S.v);
	OffsetRgn(updateRgn, S.h, S.v);
	OffsetRect(&tempRect, ArchdhGraf, ArchdvGraf);
	SetClip(updateRgn);/*allows drawing only in shifted area*/
	EraseRgn(updateRgn);
	DisplaythePict(ARCHPICT,PatchPictRect);
	SetOrigin(0, 0);
	UpdateSwitches();
	ClipRect(&aBigRect); 
}

static	DoWActivate(active)
Boolean	active;
{
	extern	MenuHandle	ArchQuickiesMenu,ArchQckHMenu;
	void	DoNHArchQuickies(),DoArchQuickies(),DoHArchQck();
	if(active){
		PrintWindow();
		DisableItem(EditMenu,4);/*copy*/
		DisableItem(EditMenu,5);/*paste*/

		if(OldMac){
			SkelMenu (ArchQuickiesMenu, &DoNHArchQuickies, nil, false, true);
		}
		else{
			SkelMenu (ArchQuickiesMenu, &DoArchQuickies, nil, false, false);
			SkelMenu (ArchQckHMenu, &DoHArchQck, nil, true, true);
	
			SetItemCmd (ArchQuickiesMenu, 1, 0x1B);
			#define	ARCH_HIER_ID	121
			SetItemMark (ArchQuickiesMenu, 1, (char) ARCH_HIER_ID);
		}
		ShowControl(ArchScrollH);
		ShowControl(ArchScrollV);
	}
	else{
		EnableItem(EditMenu,4);/*copy*/
		EnableItem(EditMenu,5);/*paste*/
		SkelRmveMenu (ArchQuickiesMenu);
		HideControl(ArchScrollH);
		HideControl(ArchScrollV);
	}
	DrawGrowIcon((WindowPtr)ArchWind);/*erases it if it is not active*/
}

ArchWindInit ()
{
	Rect	windRect,r2;
	int		h,v,s;
	extern	DoWClose(),DoWClobber();
	short	n;
	int		PaletteLeft,PaletteRight,PaletteTop,PaletteBottom;
	int		GetOK;
	int		x,y;

	GetOK=GetLOC(LOC,&x,&y);

	thePicture = GetPicture(PALETTE_PICT);
	HLock(thePicture);
	PaletteLeft=(**thePicture).picFrame.left;
	PaletteRight=(**thePicture).picFrame.right-PaletteLeft;
	PaletteTop=(**thePicture).picFrame.top;
	PaletteBottom=(**thePicture).picFrame.bottom-PaletteTop;
	HUnlock(thePicture);

	thePicture = GetPicture(ARCHPICT);
	HLock(thePicture);
	PatchPictRect=(**thePicture).picFrame;
	HUnlock(thePicture);
	UpdateRect=ArchWind->portRect;
	UpdateRect.right-=AREA_R;
	UpdateRect.bottom-=AREA_B;
	if(!GetOK){/*resource DNE*/
		/*keep window no larger than picture*/
		if((h=right)>(PaletteRight+PatchPictRect.right+AREA_R))
			h=(PaletteRight+PatchPictRect.right+AREA_R);
		if((v=bottom-70)>(40+PatchPictRect.bottom+AREA_B))
			v=(40+PatchPictRect.bottom+AREA_B);
		SetRect (&windRect, PaletteRight, top+40, h,v);/*default*/
	}
	else{
		if((h=right)>(x+PatchPictRect.right+AREA_R))
			h=(x+PatchPictRect.right+AREA_R);
		if((v=bottom-70)>(y+PatchPictRect.bottom+AREA_B))
			v=(y+PatchPictRect.bottom+AREA_B);
		SetRect (&windRect, x, y,h, v);/*stored location*/
	}
	ArchWind = NewWindow (nil, &windRect, "\pPatch Architecture", true,
				 documentProc, -1L, false, nil);
	(void) SkelWindow (ArchWind,
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				DoWUpdate,	/* updates */
				DoWActivate,		/* activate/deactivate events */
				DoWClose,	/* close window, remove from menu */
				DoWClobber,	/* dispose of window */
				Idle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */

	SetRect(&r2,ArchWind->portRect.left,ArchWind->portRect.bottom-AREA_B,
				ArchWind->portRect.right-AREA_R,ArchWind->portRect.bottom);
	ArchScrollH = NewControl (ArchWind, &r2, "\p", true, 0, 0,
								 Hdiff,scrollBarProc, HORIZ);
	
	SetRect(&r2,ArchWind->portRect.right-AREA_R,ArchWind->portRect.top,
				ArchWind->portRect.right,ArchWind->portRect.bottom-AREA_B);
	ArchScrollV = NewControl (ArchWind, &r2, "\p", true, 0, 0,
								 Vdiff,scrollBarProc, VERT);
	SetArchWindCntlValues();

	WaitCursor();
	Define_ArchRgn();
	Define_WaveRgn();
	Init_Switches();
	Read_Volumes();
	InitCursor();
	PaletteWindInit();/*make the KBD split selector palette*/
	SelectWindow(ArchWind);
}


Define_ArchRgn()
{
	Rect	DragRect;
	
	ArchRgn[KEY1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,16,76,77,103);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[KEY1_RGN]);
	
	ArchRgn[TRANS1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,47,116,75,133);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[TRANS1_RGN]);
	
	ArchRgn[SWA1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,95,103,139,147);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[SWA1_RGN]);

	ArchRgn[LFOFREQ1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,13,157,74,175);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFOFREQ1_RGN]);
	
	ArchRgn[LFODEPTH1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,13,175,74,195);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFODEPTH1_RGN]);

	ArchRgn[SWB1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,95,165,137,210);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[SWB1_RGN]);
	
	ArchRgn[OSCA1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,68,243,82);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[OSCA1_RGN]);

	ArchRgn[WAVEA1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,84,243,110);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[WAVEA1_RGN]);

	ArchRgn[OSCB1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,194,243,208);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[OSCB1_RGN]);

	ArchRgn[WAVEB1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,210,243,236);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[WAVEB1_RGN]);

	ArchRgn[VOLA1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(262,65);
		LineTo(314,93);
		LineTo(262,120);
		LineTo(262,65);
	CloseRgn(ArchRgn[VOLA1_RGN]);

	ArchRgn[VOLB1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(262,190);
		LineTo(313,218);
		LineTo(262,245);
		LineTo(262,190);
	CloseRgn(ArchRgn[VOLB1_RGN]);

	ArchRgn[ALG1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,216,132,309,147);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[ALG1_RGN]);
	
	ArchRgn[REPEAT1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,216,148,309,172);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[REPEAT1_RGN]);
	
	ArchRgn[DCA1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(339,138);
		LineTo(374,155);
		LineTo(339,173);
		LineTo(339,138);
	CloseRgn(ArchRgn[DCA1_RGN]);

	ArchRgn[DCAENV1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,341,198,394,233);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[DCAENV1_RGN]);

	ArchRgn[VOL1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(394,130);
		LineTo(430,155);
		LineTo(394,183);
		LineTo(394,130);
	CloseRgn(ArchRgn[VOL1_RGN]);

	ArchRgn[PCHVOL1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(501,262);
		LineTo(539,289);
		LineTo(502,317);
		LineTo(501,262);
	CloseRgn(ArchRgn[PCHVOL1_RGN]);

	ArchRgn[KEY2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,16,336,77,362);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[KEY2_RGN]);

	ArchRgn[TRANS2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,47,377,74,392);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[TRANS2_RGN]);

	ArchRgn[SWA2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,95,363,138,407);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[SWA2_RGN]);

	ArchRgn[LFOFREQ2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,13,418,74,436);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFOFREQ2_RGN]);

	ArchRgn[LFODEPTH2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,13,436,74,456);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFODEPTH2_RGN]);

	ArchRgn[SWB2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,95,426,137,468);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[SWB2_RGN]);

	ArchRgn[OSCA2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,328,243,342);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[OSCA2_RGN]);

	ArchRgn[WAVEA2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,344,243,370);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[WAVEA2_RGN]);

	ArchRgn[OSCB2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,454,243,468);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[OSCB2_RGN]);

	ArchRgn[WAVEB2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,175,470,243,496);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[WAVEB2_RGN]);

	ArchRgn[VOLA2_RGN] = NewRgn();
	OpenRgn();
		MoveTo(263,326);
		LineTo(313,353);
		LineTo(263,379);
		LineTo(263,326);
	CloseRgn(ArchRgn[VOLA2_RGN]);

	ArchRgn[VOLB2_RGN] = NewRgn();
	OpenRgn();
		MoveTo(263,452);
		LineTo(312,478);
		LineTo(263,505);
		LineTo(263,452);
	CloseRgn(ArchRgn[VOLB2_RGN]);

	ArchRgn[ALG2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,217,393,310,407);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[ALG2_RGN]);

	ArchRgn[REPEAT2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,217,408,310,432);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[REPEAT2_RGN]);

	ArchRgn[DCA2_RGN] = NewRgn();
	OpenRgn();
		MoveTo(340,399);
		LineTo(373,416);
		LineTo(340,433);
		LineTo(340,399);
	CloseRgn(ArchRgn[DCA2_RGN]);

	ArchRgn[DCAENV2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,341,458,394,493);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[DCAENV2_RGN]);

	ArchRgn[VOL2_RGN] = NewRgn();
	OpenRgn();
		MoveTo(394,390);
		LineTo(428,417);
		LineTo(394,441);
		LineTo(394,390);
	CloseRgn(ArchRgn[VOL2_RGN]);

	ArchRgn[FILTER_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,463,325,517,361);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[FILTER_RGN]);

	ArchRgn[VCF1_RGN] = NewRgn();
	OpenRgn();
		MoveTo(455,270);
		LineTo(483,288);
		LineTo(455,306);
		LineTo(455,270);
	CloseRgn(ArchRgn[VCF1_RGN]);
	
	ArchRgn[VCFENV_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,466,390,519,425);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[VCFENV_RGN]);

	ArchRgn[LFOWAVE1_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,15,196,76,212);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFOWAVE1_RGN]);

	ArchRgn[LFOWAVE2_RGN] = NewRgn();
	OpenRgn();
		SetRect(&DragRect,15,457,76,473);
		FrameRect(&DragRect);
	CloseRgn(ArchRgn[LFOWAVE2_RGN]);
}

Check_ArchRgn(pt)
Point	pt;
{
	int			n;
	PicHandle	thePicture;
	Integer		theMask;
	short		item_hit;
	DialogPtr	theDialog;
	int			WhichEnv;/*0=DCA Osc1,1=DCA Osc2,2=VCF*/
	int			WhichWave;/*Osc1 a&b,Osc2 a&b*/
	int			WhichVol;/*0=VolAOsc1,1=VolBOsc1,2=VolAOsc2,
						3=VolBOsc2,4=Vol1,5=Vol2,6=PCHvol*/
	int			WhichOsc,WhichAlg;
	int			WhichLFO;/* 0 = LFO freq Pair 1, 1 = LFO Depth Pair 1
							 2 = LFO freq Pair 2, 3 = LFO Depth Pair 2*/
	int			x,y;
	extern		GrafPtr		PaletteWind;
	extern		Boolean		PaletteWindIsVisible;
	
	pt.h+=Archoffseth;
	pt.v+=Archoffsetv;
	for(n=1;n<=MAXARCH_RGNS;n++){
		if(PtInRgn(pt,ArchRgn[n])){
			RegionHit=n;
			switch(n){
				case	KEY1_RGN:
				case	KEY2_RGN:
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=MakeSplitDlg(x,y);
					break;
				case	WAVEA1_RGN:
					WhichWave=0;
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=ChooseWaveForm(WhichWave,x,y);
				break;
				case	WAVEB1_RGN:
					WhichWave=1;
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=ChooseWaveForm(WhichWave,x,y);
				break;
				case	WAVEA2_RGN:
					WhichWave=2;
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=ChooseWaveForm(WhichWave,x,y);
				break;
				case	WAVEB2_RGN:
					WhichWave=3;
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=ChooseWaveForm(WhichWave,x,y);
				break;
				
				case	DCAENV1_RGN:
					WhichEnv=0;
					x=PaletteWind->portRect.right;
					y=40;
					theDialog=EditEnvelope(WhichEnv,x,y);
				break;
				case	DCAENV2_RGN:
					WhichEnv=1;
					x=PaletteWind->portRect.right;
					y=40;
					theDialog=EditEnvelope(WhichEnv,x,y);
				break;
				case	VCFENV_RGN:
					WhichEnv=2;
					x=PaletteWind->portRect.right;
					y=40;
					theDialog=EditEnvelope(WhichEnv,x,y);
				break;

				case	VOLA1_RGN:
					DoModalVol(WhichVol=0,pt);
				break;
				case	VOLB1_RGN:
					DoModalVol(WhichVol=1,pt);
				break;
				case	VOLA2_RGN:
					DoModalVol(WhichVol=2,pt);
				break;
				case	VOLB2_RGN:
					DoModalVol(WhichVol=3,pt);
				break;
				case	VOL1_RGN:
					DoModalVol(WhichVol=4,pt);
				break;
				case	VOL2_RGN:
					DoModalVol(WhichVol=5,pt);
				break;
				case	PCHVOL1_RGN:
					DoModalVol(WhichVol=6,pt);
				break;
				case	OSCA1_RGN:
					WhichOsc=0;
					theDialog=MakeTuner(WhichOsc,pt.h-Archoffseth,pt.v-Archoffsetv);
				break;
				case	OSCB1_RGN:
					WhichOsc=1;
					theDialog=MakeTuner(WhichOsc,pt.h-Archoffseth,pt.v-Archoffsetv);
				break;
				case	OSCA2_RGN:
					WhichOsc=2;
					theDialog=MakeTuner(WhichOsc,pt.h-Archoffseth,pt.v-Archoffsetv);
				break;
				case	OSCB2_RGN:
					WhichOsc=3;
					theDialog=MakeTuner(WhichOsc,pt.h-Archoffseth,pt.v-Archoffsetv);
				break;
				case	REPEAT1_RGN:
				case	ALG1_RGN:
					WhichAlg=0;/*Osc Pair #1*/
					AlgSelectWindInit (WhichAlg);
				break;
				case	REPEAT2_RGN:
				case	ALG2_RGN:
					WhichAlg=1;/*Osc Pair #2*/
					AlgSelectWindInit (WhichAlg);
				break;
				case	SWA1_RGN:
					Switch[0]=NextGrayCode(Switch[0]);
					SetOscPair(1);
					WriteParameter(79,Switch[0]);
					DrawSwitches(Switch[0],0);
				break;
				case	SWB1_RGN:
					Switch[1]=NextGrayCode(Switch[1]);
					SetOscPair(1);
					WriteParameter(78,Switch[1]);
					DrawSwitches(Switch[1],1);
				break;
				case	SWA2_RGN:
					Switch[2]=NextGrayCode(Switch[2]);
					SetOscPair(2);
					WriteParameter(79,Switch[2]);
					DrawSwitches(Switch[2],2);
				break;
				case	SWB2_RGN:
					Switch[3]=NextGrayCode(Switch[3]);
					SetOscPair(2);
					WriteParameter(78,Switch[3]);
					DrawSwitches(Switch[3],3);
				break;
				case	LFOWAVE1_RGN:
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=DefineLFOWaveForm(x,y);
				break;
				case	LFOWAVE2_RGN:
					if(PaletteWindIsVisible) x=PaletteWind->portRect.right;
					else	x=left;
					y=40;
					theDialog=DefineLFOWaveForm(x,y);
				break;
				case	LFOFREQ1_RGN:
					DoModalLFO(0,pt);
				break;
				case	LFODEPTH1_RGN:
					DoModalLFO(1,pt);
				break;
				case	LFOFREQ2_RGN:
					DoModalLFO(2,pt);
				break;
				case	LFODEPTH2_RGN:
					DoModalLFO(3,pt);
				break;
				case	TRANS1_RGN:
					DoModalTranspose(0,pt);
				break;
				case	TRANS2_RGN:
					DoModalTranspose(1,pt);
				break;
				case	FILTER_RGN:
					x=PaletteWind->portRect.right;
					y=40;
					EditFilters(x,y);
				break;	
				case	DCA2_RGN:
				case	DCA1_RGN:

				case	VCF1_RGN:
					OffsetRgn(ArchRgn[n],-Archoffseth,-Archoffsetv);
					InvertRgn(ArchRgn[n]);
					OffsetRgn(ArchRgn[n],Archoffseth,Archoffsetv);
				break;
				default:
					OffsetRgn(ArchRgn[n],-Archoffseth,-Archoffsetv);
					InvertRgn(ArchRgn[n]);
					OffsetRgn(ArchRgn[n],Archoffseth,Archoffsetv);
				break;
			}
		}
	}
}


UpdateSwitches()
{
	int			n;
	for(n=0;n<=3;++n){
		DrawSwitches(Switch[n],n);
	}
}
Init_Switches()
{
	int			n,l,t,r,b;
	Rect		R;
	
	thePicture = GetPicture(ARCHPICT);
	HLock(thePicture);
	l=(**thePicture).picFrame.left;
	HUnlock(thePicture);
	SetPt(&SwFrom[0],92,100);
	SetPt(&SwFrom[1],92,SwFrom[0].v+63);
	SetPt(&SwFrom[2],92,SwFrom[0].v+261);
	SetPt(&SwFrom[3],92,SwFrom[1].v+261);

	for(n=0;n<=3;++n){
		thePicture = GetPicture(500+n);/*both off*/
		HLock(thePicture);
		R=(**thePicture).picFrame;
		SetRect(&SwRect[n],0,0,R.right-R.left,R.bottom-R.top);
		HUnlock(thePicture);
	}
	SetOscPair(1);
	if(PARM_NOT_NULL(79)) Switch[0]=ParmData[0];
	if(PARM_NOT_NULL(78)) Switch[1]=ParmData[0];
	SetOscPair(2);
	if(PARM_NOT_NULL(79)) Switch[2]=ParmData[0];
	if(PARM_NOT_NULL(78)) Switch[3]=ParmData[0];
}
DrawSwitches(SwitchValue,WhichSwitch)
int	SwitchValue,WhichSwitch;
{
	Rect	UpdateRect,tempRect;
	GrafPtr	ArchPort;
	
	GetPort(&ArchPort);
	UpdateRect=ArchPort->portRect;
	UpdateRect.right-=AREA_R;
	UpdateRect.bottom-=AREA_B;
	ClipRect(&UpdateRect);

	tempRect=SwRect[WhichSwitch];
	OffsetRect(&tempRect,SwFrom[WhichSwitch].h-Archoffseth,
							SwFrom[WhichSwitch].v-Archoffsetv);
	DisplaythePict(500+SwitchValue,tempRect);
	ClipRect(&ArchPort->portRect);
}
NextGrayCode(num)
int	num;
{
	switch(num){
		case	0:	return	1;
		case	1:	return	3;
		case	2:	return	0;
		case	3:	return	2;
	}
}

void DoHArchQck(item)
Integer	item;
{
	extern	int	Volume[7];
	switch (item) {			
		case 1: /*Isolate Pair 1 Osc A*/
			SetOscPair(1);
			WriteParameter(80,Volume[0]);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,0);
			SysBeep(1);
		break;
		case	2:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,Volume[1]);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,0);
		break;
		case	3:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,Volume[2]);
			WriteParameter(81,0);
		break;
		case	4:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,Volume[3]);
		break;
		default:
		break;
	}
}
void DoNHArchQuickies (item)/*Non-Hierarchial Version*/
Integer	item;
{
	extern	int	Volume[7];
	switch (item) {			
		case 1: /*Isolate Pair 1 Osc A*/
			SetOscPair(1);
			WriteParameter(80,Volume[0]);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,0);
		break;
		case	2:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,Volume[1]);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,0);
		break;
		case	3:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,Volume[2]);
			WriteParameter(81,0);
		break;
		case	4:
			SetOscPair(1);
			WriteParameter(80,0);
			WriteParameter(81,0);
			SetOscPair(2);
			WriteParameter(80,0);
			WriteParameter(81,Volume[3]);
		break;
		case	5:/*Restore All*/
			SetOscPair(1);
			WriteParameter(80,Volume[0]);
			WriteParameter(81,Volume[1]);
			SetOscPair(2);
			WriteParameter(80,Volume[2]);
			WriteParameter(81,Volume[3]);
		break;
		default:
		break;
	}
}
void DoArchQuickies (item)
Integer	item;
{
	extern	int	Volume[7];
	switch (item) {			
		case	2:/*Restore All*/
			SetOscPair(1);
			WriteParameter(80,Volume[0]);
			WriteParameter(81,Volume[1]);
			SetOscPair(2);
			WriteParameter(80,Volume[2]);
			WriteParameter(81,Volume[3]);
		break;
		default:
		break;
	}
}

Read_Volumes()
{
	SetOscPair(1);
	if(PARM_NOT_NULL(80)) Volume[0]=ParmData[0];
	if(PARM_NOT_NULL(81)) Volume[1]=ParmData[0];
	SetOscPair(2);
	if(PARM_NOT_NULL(80)) Volume[2]=ParmData[0];
	if(PARM_NOT_NULL(81)) Volume[3]=ParmData[0];
	if(PARM_NOT_NULL(82)) Volume[4]=ParmData[0];
	SetOscPair(1);
	if(PARM_NOT_NULL(82)) Volume[5]=ParmData[0];
	if(PARM_NOT_NULL(98)) Volume[6]=ParmData[0];
}
SetArchWindCntlValues()
{
	Vdiff=(PatchPictRect.bottom-PatchPictRect.top)-
		(ArchWind->portRect.bottom-ArchWind->portRect.top-AREA_B);
	if(Vdiff<0)	Vdiff=0;
	Hdiff=(PatchPictRect.right-PatchPictRect.left)-
		(ArchWind->portRect.right-ArchWind->portRect.left-AREA_R);
	if(Hdiff<0)	Hdiff=0;
	Archoffseth=0;
	Archoffsetv=0;
	SetCtlMax(ArchScrollV,Vdiff);
	SetCtlValue(ArchScrollV, 0);
	SetCtlMax(ArchScrollH,Hdiff);
	SetCtlValue(ArchScrollH, 0);
	hSmallSize=(int)((float)Hdiff/SMLSTEP_H);
	vSmallSize=(int)((float)Vdiff/SMLSTEP_V);
}