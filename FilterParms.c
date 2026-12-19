/*Filter Parameters routines*/
/*FilterParms.c by Barry Kirsch 4/6/90*/
#include"SP.h"
#include<math.h>
#define	LOC						1020
#define	STEP					5
#define	VERT					1
#define	HOR						2
#define	FILTERS_ED_DIALOG		153
#define	OK_ITEM					1
#define	CANCEL_ITEM				2
#define	REVERT_ITEM				3
#define	FILTERS_USR_ITEM		4
#define	CF_ED_ITEM				5	/*Center Freq ed item*/
#define	Q_ED_ITEM				6	/*Resonace ed item*/
#define	FILT_TRK_ED_ITEM		11	/*Filter Keyboard Track ed item*/
#define	MAX_FILT_FREQ_ED_ITEM	12	/*Max Filter Frequency ed item*/
#define	NEW_DATA				1
#define	OLD_DATA				2
/*------------Filters Globals----------*/
pascal 	void 		DrawFilters ();
		DialogPtr	FiltersDlg;
		DialogPtr	EditFilters();
		int			Q,CF;/*Filter Resonance, Center Frequency*/
		int			FiltKbdTrack,MaxFiltFreq;
		Rect		Q_Rect,GraphRect;
		int			Qy=0,Qx=0;
		int			CopyQ,CopyCF,CopyMaxFiltFreq,CopyFiltKbdTrack;
		int			OrigQ,OrigCF,OrigMaxFiltFreq,OrigFiltKbdTrack;
		int			TempQ,TempCF,TempMaxFiltFreq,TempFiltKbdTrack;
		int			GraphWidth;
		RgnHandle	MaxFiltFreqRgn,tempMaxFiltFreqRgn;
		RgnHandle	FiltTrackRgn,tempFiltTrackRgn;
		int			FilterFunction[500];
/*------------External Variables----------*/
extern	int			*ReadParameter();
extern	int			*ParmData;
extern	int			ConnectStatus;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	GrafPtr 	NewOffPort ();
extern	Boolean		IsDefiningRgn,IsFirstPoint;
extern	int			Patch[6];
extern	int			WhichSplit;
extern	int			SendOnlyOnOK;

/*static	int		usrtop,usrleft,usrright,usrbottom;*/

static	Close ()
{
GrafPtr		thePort;

	GetPort(&thePort);
	SkelRmveWind ((WindowPtr) thePort);
}


static	Clobber ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	FiltersDlg=nil;
	DisposDialog (theDialog);
}

