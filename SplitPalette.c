#include"SP.h"

#define	LOC					1001
#define	SMALLRECTWIDTH		16
#define	SMALLRECTHEIGHT		10
#define	MENUHEIGHT			20
#define	ENV_USR_ITEM		2
#define	PALETTE_PICT		149
#define	MAXSPLITS			6
#define	MAXPROGS			32
#define	MAXPATCHES			48
#define	RENAME_DIALOG		142
#define	EDTEXT_ITEM			3
#define	OK_ITEM				1

extern	FILE			*fp,*fopen();
extern	int			DebugOn;

extern	int	*ReadParameter();
extern	int	*ParmData;
DialogPtr RenamePatch();
extern	int 		left,right,top,bottom;
WindowPtr	PaletteWind;
Boolean		PaletteWindIsVisible;
		Rect		WhichSplitRect[6];
		Rect		WhichPatchRect[48];
		Rect		WhichProgRect[32];
		Rect		PatchNameRect;
extern	int			TopKey[6];
extern	int			WhichSplit;
extern	int			Patch[6];
extern	int			Program;/*SP program 1-32*/
		DialogPtr	RenamePatchDlg=nil;
		char		PatchName[10];


static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	CheckProgPalette(pt);
	CheckPatchPalette(pt);
	CheckSplitPalette(pt);
}

/* DrawPalette draws the graphics of the window */
DrawPalette()
{
	Rect		pictrect;
	PicHandle	thePicture;

	DisplaythePict(PALETTE_PICT,PaletteWind->portRect);
	InvertRect(&WhichSplitRect[WhichSplit]);
	InvertRect(&WhichProgRect[Program-1]);
	InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);
}



static Idle()
{
GrafPtr	TempPort;
	Display_Mouse();
}


static DoWUpdate (resized)
Boolean	resized;
{
GrafPtr	GraphicsPort;

	GetPort(&GraphicsPort);
	EraseRect (&GraphicsPort->portRect);/* repaint w/background pattern */
	DrawPalette();
	RedrawPatchName();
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
	GetPort (&thePort);				/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}

static Clobber ()
{
GrafPtr	thePort;

	GetPort (&thePort);				/* grafport of window to dispose of */
	if(thePort==PaletteWind){
		PaletteWind=nil;
		PaletteWindIsVisible=FALSE;
	}
	else if(thePort==RenamePatchDlg) RenamePatchDlg=nil;
	DisposeWindow ((WindowPtr) thePort);
}
PaletteWindInit ()
{
	WindowPtr	w;
	Rect		windrect, r2;
	Str255		s;
	extern	Rect	screen;
	PicHandle		thePicture;
	extern	int		ConnectStatus;
	int				l,t,r,b,GetOK;
	int			x,y;

	GetOK=GetLOC(LOC,&x,&y);
	thePicture = GetPicture(PALETTE_PICT);
	HLock(thePicture);
	l=(**thePicture).picFrame.left;
	t=(**thePicture).picFrame.top;
	r=(**thePicture).picFrame.right-l;
	b=(**thePicture).picFrame.bottom-t;
	HUnlock(thePicture);
	if( (!GetOK || (x+left+r)>right)||((y+top+20+b)>bottom) ){/*out of window bounds*/
		SetRect (&windrect, left, top+20, left+r,top+20+b);/*default location*/
	}
	else{
		SetRect (&windrect, x, y, x+r,y+b);/*default location*/
	}
	PaletteWind = NewWindow (nil, &windrect, "\pPalette Window", true,
				 altDBoxProc, -1L, true, nil);
	(void) SkelWindow (PaletteWind,
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				DoWUpdate,	/* updates */
				DoWActivate,/* activate/deactivate events */
				Close,	/* close window, remove from menu */
				Clobber,	/* dispose of window */
				Idle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	PaletteWindIsVisible=TRUE;
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		Program=1;/*remember new program*/
		TxMIDIA(0xC0);/*Program change on channel 1*/
		TxMIDIA(0x00);/*Program 1*/
		if(PARM_NOT_NULL((2*WhichSplit)+1))	Patch[WhichSplit]=ParmData[0];
		WriteParameter((WhichSplit*2)+1,Patch[WhichSplit]);
		WriteParameter(54,Patch[WhichSplit]);/*Set Patch Select*/
		RestoreAllDialogs();
	}
	DefinePaletteRects();
}

	
DefinePaletteRects()
{
	int	i;
	Rect	PaletteWindRect;
	
	PaletteWindRect=PaletteWind->portRect;
	SetRect(&PatchNameRect,PaletteWindRect.left+2,PaletteWindRect.top+94,
						PaletteWindRect.right-2,PaletteWindRect.top+102);
	for(i=0;i<MAXPROGS;++i){
		SetRect(&WhichProgRect[i],
				PaletteWindRect.left+2+(i%4)*SMALLRECTWIDTH,
				PaletteWindRect.top+11+(i/4)*SMALLRECTHEIGHT+1,
				PaletteWindRect.left+1+(i%4)*SMALLRECTWIDTH+SMALLRECTWIDTH,
				PaletteWindRect.top+11+(i/4)*SMALLRECTHEIGHT+SMALLRECTHEIGHT);
	}
	for(i=0;i<MAXPATCHES;++i){
		SetRect(&WhichPatchRect[i],
							2+(i%4)*SMALLRECTWIDTH,
							102+(i/4)*SMALLRECTHEIGHT+1,
							1+(i%4)*SMALLRECTWIDTH+SMALLRECTWIDTH,
							102+(i/4)*SMALLRECTHEIGHT+SMALLRECTHEIGHT);
	}
	for(i=0;i<MAXSPLITS;++i){
		SetRect(&WhichSplitRect[i],3+(i*10),235,3+(i*10)+10,248);
	}
}

