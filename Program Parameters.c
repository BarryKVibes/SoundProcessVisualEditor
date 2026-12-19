/*Program Parameters.c-Barry Kirsch 9/2/89*/
#include"SP.h"
#include"Arch Defines.h"

#define	OK				1
#define	CANCEL			2
#define	PATCH_ED		5
#define	PTR_USER_ITEM	6
#define	TOPKEY_ED		8
#define	PARMS_DLOG		146
#define	PTR_PICT		147
#define	CHECK1_ITEM		9

extern	FILE		*fp,*fopen();
extern	int 		left,right,top,bottom;
extern	Boolean	IsDefiningRgn,IsFirstPoint;
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/

		DialogPtr		ParmsDlg;
		DialogPtr	MakeParms();
extern	int		TopKey[6];
extern	int		Patch[6];
extern	int		Program;
extern	int		WhichSplit;
Point	ArrowPt;
Boolean		ParmsDlgExists;
int		OrigPatch[6],OrigTopKey[6];
Handle	TopKeyCheck;
Boolean	MirageSetsTopKey=FALSE;
extern	int		ConnectStatus;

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

		if(IsDefiningRgn){
/*			pt.h+=Archoffseth;
			pt.v+=Archoffsetv;
			MakeRgn(pt,Archoffseth,Archoffsetv);
*/		}	
		else{
			/*Check_ArchRgn(pt);*/
		}
}

static Idle()
{
GrafPtr	TempPort;
GetPort(&TempPort);
SetPort(ParmsDlg);
	Display_Mouse();
SetPort(TempPort);
}

static	Event (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt;
	short		type;
	char		patchtext[255],topkeytext[255];
	int			patch,topkey;
	Handle		itemHandle1,itemHandle2;
	int			itemType;
	Rect		box,itemRect,itemRect2;

	GetMouse(&pt);
	GetPort (&theDialog);
	GetDItem(theDialog, PTR_USER_ITEM, &itemType,
							&itemHandle1,&itemRect);
	GetDItem(theDialog, CHECK1_ITEM, &itemType,
							&itemHandle2,&itemRect2);
	switch (item)
	{
		case OK:
			SkelRmveDlog(theDialog);
		break;
		case CANCEL:
			TopKey[WhichSplit]=OrigTopKey[WhichSplit];
			Patch[WhichSplit]=OrigPatch[WhichSplit];
			WriteParameter((WhichSplit*2),OrigTopKey[WhichSplit]);
			WriteParameter((WhichSplit*2)+1,OrigPatch[WhichSplit]);			
			SkelRmveDlog(theDialog);
		break;
		case PATCH_ED:
			GetDText (theDialog, PATCH_ED, patchtext);
			PtoCstr(patchtext);
			/*DBG"the patch =%s\n",patchtext);*/
			patch=atoi(patchtext);
		/*	DBG"the patch =%d\n",patch);*/
			if((patch>=1)&&(patch<=48)){
				Patch[WhichSplit]=patch;
			WriteParameter((WhichSplit*2)+1,Patch[WhichSplit]);
			}
			CtoPstr(patchtext);
		break;
		case CHECK1_ITEM:
			if(MirageSetsTopKey == TRUE){
				SetCtlValue(itemHandle2,0);
				MirageSetsTopKey=FALSE;	
			}		
			else{
				SetCtlValue(itemHandle2,1);
				MirageSetsTopKey=TRUE;			
			}
		break;
		case PTR_USER_ITEM:
			Follow_Ptr(pt);
			WriteParameter(WhichSplit*2,TopKey[WhichSplit]);
		break;
		case TOPKEY_ED:
			GetDText (theDialog, TOPKEY_ED, topkeytext);
			PtoCstr(topkeytext);
		/*	DBG"the topkey =%s\n",topkeytext);*/
			topkey=HexStrToNum(topkeytext);
			if((topkey>=0)&&(topkey<=0x7f)){
				TopKey[WhichSplit]=topkey;
				InvalRect(&itemRect);
			WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
			}
			CtoPstr(topkeytext);
		break;
		default:
		break;
	}/*end sw item hit*/
}

static	Close ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	HideWindow (theDialog);
}


static	Clobber ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	DisposDialog (theDialog);
	ParmsDlgExists=FALSE;
}

Follow_Ptr(pt)
Point	pt;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	Rect	itemRect2,arrowRect;
	Rect	badRect,txtRect;
	DialogPtr	theDialog;
	char	str[255];
	