static	FiltersEvent (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt,newPt;
	char		str[255];
	int			theNum;
	short		type;
	Rect		box;
	Handle		itemHandle;
	int			itemType;
	Rect		itemRect;
	GrafPtr		myOffPort;
	Rect		OffRect;
/*---------------*/
	GetPort (&thePort);
	GetDItem(FiltersDlg, FILTERS_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
	switch (item)
	{
		case OK_ITEM:
			/*get which wave was selected*/
			SkelRmveDlog(thePort);
		break;
		case 2:/*Cancel item*/
			/*Store current values in case CANCEL is pressed*/
			SendFiltersParmsToMirage();
			SkelRmveDlog(thePort);
		break;
		case 3:/*Revert item*/
			TempQ=Q;
			TempCF=CF;
			TempFiltKbdTrack=FiltKbdTrack;
			TempMaxFiltFreq=MaxFiltFreq;

			Q=OrigQ;
			CF=OrigCF;
			FiltKbdTrack=OrigFiltKbdTrack;
			MaxFiltFreq=OrigMaxFiltFreq;

			OrigQ=TempQ;
			OrigCF=TempCF;
			OrigFiltKbdTrack=TempFiltKbdTrack;
			OrigMaxFiltFreq=TempMaxFiltFreq;

			SendFiltersParmsToMirage();
			/*Now Update screen USER ITEM and edit Items*/
			RestoreFilterEditItems();
			UpdateFilters(NEW_DATA);
		break;
		case	Q_ED_ITEM:/*Resonace ed item*/
		case	CF_ED_ITEM:/*Center Freq ed item*/
		case	FILT_TRK_ED_ITEM:
		case	MAX_FILT_FREQ_ED_ITEM:
			GetDText (thePort, item, str);
			PtoCstr(str);
			theNum=StringToNums(str);
			CtoPstr(str);
			if(item==CF_ED_ITEM){
				if((theNum>=0)&&(theNum<=99)){
					CF=theNum;
					if(!SendOnlyOnOK){
						WriteParameter(85,CF);
					}
				UpdateFilters(NEW_DATA);
				}/*if in range*/
			}/*end if=CF_ED_ITEM*/
			else if(item==Q_ED_ITEM){
				if((theNum>=0)&&(theNum<=63)){
					Q=theNum;
					if(!SendOnlyOnOK){
						WriteParameter(86,Q);
					}
					UpdateFilters(NEW_DATA);
				}/*if in range*/
			}/*end if=Q_ED_ITEM*/
			else if(item==FILT_TRK_ED_ITEM){
				if((theNum>=0)&&(theNum<=63)){
					FiltKbdTrack=theNum;
					/*DBG"in editem FiltKbdTrack=%d\n",FiltKbdTrack);*/
					if(!SendOnlyOnOK){
						WriteParameter(87,FiltKbdTrack);
					}
					UpdateFilters(OLD_DATA);
				}/*if in range*/
			}/*end if=FILT_TRK_ED_ITEM*/
			else if(item==MAX_FILT_FREQ_ED_ITEM){
				if((theNum>=0)&&(theNum<=99)){
					MaxFiltFreq=theNum;
					/*DBG"in editem MaxFiltFreq=%d\n",MaxFiltFreq);*/
					if(!SendOnlyOnOK){
						WriteParameter(88,MaxFiltFreq);
					}
					UpdateFilters(OLD_DATA);
				}/*if in range*/
			}/*end if=MAX_FILT_FREQ_ED_ITEM*/
		break;
		case	FILTERS_USR_ITEM:
			GetMouse(&pt);
			if(IsDefiningRgn){
				MakeRgn(pt,0,0);
			}	
			else{
				if(PtInRect(pt,&Q_Rect)){
				while(StillDown()){
					GetMouse(&newPt);
					if(newPt.v!=pt.v){
						Q=(GraphRect.bottom-pt.v)*
							63/(GraphRect.bottom-GraphRect.top);
						PutInRange(&Q,0,63);
						
						sprintf(str,"%d",Q);
						CtoPstr(str);
						SetDText (FiltersDlg, Q_ED_ITEM, str);
						PtoCstr(str);
					}
					if(newPt.h!=pt.h){
						CF=(int)(99*(((float)newPt.h-(float)GraphRect.left)/
							((float)GraphRect.right-(float)GraphRect.left)));
						PutInRange(&CF,0,99);
						
						sprintf(str,"%d",CF);
						CtoPstr(str);
						SetDText (FiltersDlg, CF_ED_ITEM, str);
						PtoCstr(str);
					}/*end if moved horizontal*/
					if((newPt.v!=pt.v)||(newPt.h!=pt.h)){
						pt.h=newPt.h;
						pt.v=newPt.v;
						UpdateFilters(OLD_DATA);
					}
				}/*end while*/
				UpdateFilters(NEW_DATA);
			}/*end if in Q_Rect*/
			else if(PtInRgn(pt,tempMaxFiltFreqRgn)){
				while(StillDown()){
					GetMouse(&newPt);
					if(newPt.h!=pt.h){
						MaxFiltFreq=(int)(99*(((float)newPt.h-(float)GraphRect.left)/
							((float)GraphRect.right-(float)GraphRect.left)));
						PutInRange(&MaxFiltFreq,0,99);
						sprintf(str,"%d",MaxFiltFreq);
						CtoPstr(str);
						SetDText (FiltersDlg, MAX_FILT_FREQ_ED_ITEM, str);
						PtoCstr(str);
						UpdateFilters(OLD_DATA);
					}/*end if moved horizontal*/
					if(newPt.h!=pt.h){
						pt.h=newPt.h;
					}
				}/*end while*/				
			}/*end if in tempMaxFiltFreqRgn*/
			else if(PtInRgn(pt,tempFiltTrackRgn)){
				while(StillDown()){
					GetMouse(&newPt);
					if(newPt.v!=pt.v){
						FiltKbdTrack=63-(int)(63*(((float)newPt.v-(float)GraphRect.top)/
							((float)GraphRect.bottom-(float)GraphRect.top)));
						PutInRange(&FiltKbdTrack,0,63);
						sprintf(str,"%d",FiltKbdTrack);
						CtoPstr(str);
						SetDText (FiltersDlg, FILT_TRK_ED_ITEM, str);
						PtoCstr(str);
						UpdateFilters(OLD_DATA);
					}/*end if moved horizontal*/
					if(newPt.v!=pt.v){
						pt.v=newPt.v;
					}
				}/*end while*/				
			}/*end if in tempFiltTrackRgn*/
			SendFiltersParmsToMirage();
		}/*end else not defining region*/
		break;
		default:
		break;
	}/*end sw item hit*/
}

pascal void DrawFilters (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateFilters(OLD_DATA);
}

UpdateFilters(New_Old)
int	New_Old;/*True Redraw Everything, False, just draw line*/
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect,OffRect;
	GrafPtr	thePort,myOffPort;
	Point	MaxFiltPt,FiltTrackPt;
	
	GetPort(&thePort);
	GetDItem(FiltersDlg, FILTERS_USR_ITEM, &itemType,&itemHandle,&itemRect);			

	OffRect.left=0;
	OffRect.top=0;
	OffRect.right=itemRect.right-itemRect.left;
	OffRect.bottom=itemRect.bottom-itemRect.top;
	
	myOffPort = NewOffPort (OffRect);
	SetPort(myOffPort);/*draw to offscreen*/
		EraseRect(&OffRect);
		FrameRect(&OffRect);
	/*MoveTo(GraphRect.left,GraphRect.bottom);*/

	FrameRect(&GraphRect);
	MaxFiltPt.h=(int)((float)MaxFiltFreq*(GraphRect.right-GraphRect.left)/99.0);
	CopyRgn (MaxFiltFreqRgn,tempMaxFiltFreqRgn);/*restore back to original*/
	OffsetRgn(tempMaxFiltFreqRgn,MaxFiltPt.h,0);/*Then shift it*/
	PaintRgn(tempMaxFiltFreqRgn);

	FiltTrackPt.v=(int)((float)FiltKbdTrack*(GraphRect.bottom-GraphRect.top)/63.0);
	CopyRgn (FiltTrackRgn,tempFiltTrackRgn);/*restore back to original*/
	OffsetRgn(tempFiltTrackRgn,0,-FiltTrackPt.v);/*Then shift it*/
	PaintRgn(tempFiltTrackRgn);

	DrawTicks();
	Qy=GraphRect.bottom-Q*(GraphRect.bottom-GraphRect.top)/63;
	Qx=(int)((float)CF*(GraphRect.right-GraphRect.left)/99.0)+GraphRect.left;
	MoveTo(Qx,GraphRect.bottom);
	LineTo(Qx,GraphRect.top);
	SetRect(&Q_Rect,Qx-3,Qy-3,Qx+3,Qy+3);
	PaintRect(&Q_Rect);
	DrawLPF(Q,CF,itemRect,New_Old);
	SetPort(thePort);
	/*copy from offscreen to theDialog port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&OffRect,&itemRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}

GetFiltersInfo()
{
	/*get the Filters values from the Mirage*/
	if(PARM_NOT_NULL(85)) CF=ParmData[0];
	if(PARM_NOT_NULL(86)) Q=ParmData[0];
	if(PARM_NOT_NULL(87)) FiltKbdTrack=ParmData[0];
	if(PARM_NOT_NULL(88)) MaxFiltFreq=ParmData[0];
	/*Store current values in case CANCEL is pressed*/
	OrigQ=Q;
	OrigCF=CF;
	OrigFiltKbdTrack=FiltKbdTrack;
	OrigMaxFiltFreq=MaxFiltFreq;
}

