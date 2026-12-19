/**************************Sound Process Editor**********************/
/*Barry Kirsch	3/6/89												*/
/*					CODE HISTORY									*/
/*8/12/88	Routines for getting Mirage Samples						*/
/*3/6/89	Using Transkel for Mac interface						*/
/*9/6/89	Make sure prototypes are known to all modules that use
			MIDI library routines. Remedy by putting them in header	*/

#include"SP.h"
FILE			*fp,*fParms,fPrefs,*fopen();
int		DebugOn=TRUE;
int		note_num,byte_num=0;
long	a_note[100];
int		MIDIByte[100];
Rect	Text_Rect;
int		tl,tt,tr,tb;
long	STATUS;
int		SendOnlyOnOK;
/*------------Program Parameters Module  Globals------*/
int		*ParmData;
int		TopKey[6];
int		Patch[6];
int		Program;
int		WhichSplit;/*WhichSplit=0..5 corresponding to 1..6*/
/*------------Patch Parameters Globals------*/
int		ReTrigTime[2],RepeatCntr[2];
int		OscAlg[2];
/*-----------------------MacinTalk Globals------------------*/
/*SpeechHandle	theSpeech;
SpeechErr	theErr;
Handle		theText;
*/

/*****Graphics Globals**********/
Rect		screen,aBigRect;
GrafPtr		myOffPort;
Rect		FuncPictRect;
int			SelectOn,Calculating;
Rect		CoordsRect,mouseRect,charRect;
Rect		SelectBox;
Pattern		PointPat[5];
PicHandle	thePicture;

/*******Mouse Info Globals*******/
Point		mouseLoc;
int			startx,starty,oldx,oldy;
int			MouseMoved;
int 		left,right,top,bottom;
GrafPtr		MousePort;
int			offseth,offsetv;
RgnHandle	KeyRgn[70];
Boolean		IsDefiningRgn,IsFirstPoint;

/********COUNTER GLOBALS*******/
int			EventLoopCount=0;
int			n,d,m;/*general counters*/

main ()

{
	SkelInit (6, nil);
	/* install window handlers  */
	InitAll();
	/*DBG"ApplicZone()=%ld\n",ApplicZone());
	DBG"ApplicZone()-16*1024=%ld\n",ApplicZone()-16*1024);*/
	SetUpMenus ();			/* install menu handlers */
	MouseWindInit ();
	KeyWindInit();
	ArchWindInit();
	SkelMain ();
	SkelClobber ();		/* throw away windows and menus */
}