/*	DBG"pt passed down=(%d,%d)\n",pt.h,pt.v);*/
	GetPort (&theDialog);
	/*GetMouse(&pt);*/
	GetDItem(theDialog, PTR_USER_ITEM, &itemType,
							&itemHandle,&itemRect);
	EraseRect(&itemRect);
	SetRect(&arrowRect,pt.h-7,itemRect.top,
					pt.h+7,itemRect.top+13);
	DisplaythePict(PTR_PICT,arrowRect);
	ArrowPt.h=0;/* so that first redraw occurs*/
	while(StillDown()){
		if(pt.h<itemRect.left+7)		pt.h=itemRect.left+7;
		if(pt.h>=itemRect.right-7)		pt.h=itemRect.right-7;
		if(pt.h!=ArrowPt.h){	/*only update if mouse moved*/
			EraseRect(&itemRect);
			SetRect(&arrowRect,pt.h-7,itemRect.top,
				pt.h+7,itemRect.top+13);
			DisplaythePict(PTR_PICT,arrowRect);
			ArrowPt.h=pt.h;
			TopKey[WhichSplit]=pt.h/((itemRect.right-itemRect.left)/61.0)+0x24;
		/*	DBG"TopKey[%d]=%x\n",WhichSplit,TopKey[WhichSplit]);*/
			sprintf(str,"%x",TopKey[WhichSplit]);
			CtoPstr(str);
			SetDText (theDialog, TOPKEY_ED, str);
			PtoCstr(str);
		}
		GetMouse(&pt);
	}/*end while still down*/
	/*Send to Mirage*/
	WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
	InvalRect(&itemRect);
}
pascal void RedrawTopKeyArrow (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Rect	theRect;
Handle	itemHandle;
int		itemType;
Rect	itemRect;
	GetDItem(dlog, PTR_USER_ITEM, &itemType,
							&itemHandle,&itemRect);
	
	/*SetRect(&theRect,1,0,15,13);*/
	SetRect(&theRect,
		(int)(itemRect.left+((itemRect.right-itemRect.left)/61.0)*(TopKey[WhichSplit]-0x24))-7,
		itemRect.top,
		(int)(itemRect.left+((itemRect.right-itemRect.left)/61.0)*(TopKey[WhichSplit]-0x24))+7,
		itemRect.top+13);
	EraseRect(&itemRect);
	DisplaythePict(PTR_PICT,theRect);
}


DialogPtr MakeParms()
{
short	type;
Rect	box;
char	str[255];

	OrigTopKey[WhichSplit]=TopKey[WhichSplit];
	OrigPatch[WhichSplit]=Patch[WhichSplit];

	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		GetParmInfo();
	}
	ParmsDlg = GetNewDialog (PARMS_DLOG, nil, -1L);
	SetDProc (ParmsDlg, PTR_USER_ITEM, RedrawTopKeyArrow);
	
	sprintf(str,"%x",TopKey[WhichSplit]);
	CtoPstr(str);
	SetDText (ParmsDlg, TOPKEY_ED, str);
	PtoCstr(str);
	
	sprintf(str,"%d",Patch[WhichSplit]);
	CtoPstr(str);
	SetDText (ParmsDlg, PATCH_ED, str);
	PtoCstr(str);
	
	SelIText(ParmsDlg,PATCH_ED,0,100);
	(void) SkelDialog (ParmsDlg, Event, Close, Clobber);
	ShowWindow(ParmsDlg);/*make it visible*/
	ParmsDlgExists=TRUE;
	return (ParmsDlg );

}

RestoreParmItems()
{
	char	str[255];
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
/*---------------*/
	GetDItem(ParmsDlg, PTR_USER_ITEM, &itemType,
							&itemHandle,&itemRect);
			sprintf(str,"%d",Patch[WhichSplit]);
			CtoPstr(str);
			SetDText (ParmsDlg, PATCH_ED, str);
			PtoCstr(str);
			
			sprintf(str,"%x",TopKey[WhichSplit]);
			CtoPstr(str);
			SetDText (ParmsDlg, TOPKEY_ED, str);
			PtoCstr(str);
			
			/*Restore UsrItem*/
			InvalRect(&itemRect);
			
}

GetParmInfo()
{
		/*DBG"in GetParmInfo\n");*/
		Patch[WhichSplit]=ReadParameter((2*WhichSplit)+1);
		TopKey[WhichSplit]=ReadParameter((2*WhichSplit));
		Program=ReadParameter();
		/*Store current values in case CANCEL is pressed*/
		OrigPatch[WhichSplit]=Patch[WhichSplit];
		OrigTopKey[WhichSplit]=TopKey[WhichSplit];
}

DoParmsIdle()
{
	long	input;
	char	str[255];
	DialogPtr	theDialog;
	Handle		itemHandle;
	int			itemType;
	Rect		box,itemRect;

	GetPort (&theDialog);
	GetDItem(theDialog, PTR_USER_ITEM, &itemType,
							&itemHandle,&itemRect);

	if(MirageSetsTopKey==TRUE){
		input = ((SerialPort == MODEM) ? RxMIDIA() : RxMIDIB());
		if((input&0xFF)==0x90){
			input = ((SerialPort == MODEM) ? SuckMIDI(MODEM) : SuckMIDI(PRINTER));
			TopKey[WhichSplit]=input&0xFF;
			sprintf(str,"%x",TopKey[WhichSplit]);
			CtoPstr(str);
			SetDText (ParmsDlg, TOPKEY_ED, str);
			PtoCstr(str);
			
			/*Restore UsrItem*/
			InvalRect(&itemRect);
			FlushMIDI(SerialPort);
			WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
	
		}
	}
	else{
		FlushMIDI(SerialPort);
	}
}	