DialogPtr EditFilters(x,y)
int	x,y;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];
	int		l,t,r,b;
	
	if(FiltersDlg==nil){/*only create if it doesn't exist*/
	
		SetDAFont(geneva);	
		FiltersDlg = GetNewDialog (FILTERS_ED_DIALOG, nil, -1L);
		SetDAFont(systemFont);	
		
		SetDProc (FiltersDlg, FILTERS_USR_ITEM, DrawFilters);
		GetDItem(FiltersDlg, FILTERS_USR_ITEM, &itemType,&itemHandle,&itemRect);
		l=itemRect.left;	t=itemRect.top;
		r=itemRect.right;	b=itemRect.bottom;
		GraphWidth=(r-l)-100;
		SetRect(&GraphRect,l+((r-l)-GraphWidth)/2,t+10,
			r-((r-l)-GraphWidth)/2,b-40);

		tempMaxFiltFreqRgn=NewRgn();
		tempFiltTrackRgn=NewRgn();
		MaxFiltFreqRgn=NewRgn();
		OpenRgn();
			MoveTo(GraphRect.left-5,b);/*bot left*/
			LineTo(GraphRect.left,b-10);/*top*/
			LineTo(GraphRect.left+5,b);/*bot right*/
			LineTo(GraphRect.left-5,b);/*bot left*/
		CloseRgn(MaxFiltFreqRgn);
		CopyRgn (MaxFiltFreqRgn,tempMaxFiltFreqRgn);
		
		FiltTrackRgn=NewRgn();
		OpenRgn();
			MoveTo(l,GraphRect.bottom-5);/*top left*/
			LineTo(l+10,GraphRect.bottom);/*right point*/
			LineTo(l,GraphRect.bottom+5);/*bot left*/
			LineTo(l,GraphRect.bottom-5);/*top left*/
		CloseRgn(FiltTrackRgn);
		CopyRgn (FiltTrackRgn,tempFiltTrackRgn);

		if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
			if(PARM_NOT_NULL((2*WhichSplit)+1))
				Patch[WhichSplit]=ParmData[0];
			WriteParameter(54,Patch[WhichSplit]);
			GetFiltersInfo();/*read from mirage, current parms*/
		}
		sprintf(theStr,"%d",CF);
		CtoPstr(theStr);
		SetDText (FiltersDlg, CF_ED_ITEM, theStr);
		PtoCstr(theStr);
		SelIText(FiltersDlg,CF_ED_ITEM,0,100);
		
		sprintf(theStr,"%d",Q);
		CtoPstr(theStr);
		SetDText (FiltersDlg, Q_ED_ITEM, theStr);
		PtoCstr(theStr);

		sprintf(theStr,"%d",FiltKbdTrack);
		CtoPstr(theStr);
		SetDText (FiltersDlg, FILT_TRK_ED_ITEM, theStr);
		PtoCstr(theStr);
		
				
		sprintf(theStr,"%d",MaxFiltFreq);
		CtoPstr(theStr);
		SetDText (FiltersDlg, MAX_FILT_FREQ_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		SetWTitle(FiltersDlg,"\pFilter Parameters");
		(void) SkelDialog (FiltersDlg, FiltersEvent, Close, Clobber);
		
		MoveWindowToLOC (FiltersDlg, x, y, false,LOC);
		ShowWindow(FiltersDlg);/*make it visible*/
		UpdateFilters(NEW_DATA);
		return (FiltersDlg);
	}/*if dlog DNE*/
	else{/*already exists*/
		SelectWindow(FiltersDlg);
	}
}

