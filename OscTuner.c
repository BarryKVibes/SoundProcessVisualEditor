/*OscTuner.c	Barry Kirsch	3/10/90*/
#include"SP.h"
#include"Arch Defines.h"
#define	LOC					1012
#define	TUNER_DIALOG		145
#define	OCT_USR_ITEM		4
#define	OCT_ARROW_USR_ITEM	5
#define	FINE_USR_ITEM		7
#define	FINE_ARROW_USR_ITEM	8
#define	ARROW_PICT			146
#define	NUM_PICT_OFFSET		200
#define	MAXTIMESTHRU		5
#define	SLOWDELAYTICKS		10
#define	FASTDELAYTICKS		5

extern	int			*ReadParameter();
extern	int			*ParmData;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	int			SendOnlyOnOK;
extern	int			WhichSplit;
DialogPtr		TunerDlg[4];
int				Coarse[4],Fine[4];/*tuning parameters*/
int				OldCoarse[4],OldFine[4];/*tuning parameters*/

pascal void PrintOct (dlog, item)
DialogPtr	dlog;
int			item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	Rect	numRect;
	Rect	LnumRect,RnumRect;
	int		WhichOsc;
	
	WhichOsc=WhichOscIsThis();
	GetDItem(TunerDlg[WhichOsc], OCT_USR_ITEM, &itemType,&itemHandle,&itemRect);
	SetRect(&LnumRect,itemRect.left,itemRect.top,
				itemRect.left+9,itemRect.bottom);
	SetRect(&RnumRect,itemRect.right-9,itemRect.top,
				itemRect.right,itemRect.bottom);
	EraseRect(&LnumRect);
	EraseRect(&RnumRect);
	DisplaythePict(NUM_PICT_OFFSET+Coarse[WhichOsc]/10,LnumRect);
	DisplaythePict(NUM_PICT_OFFSET+Coarse[WhichOsc]%10,RnumRect);
}

pascal void PrintFine (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	Rect	LnumRect,RnumRect;
	int		WhichOsc;
	
	WhichOsc=WhichOscIsThis();
	GetDItem(TunerDlg[WhichOsc], FINE_USR_ITEM, &itemType,&itemHandle,&itemRect);
	SetRect(&LnumRect,itemRect.left,itemRect.top,
				itemRect.left+9,itemRect.bottom);
	SetRect(&RnumRect,itemRect.right-9,itemRect.top,
				itemRect.right,itemRect.bottom);
	EraseRect(&LnumRect);
	EraseRect(&RnumRect);
	DisplaythePict(NUM_PICT_OFFSET+((Fine[WhichOsc]&0xF0)>>4),LnumRect);
	DisplaythePict(NUM_PICT_OFFSET+(Fine[WhichOsc]&0x0F),RnumRect);
}

pascal void MakeOctCntl (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	Rect	numRect;
	int		WhichOsc;

	WhichOsc=WhichOscIsThis();
	GetDItem(TunerDlg[WhichOsc], OCT_ARROW_USR_ITEM, &itemType,&itemHandle,&itemRect);
	DisplaythePict(ARROW_PICT,itemRect);
}

pascal void MakeFineCntl (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	int		WhichOsc;

	WhichOsc=WhichOscIsThis();
	GetDItem(TunerDlg[WhichOsc], FINE_ARROW_USR_ITEM, &itemType,&itemHandle,&itemRect);
	DisplaythePict(ARROW_PICT,itemRect);
}

static	TunerEvent (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt,newPt;
	Handle		itemHandle;
	int			itemType;
	Rect		OctRect,FineRect;
	Rect		ArrowRect1,ArrowRect2;
	Rect		LnumRect,RnumRect;
	char		str[255];
	int			theNum;
	int			TimesThru;/*how many times thru the slow counting*/
	long		startTick,currentTick,delay;
	int			WhichOsc;
	
	WhichOsc=WhichOscIsThis();
	/*pt=event->where;*/
	GetMouse(&pt);
	/*DBG"pt down=(%d,%d)\n",pt.h,pt.v);*/
	GetPort (&theDialog);
	GetDItem(TunerDlg[WhichOsc], OCT_USR_ITEM, &itemType,
							&itemHandle,&OctRect);
	GetDItem(TunerDlg[WhichOsc], FINE_USR_ITEM, &itemType,
							&itemHandle,&FineRect);
	GetDItem(TunerDlg[WhichOsc], OCT_ARROW_USR_ITEM, &itemType,
							&itemHandle,&ArrowRect1);
	GetDItem(TunerDlg[WhichOsc], FINE_ARROW_USR_ITEM, &itemType,
							&itemHandle,&ArrowRect2);

	SetRect(&LnumRect,FineRect.left,FineRect.top,
				FineRect.left+9,FineRect.bottom);
	SetRect(&RnumRect,FineRect.right-9,FineRect.top,
				FineRect.right,FineRect.bottom);
			switch (item)
			{
				case OK_ITEM:
					SkelRmveDlog(theDialog);
				break;
				case 2:/*Cancel*/
					SetOscPair(1+WhichOsc/2);/*osc pair*/
					WriteParameter(69+2*(WhichOsc%2),OldCoarse[WhichOsc]);
					Coarse[WhichOsc]=OldCoarse[WhichOsc];
					WriteParameter(70+2*(WhichOsc%2),OldFine[WhichOsc]);
					Fine[WhichOsc]=OldFine[WhichOsc];
					SkelRmveDlog(theDialog);
				break;
				case OCT_ARROW_USR_ITEM:
					if(pt.v<(ArrowRect1.top+(ArrowRect1.bottom-ArrowRect1.top)/2))/*up arrow*/
					{
						if(++Coarse[WhichOsc]>7) Coarse[WhichOsc]=0;
					}
					else if(pt.v>(ArrowRect1.top+(ArrowRect1.bottom-ArrowRect1.top)/2))/*dn arrow*/
					{
						if(--Coarse[WhichOsc]<0) Coarse[WhichOsc]=7;
					}	
					InvalRect(&OctRect);
					if(!SendOnlyOnOK){
						SetOscPair(1+WhichOsc/2);/*osc pair*/
						WriteParameter(69+2*(WhichOsc%2),Coarse[WhichOsc]);
					}
				break;
				case FINE_ARROW_USR_ITEM:
					TimesThru=0;
					startTick=TickCount();
					currentTick=startTick;
					delay=(long)SLOWDELAYTICKS;
					while(StillDown()){
						while((currentTick-startTick)<delay){
							currentTick=TickCount();
						}
						startTick=TickCount();
						if(++TimesThru>=MAXTIMESTHRU){
							delay=(long)FASTDELAYTICKS;
						}
					
						GetMouse(&pt);
						if(pt.v<(ArrowRect2.top+(ArrowRect2.bottom-ArrowRect2.top)/2))/*up arrow*/
							{
							if(++Fine[WhichOsc]>0xff) Fine[WhichOsc]=0;
							}
						else if(pt.v>(ArrowRect2.top+(ArrowRect2.bottom-ArrowRect2.top)/2))/*dn arrow*/
							{
							if(--Fine[WhichOsc]<0) Fine[WhichOsc]=0xff;
							}
						EraseRect(&LnumRect);
						EraseRect(&RnumRect);
						DisplaythePict(NUM_PICT_OFFSET+((Fine[WhichOsc]&0xF0)>>4),LnumRect);
						DisplaythePict(NUM_PICT_OFFSET+(Fine[WhichOsc]&0x0F),RnumRect);
					}
					if(!SendOnlyOnOK){
						SetOscPair(1+WhichOsc/2);/*osc pair*/
						WriteParameter(70+2*(WhichOsc%2),Fine[WhichOsc]);
					}
				break;
				default:
				break;
			}
}