CheckProgPalette(pt)
Point	pt;
{
	int	i;

	for(i=1;i<=MAXPROGS;++i){
		if(PtInRect(pt,&WhichProgRect[i-1])){
			if(i!=Program){
				InvertRect(&WhichProgRect[i-1]);/*select new split*/
				InvertRect(&WhichProgRect[Program-1]);/*de-select old split*/
				Program=i;/*remember new program*/
				TxMIDIA(0xC0);/*Program change on channel 1*/
				TxMIDIA(Program-1);/*The MIDI program*/
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*de-select old split*/
				if(PARM_NOT_NULL((2*WhichSplit)+1))	Patch[WhichSplit]=ParmData[0];
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*select new patch*/
				Program=i;/*remember new program*/
				WriteParameter((WhichSplit*2)+1,Patch[WhichSplit]);
				WriteParameter(54,Patch[WhichSplit]);/*Set Patch Select*/
				RestoreAllDialogs();
			}
		}
	}
}

CheckPatchPalette(pt)
Point	pt;
{
	int	i;
	
	if(PtInRect(pt,&PatchNameRect)){
		RenamePatch();
	}
	else{
		for(i=1;i<=MAXPATCHES;++i){
			if(PtInRect(pt,&WhichPatchRect[i-1])){
				if(i!=Patch[WhichSplit]){
					InvertRect(&WhichPatchRect[i-1]);/*select new split*/
					InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*de-select old split*/
					Patch[WhichSplit]=i;/*remember new patch*/
					WriteParameter((WhichSplit*2)+1,Patch[WhichSplit]);
					WriteParameter(54,Patch[WhichSplit]);/*Set Patch Select*/
					RestoreAllDialogs();
				}
			}
		}/*end for*/
	}
}
CheckSplitPalette(pt)
Point	pt;
{
	int	i;
	for(i=0;i<MAXSPLITS;++i){
		if(PtInRect(pt,&WhichSplitRect[i])){
			if(i!=WhichSplit){
				InvertRect(&WhichSplitRect[i]);/*select new split*/
				InvertRect(&WhichSplitRect[WhichSplit]);/*de-select old split*/
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*de-select old patch*/
				WhichSplit=i;/*remember new split*/
				
				/*Set Mirage to current program*/
				/*DBG"WhichSplit=%d\n",WhichSplit);*/
				/*What patch is associated with this split*/
				
				if(PARM_NOT_NULL((2*WhichSplit)+1))
					Patch[WhichSplit]=ParmData[0];
				/*if(PARM_NOT_NULL(2*WhichSplit))
					TopKey[WhichSplit]=ParmData[0];*/
				/*Set Mirage to that patch*/
				WriteParameter(54,Patch[WhichSplit]);/*Set Patch Select*/
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*select new patch rect*/
				RestoreAllDialogs();
			}/*end if not already which split selected*/
		}/*end if in a split rect*/
	}/*end for*/
}