RestoreFilterEditItems()
{
	char	str[255];
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
/*---------------*/
	GetDItem(FiltersDlg, FILTERS_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
	sprintf(str,"%d",Q);
	CtoPstr(str);
	SetDText (FiltersDlg, Q_ED_ITEM, str);
	PtoCstr(str);
			
	sprintf(str,"%d",CF);
	CtoPstr(str);
	SetDText (FiltersDlg, CF_ED_ITEM, str);
	PtoCstr(str);
	
	sprintf(str,"%d",FiltKbdTrack);
	CtoPstr(str);
	SetDText (FiltersDlg, FILT_TRK_ED_ITEM, str);
	PtoCstr(str);
			
	sprintf(str,"%d",MaxFiltFreq);
	CtoPstr(str);
	SetDText (FiltersDlg, MAX_FILT_FREQ_ED_ITEM, str);
	PtoCstr(str);
	
	/*Restore UsrItem*/
	InvalRect(&itemRect);
}

CopyFiltersParms()
{
	CopyQ=Q;
	CopyCF=CF;
	CopyMaxFiltFreq=MaxFiltFreq;
	CopyFiltKbdTrack=FiltKbdTrack;
}

PasteFiltersParms()
{
	Q=CopyQ;
	CF=CopyCF;
	MaxFiltFreq=CopyMaxFiltFreq;
	FiltKbdTrack=CopyFiltKbdTrack;
	/*Now Update screen USER ITEM and edit Items*/
	SendFiltersParmsToMirage();
	RestoreFilterEditItems();
}

SendFiltersParmsToMirage()
{
	/*get the Filters values from the Mirage*/
	WriteParameter(85,CF);
	WriteParameter(86,Q);
	WriteParameter(87,FiltKbdTrack);
	WriteParameter(88,MaxFiltFreq);
}

StuffFiltParms(cf,q,tk,mx)
int	cf,q;/*center freq, resonance*/
{
	CF=cf;
	Q=q;
	FiltKbdTrack=tk;
	MaxFiltFreq=mx;
	/*Now Update screen USER ITEM and edit Items*/
	SendFiltersParmsToMirage();
	RestoreFilterEditItems();
}
DrawLPF(Q,CF,UserRect,New_Old)
int		Q,CF,New_Old;
Rect	UserRect;
{
	int	l,t,r,b,x=0,functionIndex=0;
	double	Shift,w,wn,wp,T,u,M,min,max;
	
		
	l=GraphRect.left;	t=GraphRect.top;
	r=GraphRect.right;	b=GraphRect.bottom;
	
	T=0.1+(float)(63-Q)/157.0;/*T=0.1..0.5*/
	/*DBG"T=%lf\n",T);*/
	x=l;
	MoveTo(x,b);	
	if(New_Old==NEW_DATA){
		WaitCursor();
		for(w=0.0;w<=(float)GraphWidth+50;w+=(float)STEP){
			wp=GraphWidth*(float)CF/99.0;
			wn=wp/sqrt(1-2*T*T);
			u=w/wn;
			/*DBG"w=%lf wp=%lf wn=%lf u=%lf\n",w,wp,wn,u);*/
			M=((b-t)/6.0)*1.0/sqrt(1.0-2*u*u+pow(u,4)+4.0*T*T*u*u)+
					((b-t)/6.0);
			/*M=20*log(M);*/
			/*DBG"%d  M(%lf)=%d\n",x,u,b-(int)M);*/
			LineTo(x,b-(int)M);
			FilterFunction[functionIndex]=(int)M;
			x+=STEP;
			functionIndex+=1;
		}
	InitCursor();
	}/*end if NEW_DATA*/
	else{/*Redraw it for saved data*/
		for(x=l;x<=r+50;x+=STEP){
			LineTo(x,b-FilterFunction[functionIndex]);
			functionIndex+=1;
		}
	}/*end else*/
}

TickMark(str,x,y,V_H)
char str[255];
int		x,y;
{
	TextFont(geneva);
	TextSize(9);
	if(V_H==VERT){
		MoveTo(x,y-5);
		LineTo(x,y+5);	
		MoveToDrawCstr(x-5,y+15,str);
	}
	else{
		MoveTo(x-5,y);
		LineTo(x+5,y);	
		MoveToDrawCstr(x-15,y+3,str);
	}
}	

DrawTicks()
{
	/*Bottom Axis*/
	TickMark("0",(int)(GraphRect.left+0.0*(GraphWidth)/4.0),
											GraphRect.bottom,VERT);
	TickMark("24",(int)(GraphRect.left+1.0*(GraphWidth)/4.0),
											GraphRect.bottom,VERT);
	TickMark("49",(int)(GraphRect.left+2.0*(GraphWidth)/4.0),
											GraphRect.bottom,VERT);
	TickMark("74",(int)(GraphRect.left+3.0*(GraphWidth)/4.0),
											GraphRect.bottom,VERT);
	TickMark("99",(int)(GraphRect.left+4.0*(GraphWidth)/4.0),
											GraphRect.bottom,VERT);
	/*Left Axis*/
	TickMark("0",GraphRect.left,(int)(GraphRect.bottom-0.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("7",GraphRect.left,(int)(GraphRect.bottom-1.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("15",GraphRect.left,(int)(GraphRect.bottom-2.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("23",GraphRect.left,(int)(GraphRect.bottom-3.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("31",GraphRect.left,(int)(GraphRect.bottom-4.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("39",GraphRect.left,(int)(GraphRect.bottom-5.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("47",GraphRect.left,(int)(GraphRect.bottom-6.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
	TickMark("63",GraphRect.left,(int)(GraphRect.bottom-7.0*
					(GraphRect.bottom-GraphRect.top)/7.0),HOR);
}
DoFiltersFilter(theEvent)
EventRecord	*theEvent;
{
	int	evtMods,what,theKey;
	
	evtMods = theEvent->modifiers;/*I did this*/
	what = theEvent->what;
	theKey = theEvent->message & charCodeMask;
	if((what == keyDown || what == autoKey)){
		if((theKey>='0'&&theKey<='9')/*allow numbers*/
			/*||(theKey==0x0d)||(theKey==0x03)*//*return,enter*/
			||(theKey==0x08)||(theKey==0x09)){/*Backspace,tab*/
			return false;
		}
		else{
			SysBeep(1);
			return true;/*don't allow any other keys*/
		}
	}
	return false;/*allow other events*/
}