static Close ()
{
	GrafPtr		theDialog;

	GetPort (&theDialog);				/* grafport of window to be closed */
	SkelRmveDlog(theDialog);
}

static Clobber ()
{
	GrafPtr	theDialog;

	GetPort (&theDialog);
	TunerDlg[WhichOscIsThis()]=nil;
	DisposDialog (theDialog);
}

DialogPtr MakeTuner(WhichOsc,x,y)
Integer		x, y,WhichOsc;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];

	if(TunerDlg[WhichOsc]==nil){/*doen't already exist*/
		SetOscPair(1+WhichOsc/2);/*osc pair*/
		if((WhichOsc==0)||(WhichOsc==2)){/*Osc A*/
			if(PARM_NOT_NULL(69))	Coarse[WhichOsc]=ParmData[0];
			OldCoarse[WhichOsc]=Coarse[WhichOsc];
			if(PARM_NOT_NULL(70))	Fine[WhichOsc]=ParmData[0];
			OldFine[WhichOsc]=Fine[WhichOsc];
		}
		else if((WhichOsc==1)||(WhichOsc==3)){/*Osc B*/
			if(PARM_NOT_NULL(71))	Coarse[WhichOsc]=ParmData[0];
			OldCoarse[WhichOsc]=Coarse[WhichOsc];
			if(PARM_NOT_NULL(72))	Fine[WhichOsc]=ParmData[0];
			Fine[WhichOsc]=OldFine[WhichOsc];
		}
		TunerDlg[WhichOsc] = GetNewDialog (TUNER_DIALOG, nil, -1L);
		SetDProc (TunerDlg[WhichOsc], OCT_USR_ITEM, PrintOct);
		SetDProc (TunerDlg[WhichOsc], FINE_USR_ITEM, PrintFine);
		SetDProc (TunerDlg[WhichOsc], OCT_ARROW_USR_ITEM, MakeOctCntl);
		SetDProc (TunerDlg[WhichOsc], FINE_ARROW_USR_ITEM, MakeFineCntl);
		MoveWindowToLOC(TunerDlg[WhichOsc], x, y, false,LOC+WhichOsc);
		if(WhichOsc==0)
			SetWTitle(TunerDlg[WhichOsc],"\pOsc A Pair 1 Tuner");
		else if(WhichOsc==1)
			SetWTitle(TunerDlg[WhichOsc],"\pOsc B Pair 1 Tuner");
		else if(WhichOsc==2)
			SetWTitle(TunerDlg[WhichOsc],"\pOsc A Pair 2 Tuner");
		else if(WhichOsc==3)
			SetWTitle(TunerDlg[WhichOsc],"\pOsc B Pair 2 Tuner");
		ShowWindow(TunerDlg[WhichOsc]);
		(void) SkelDialog (TunerDlg[WhichOsc], TunerEvent, Close, Clobber);
		/*(void) SkelDialog (TunerDlg[WhichOsc], nil, Close, Clobber);*/
		/*no event to make modal*/
		return (TunerDlg[WhichOsc]);
	}
	else{
		SelectWindow(TunerDlg[WhichOsc]);
	}
}

int	WhichOscIsThis()
{
	GrafPtr	thePort;
	int	WhichOsc=0;
	
	GetPort(&thePort);
	if(TunerDlg[0]!=nil) if(thePort == TunerDlg[0]) WhichOsc=0;
	if(TunerDlg[1]!=nil) if(thePort == TunerDlg[1]) WhichOsc=1;
	if(TunerDlg[2]!=nil) if(thePort == TunerDlg[2]) WhichOsc=2;
	if(TunerDlg[3]!=nil) if(thePort == TunerDlg[3]) WhichOsc=3;
	return	WhichOsc;
}

