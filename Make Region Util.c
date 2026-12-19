/*Make Region Utility.c by Barry Kirsch 3/12/89*/
#include "SP.h"

#define	NAMER_DIALOG	140
#define	CROSS_CURS	128

extern	Boolean	IsDefiningRgn,IsFirstPoint;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
DialogPtr	RgnDialog;
DialogPtr MaketheDialog();
char		dlogtext[256];
Point	FirstPoint,LastPoint;
Boolean	IsDragRectRgn;
extern	MenuHandle	DebugMenu;

DefinetheRgn()
{

CursHandle	theCursor;

	theCursor = GetCursor(CROSS_CURS);
	SetCursor(*theCursor);

	PtoCstr(dlogtext);
	strcpy(dlogtext,"\0");
	CtoPstr(dlogtext);
	IsDefiningRgn=TRUE;
	IsDragRectRgn=FALSE;
	IsFirstPoint=TRUE;
	RgnDialog = MaketheDialog ("\pRegion Namer ", 50, 50);
	SetDText (RgnDialog, 3, "\pArchRgn[ARCH_RGN]");
	/*SetDText (RgnDialog, 3, "\pWaveRgn[X-1]");*/
	SelIText(RgnDialog,3,8,12);
}

MakeRgn(pt,scrolloffseth,scrolloffsetv)
Point	pt;
{
	Point	endpt;
	Rect	DragRect;

	while(StillDown()){};
	GetMouse(&endpt);
		endpt.h+=scrolloffseth;
		endpt.v+=scrolloffsetv;

	if((pt.h==endpt.h)&&(pt.v==endpt.v)){
		if(IsFirstPoint){
			DBG"\t\tMoveTo(%d,%d);\n",pt.h,pt.v); 
			FirstPoint.h=pt.h;
			FirstPoint.v=pt.v;
			IsFirstPoint=FALSE;
		}
		else if(!IsFirstPoint){
			DBG"\t\tLineTo(%d,%d);\n",pt.h,pt.v);
			LastPoint.h=pt.h;
			LastPoint.v=pt.v;
		}
	}/*end if==*/
	else{/*a drag occurred*/
		Pt2Rect(pt,endpt,&DragRect);
		DBG"\t\tSetRect(&DragRect,%d,%d,%d,%d);\n",DragRect.left
												,DragRect.top
												,DragRect.right
												,DragRect.bottom);
		DBG"\t\tFrameRect(&DragRect);\n");
		IsDragRectRgn=TRUE;
	}/*end else drag*/
}

ClosetheRgn()
{
	/*if the first and last points are not connected,
		draw a line between them*/
	IsDefiningRgn=FALSE;
	PtoCstr(dlogtext);
	if(!IsDragRectRgn){/*check if first and last points match*/
		if((FirstPoint.h!=LastPoint.h)||(FirstPoint.v!=LastPoint.v)){
			DBG"\t\tLineTo(%d,%d);\n",FirstPoint.h,FirstPoint.v);
		}
	}
	DBG"\tCloseRgn(%s);\n\n",dlogtext);
	CtoPstr(dlogtext);
	CheckItem(DebugMenu,1,FALSE);
	CheckItem(DebugMenu,2,TRUE);
	InitCursor();
}


static	Event (item, event)
Integer		item;
EventRecord	*event;
{
DialogPtr	theDialog;
Boolean		value;

	GetPort (&theDialog);
	switch (item)
	{
		case 1:
			GetDText (theDialog, 3, dlogtext);
			PtoCstr(dlogtext);
			SkelRmveDlog(theDialog);
			DBG"\t%s = NewRgn();\n",dlogtext);
			CtoPstr(dlogtext);
			DBG"\tOpenRgn();\n");
			CheckItem(DebugMenu,1,TRUE);
			CheckItem(DebugMenu,2,FALSE);
			break;
		default:
		break;
	}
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
}

DialogPtr MaketheDialog (title, x, y)
StringPtr	title;
Integer		x, y;
{
DialogPtr	theDialog;

	theDialog = GetNewDialog (NAMER_DIALOG, nil, -1L);
	/*MoveWindow (theDialog, x, y, false);*/
	(void) SkelDialog (theDialog, Event, Close, Clobber);
	return (theDialog);
}