RestoreAllDialogs()
{
	GrafPtr	tempPort;
	int	n;
	extern	DialogPtr	EnvDlg[3],SplitDlg,AlgSelectWind[2],FiltersDlg;	
	extern	WindowPtr	ArchWind;
	static	int	FirstTimeRestore=TRUE;
	
	Read_Volumes();
	GetPatchParms(Patch[WhichSplit],PatchName);
	if(PaletteWind!=nil){
		RedrawPatchName();
	}
	if(SplitDlg!=nil){
		GetSplitInfo();
		GetPort(&tempPort);
		SetPort(SplitDlg);
		RestoreSplitItems();
		SetPort(tempPort);
	}/*end if dlog exists*/
	if(ArchWind!=nil){
		if(FirstTimeRestore){
			FirstTimeRestore=FALSE;/*doesn't draw switches this time*/
		}
		else{
			GetPort(&tempPort);
			SetPort(ArchWind);
			Init_Switches();
			UpdateSwitches();
			SetPort(tempPort);
		}
	}/*end if editdlog exists*/
	for(n=0;n<=2;++n){
		if(EnvDlg[n]!=nil){
			GetEnvInfo(n);
			GetPort(&tempPort);
			SetPort(EnvDlg[n]);
			RestoreEditItems(n);
			SetPort(tempPort);
		}/*end if editdlog exists*/
	}
	for(n=0;n<=1;++n){
		if(AlgSelectWind[n]!=nil){
			GetAlgInfo(n);
			GetPort(&tempPort);
			SetPort(AlgSelectWind[n]);
			InvalRect(&(AlgSelectWind[n]->portRect));
			SetPort(tempPort);
		}/*end if editdlog exists*/
	}
	if(FiltersDlg!=nil){
		GetFiltersInfo();
		GetPort(&tempPort);
		SetPort(FiltersDlg);
		RestoreFilterEditItems();
		SetPort(tempPort);
	}/*end if editdlog exists*/
}
DialogPtr RenamePatch()
{
	unsigned short itemHit;
	char		dlogtext[255];
	int		x,y;
	extern	int 	left,right,top,bottom;

	RenamePatchDlg = GetNewDialog (RENAME_DIALOG, nil, -1L);
	sprintf(dlogtext,"%s",PatchName);
	CtoPstr(dlogtext);
	SetDText (RenamePatchDlg, EDTEXT_ITEM, dlogtext);
	PtoCstr(dlogtext);
	SelIText(RenamePatchDlg,EDTEXT_ITEM,0,100);
	x=left+((right-left)-(RenamePatchDlg->portRect.right-
						RenamePatchDlg->portRect.left))/2;
	y=top+((bottom-top)-(RenamePatchDlg->portRect.bottom-
						RenamePatchDlg->portRect.top))/2;
	MoveWindow (RenamePatchDlg, x, y, false);
	ShowWindow(RenamePatchDlg);
	(void) SkelDialog (RenamePatchDlg, nil, nil, Clobber);
	itemHit=0;
	while((itemHit !=1)&&(itemHit !=2)) {
		ModalDialog(0, &itemHit);	
	}
	if(itemHit==1){
		GetDText (RenamePatchDlg, EDTEXT_ITEM, dlogtext);
		PtoCstr(dlogtext);
		PadWithSpaces(dlogtext,8);
		strcpy(PatchName,dlogtext);
		/*DBG"the patch name =%s\n",PatchName);*/
		CtoPstr(dlogtext);
		RedrawPatchName();
		SendPatchParms(Patch[WhichSplit],PatchName);
	}
	SkelRmveDlog(RenamePatchDlg);
}
RedrawPatchName()
{
	GrafPtr	thePort;
	
	GetPort(&thePort);
	SetPort(PaletteWind);
	EraseRect(&PatchNameRect);
	TextFont(geneva);
	TextSize(9);
	TextFace(bold);
	CenterDrawCstr(PatchNameRect,PatchName);
	SetPort(thePort);
}

