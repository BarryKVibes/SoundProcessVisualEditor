/*awind.c by Barry Kirsch 5/18/89*/
#include"SP.h"
extern	FILE		*fp,*fopen();
extern	int 		left,right,top,bottom;
extern	Point		mouseLoc;
WindowPtr	AWind;
Boolean		AWindExists;
GrafPtr	APort;
extern	Boolean	IsDefiningRgn,IsFirstPoint;

extern				Rect	aBigRect;



static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	ControlHandle	ctl;
	GrafPtr	thePort;
}

static Idle()
{
GrafPtr	TempPort;
/*	GetPort(&TempPort);
	SetPort(APort);
	Display_Mouse();
	SetPort(TempPort);*/
}


static Update ()
{
GrafPtr	APort;
Rect	tempRect;

	GetPort(&APort);
	EraseRect (&APort->portRect);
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
	PaletteWindExists=FALSE;
	PaletteWindIsVisible=FALSE;
	SkelRmveWind ((WindowPtr) thePort);
}

static Clobber ()
{
GrafPtr	thePort;

	GetPort (&thePort);				/* grafport of window to dispose of */
	PaletteWindExists=FALSE;
	PaletteWindIsVisible=FALSE;
	DisposeWindow ((WindowPtr) thePort);
}

AWindInit ()
{
Rect		r,r2;
CursHandle	theCursor;
short	n;

	SetRect (&r, left, top+40, right,bottom);
	AWind = NewWindow (nil, &r, "\pPatch Architecture", true,
				 documentProc, -1L, true, ArchWRefCon);
	(void) SkelWindow (AWind,
				Mouse,		/* mouseclicks */
				nil,		/* key clicks */
				Update,	/* updates */
				Activate,		/* activate/deactivate events */
				Close,	/* close window, remove from menu */
				Clobber,	/* dispose of window */
				nil/*Idle*/,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	DrawGrowIcon(AWind);

	InitCursor();
		AWindExists=TRUE;
SysBeep(1);

}