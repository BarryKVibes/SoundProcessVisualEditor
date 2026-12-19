#include"SP.h"

extern	FILE			*fp,*fopen();
extern	int			DebugOn;
GrafPtr NewOffPort ();
GrafPtr	MakeOffScreenBitMap ();

extern	GrafPtr		MousePort;
extern	WindowPtr	MouseWind;
extern	Point		mouseLoc;
extern	Rect		CoordsRect,mouseRect,charRect;
extern	int 			left,right,top,bottom;
Rect	WindowNameRect;
extern	int			startx,starty,oldx,oldy;
extern	int			MouseMoved;
ControlHandle		CoordsBut,localButton,globalButton;
/*extern	SpeechHandle	theSpeech;
extern	SpeechErr		theErr;
extern	Handle			theText;*/

pascal	Boolean	ErrAlertFilterProc(theDialogPtr,theEvent,itemHit)
DialogPtr		theDialogPtr;
EventRecord    	*theEvent;
int				*itemHit;
{
	char	c;
	
	switch (theEvent->what) { 
		case keyDown:
			c = theEvent->message & charCodeMask;
			switch(c){
				case	0x0d:/*return*/
				case	0x03:/*enter*/
					*itemHit=1;
					return	TRUE;/*do not print this character just change itemHit*/
					break;
				default:
					SysBeep(5);
					return	TRUE;
					break;
			}/*end sw c*/    
		break;/*end if keydown*/
		default:
			return	FALSE;/*accept all other events*/
		break;
	}
}
DialogPtr MakeErrDlog(s,x,y)
int		x, y;
char	s[255];
{
	DialogPtr	theDialog;

	theDialog = GetNewDialog (999, nil, -1L);
	MoveWindow (theDialog, x, y, false);
	CtoPstr(s);
	SetDText (theDialog, 3, s);
	PtoCstr(s);
	(void) SkelDialog (theDialog, nil, nil, nil);
	ShowWindow(theDialog);
	InitCursor();
	return (theDialog);
}
DoError(s)
char	s[255];
{
	int	theItem=0;
	GrafPtr	theAlrt;
	
	theAlrt=MakeErrDlog(s,100,100);
	while((theItem !=1)&&(theItem !=2)) {
		ModalDialog(ErrAlertFilterProc,&theItem);
	}
	switch(theItem){
		case	1:/*OK*/
		break;
		case	2:/*Quit*/
			Quit_Program();
		break;
	}
	SkelRmveDlog (theAlrt);
	DisposDialog (theAlrt);
}
AnimateCursor(StartID,EndID)
int	StartID,EndID;
{
	CursHandle	theCursor;
	static	int	CursorID;
	
	if((CursorID<StartID)||(CursorID>EndID))	CursorID=StartID;
	theCursor = GetCursor(CursorID);
	SetCursor(*theCursor);
	++CursorID;
}

WaitCursor()
{
	CursHandle	theCursor;
	theCursor = GetCursor(watchCursor);
	SetCursor(*theCursor);
}

ICursor()
{
	CursHandle	theCursor;
	theCursor = GetCursor(iBeamCursor);
	SetCursor(*theCursor);
}

HoldCursor()
{
	CursHandle	theCursor;
	theCursor = GetCursor(500);
	SetCursor(*theCursor);
}
Idle()
{
	GrafPtr	TempPort;
	GetPort(&TempPort);
	Display_Mouse();
	SetPort(TempPort);
}

DoWClose ()
{
GrafPtr		thePort;
MenuHandle	m;
Integer		i, mItems;
Str255		iTitle, wTitle;

	GetPort (&thePort);				/* grafport of window to be closed */
	GetWTitle ((WindowPtr) thePort, wTitle);
	SkelRmveWind ((WindowPtr) thePort);
}


/*
	Dispose of window.  Skel makes sure the port is pointing to the
	appropriate window, so this procedure can determine which window
	is to be disposed, of without being told explicitly.
*/

DoWClobber ()
{
GrafPtr	thePort;

	GetPort (&thePort);				/* grafport of window to dispose of */
	DisposeWindow ((WindowPtr) thePort);
}

RgnHandle	oldClip;
short    	windowCode;

static DoWindMouse (pt, t, mods)
Point	pt;
long	t;
int	mods;
{
ControlHandle	ctl;

	if (FindControl	(pt, MouseWind, &ctl))	/*if mousedown in the control*/
	{
		if (TrackControl (ctl, pt, nil)){
			if(ctl==localButton){	/*if mouse up in control*/
				SetCtlValue(CoordsBut,0);
				CoordsBut=localButton;
				SetCtlValue(CoordsBut,1);
			}
			else if(ctl==globalButton){	/*if mouse up in control*/
				SetCtlValue(CoordsBut,0);
				CoordsBut=globalButton;
				SetCtlValue(CoordsBut,1);
			}
		}
	}
}

DoMouseWUpdate ()
{
GrafPtr	thePort;

	GetPort (&thePort);
	EraseRect (&thePort->portRect);
	DrawControls(MouseWind);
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

MouseWindInit ()
{
Rect		r, r2;
extern	Rect	screen;
GrafPtr	TempPort;
WindowPtr	frontwind;
extern	DoWClose(),DoWClobber(),Idle();

	/*		GetPort (&TempPort);
			frontwind=FrontWindow();*/
			
 	SetRect(&mouseRect,left,top+40,left+150,top+130);
	MouseWind = NewWindow (nil, &mouseRect, "\pMouse Coordinates", false,
					 rDocProc, -1L, false, nil);
	(void) SkelWindow (MouseWind,
				DoWindMouse,		
				nil,		
				DoMouseWUpdate,
				DoWActivate,
				DoWClose,	
				DoWClobber,	
				Idle,		
				true);		

	SetRect(&r2,0,0,mouseRect.left+60,20);
	localButton = NewControl (MouseWind, &r2, "\pLocal", true, 0, 0, 1,2, nil);
	OffsetRect(&r2,0,22);
	globalButton = NewControl (MouseWind, &r2, "\pGlobal", true, 0, 0, 1,2, nil);
	OffsetRect(&r2,0,20);
	WindowNameRect=r2;
	WindowNameRect.right=mouseRect.right;
	WindowNameRect.bottom+=5;
	CoordsBut=localButton;
	SetCtlValue(CoordsBut,1);
	DrawControls(MouseWind);
		/*	SelectWindow(MouseWind);*/
			GetPort (&MousePort);
		/*	SelectWindow(frontwind);
			SetPort (TempPort);*/
	SetRect(&CoordsRect,MousePort->portRect.right-75,MousePort->portRect.top+20,
						MousePort->portRect.right,MousePort->portRect.top+36);
	/*ShowWindow(MouseWind);*/
}

PrintWindow()
{
GrafPtr	TempPort;
GrafPtr	CurrentPort;
char		wTitle[255];

	if(MouseWind!=nil){
		GetPort(&CurrentPort);
		SetPort(MousePort);
			TextSize(9);
			GetWTitle((WindowPtr) CurrentPort,wTitle);
			EraseRect(&WindowNameRect);
			MoveTo(WindowNameRect.left,WindowNameRect.bottom-5);
			DrawCstr("Window:");
			PtoCstr(wTitle);
			DrawCstr(wTitle);
			CtoPstr(wTitle);
			TextSize(12);
		SetPort(CurrentPort);
	}
}

Display_Mouse()
{
	GrafPtr	TempPort;
	GrafPtr	CurrentPort;

	if(MouseWind!=nil){
		GetPort(&CurrentPort);
		oldy=mouseLoc.v;
		oldx=mouseLoc.h;
		MouseMoved=FALSE;
		GetMouse(&mouseLoc);
		if(CoordsBut!=localButton){
			LocalToGlobal(&mouseLoc);
		}

		SetPort(MousePort);
		if((oldx!=mouseLoc.h) || (oldy!=mouseLoc.v)){
			EraseRect(&CoordsRect);/*erase previous coordinates*/
			MoveTo(CoordsRect.left,CoordsRect.bottom-5);
			DrawInteger(mouseLoc.h);
			DrawCstr("  ");
			DrawInteger(mouseLoc.v);
			MouseMoved=TRUE;
		}
		SetPort (CurrentPort);
	}/*end 	if !=nil*/
}/*End Display Mouse coords*/

DrawInteger(an_integer)
int	an_integer;
{
	char	integer_string[255];
	/*
	itoa(an_integer,integer_string);*/
	sprintf(integer_string,"%d",an_integer);
	DrawCstr(integer_string);
}

DrawCstr(str)	/* draw a c formatted string */
char *str;
{
	short i;
	int				MAXSTRLEN=255;
	for(i=0; i<MAXSTRLEN && *str; i++)	DrawChar(*str++);
	}
	
MoveToDrawCstr(ho, vo, str)	/* move to a given point and draw a c string */
short ho, vo;
char *str;
{
	MoveTo(ho, vo);
	DrawCstr(str);
}
CenterDrawCstr(theRect, str)
Rect	theRect;
char *str;
{
	int	x,y;
	
	x=theRect.left+((theRect.right-theRect.left)-
		StringWidth(CtoPstr(str)))/2;
	MoveTo(x, theRect.bottom-1);
	PtoCstr(str);
	DrawCstr(str);
}

Power(x,n)	/*raise x to n-th power; n>0 */
int	x,n;
{
	int i,p;
	
	p=1;
	for (i=1;i<=n; ++i)
		p=p*x;
	return(p);
}

/*strlen(s)
register char *s;
{
char *s0 = s;

	while (*s++);
	return (s-s0-1);
}*/

/*atoi(s)	
char s[];
{
	int	i,n;
	
	n=0;
	for (i=0;s[i] >= '0' && s[i] <= '9';++i)
		n = 10 * n +s[i] - '0';
	return(n);
}
*/
itoa(n,s)	/*convert n to characters in s*/
char	s[];
int	n;
{
	int i,sign;
	
	if ((sign=n)<0) /*record sign*/
		n=-n;		/*make n positive*/
	i=0;
	do {	/*generate digits in reverse order*/
		s[i++] = n % 10 + '0';	/*get next digit*/
	} while ((n/= 10) > 0);	/*delete it*/
	if(sign < 0)
		s[i++] = '-';
	s[i] = '\0';
	reverse(s);
}

reverse(s)	/*reverse string s in place*/
char	s[];
{
	int	c,i,j;
	
	for	(i=0,j=strlen(s)-1;i<j;i++,j--){
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}

HiliteDItem (dlog, ControlNo, hiliteState)
/*ex call:	HiliteDItem (whichDialog,4, 255) to disable button*/

DialogPtr	dlog;
int			ControlNo;/*Cntl number*/
short		hiliteState;
{
Handle	itemHandle;
int		itemType;
Rect	itemRect;

	GetDItem (dlog, ControlNo, &itemType, &itemHandle, &itemRect);
	HiliteControl (itemHandle, hiliteState);
}

sort(item,count)	/*bubble sort*/
int	*item;
int	count;
{
	register	int	a,b;
	register	int	t;
	
	for(a=1;a<count;++a)
		for(b=count-1;b>=a;--b){
			if(item[b-1]>item[b]){
				/*exchange items*/
				t=item[b-1];
				item[b-1]=item[b];
				item[b]=t;
			}
		}
}

/*strcpy(s,t)
char	*s,*t;
{
	while((*s++=*t++) != '\0')
		;
}*/

/*strcat(s,t)	
char	s[],t[];
{
	int	i,j;
	
	i=j=0;
	while (s[i] != '\0')
		i++;
	while ((s[i++] = t[j++]) != '\0')
		;
}*/

HexStrToNum(tempstr)
char tempstr[];
{
	int	i,n;
	char	str[255];

	strcpy(str,tempstr);/*make copy since its being modified*/
	n=0;
	for (i=0;(str[i] >= '0' && str[i] <= '9') || (toupper(str[i]) >= 'A' && (toupper(str[i]) <= 'F')) ;++i){
		if(toupper(str[i]) >= 'A' && (toupper(str[i]) <= 'F')){
			str[i]=toupper(str[i])-7;
		}
		n = 16 * n +str[i] - '0';
	}
	return(n);
}


GetDText (dlog, item, str)
DialogPtr	dlog;
int	item;
StringPtr	str;
{
Handle	itemHandle;
int	itemType;
Rect	itemRect;

	GetDItem (dlog, item, &itemType, &itemHandle, &itemRect);
	GetIText (itemHandle, str);
}


SetDText (dlog, item, str)
DialogPtr	dlog;
int	item;
Str255	str;
{
Handle	itemHandle;
int	itemType;
Rect	itemRect;

	GetDItem (dlog, item, &itemType, &itemHandle, &itemRect);
	SetIText (itemHandle, str);
}

SetDProc (dlog, item, p)
DialogPtr	dlog;
Integer		item;
ProcPtr		p;
{
Handle	itemHandle;
Integer	itemType;
Rect	itemRect;

	GetDItem (dlog, item, &itemType, &itemHandle, &itemRect);
	SetDItem (dlog, item, itemType, p, &itemRect);
}

DisplaythePict(Pictnum,dstRect)
int		Pictnum;
Rect	dstRect;
{
	PicHandle	thePicture;

	thePicture = GetPicture(Pictnum);
	HLock(thePicture);
	DrawPicture(thePicture,&dstRect);
	HUnlock(thePicture);
}

MouseBreak()
{
	   EventRecord    theEvent;

	if (AnEventOcurred) { 
		switch (theEvent.what) { 
			case mouseDown:
				ExitToShell();
				break;
			}
		}
}/*end mouse break*/

Str255  *Num2String(theNum, theStr)
  long 	   theNum;
  Str255   *theStr;
/*		This is a minor variation on the Binary-Decimal Conversion
		Package of the same name. Here we have made the procedure
		into a function returning a pointer to the string.
 */
{
	NumToString(theNum, theStr);
	return(theStr);
}

long   String2Num(theStr)
  Str255   *theStr;
/*		This is a minor variation on the Binary-Decimal Conversion
		Package of the same name. Here we have made the procedure
		into a function returning the long number.
*/ 
{
	long	theNum;
	
	StringToNum(theStr, &theNum);
	return (theNum);
}

StringToNums(str)
char	*str;
{
	int	length,n,mult,num;
	int	PC=0;
	
	length=strlen(str);
	mult=1;
	for(n=length-1;n>=0;--n){
		if((str[n]>='0')&&(str[n]<='9')){
			num=(str[n])-0x30;
			}
		PC+=(num*mult);
		mult*=10;
	}
		return (PC);
}

say(s)
Str255 s;
{
#ifdef DONTCOMPILE
	/*DBG"(long)strlen(s)=%ld\n",(long)strlen(s));*/
	theErr=Reader(theSpeech, s, (long)strlen(s), theText);
	/*DBG"Reader SpeechErr=%d\n",theErr);*/
	theErr=MacinTalk(theSpeech, theText);
	/*DBG"MacinTalk SpeechErr=%d\n",theErr);*/
#endif
}

/*
	Miscellaneous routines
	These take care of drawing the grow box and the line along
	the right edge of the window, and of setting and resetting the clip
	region to disallow drawing in that right edge by the other drawing
	routines.
*/

DrawGrowBox (wind)
WindowPtr	wind;
{
Rect		r;
RgnHandle	oldClip;

	r = wind->portRect;
	r.left = r.right - 15;		/* draw only along right edge */
	oldClip = NewRgn ();
	GetClip (oldClip);
	ClipRect (&r);
	DrawGrowIcon (wind);
	SetClip (oldClip);
	DisposeRgn (oldClip);
}


SetWindClip (wind)
WindowPtr	wind;
{
Rect		r;

	r = wind->portRect;
	r.right -= 15;		/* don't draw along right edge */
	oldClip = NewRgn ();
	GetClip (oldClip);
	ClipRect (&r);
}


ResetWindClip ()
{
	SetClip (oldClip);
	DisposeRgn (oldClip);
}

GrafPtr NewOffPort (r)
Rect	r;
{
GrafPtr	thePort, tmpPort;
BitMap	*theMap;
long	bitCount;
int		rowBytes;
Ptr		bits;
extern	FILE		*fp,*fopen();

	rowBytes = ((r.right-r.left + 15) / 8) & (~1);
	/*DBG"rowBytes=%d\n",rowBytes);*/
	bitCount = rowBytes * (r.bottom - r.top);
	bits = NewPtr (bitCount);
	if (bits)
	{
		thePort = (GrafPtr) NewPtr ((long) sizeof (GrafPort));
		if (thePort)
		{
			theMap = (BitMap *) NewPtr ((long) sizeof (BitMap));
			if (theMap)
			{
				theMap->bounds = r;
				theMap->rowBytes = rowBytes;
				theMap->baseAddr = bits;
				GetPort	(&tmpPort);
				OpenPort (thePort);
				SetPortBits (theMap);
				PortSize (r.right - r.left, r.bottom - r.top);
				RectRgn (thePort->visRgn, &thePort->portRect);
				ClipRect (&thePort->portRect);
				EraseRect (&thePort->portRect);
				SetPort	(tmpPort);
				return (thePort);
			}
			DisposPtr (thePort);
		}
		DisposPtr (bits);
	}
	return (nil);
}

GrafPtr	MakeOffScreenBitMap (Pictnum)
int		Pictnum;
{
GrafPtr			CurrentPort;
GrafPtr			myOffPort;
PicHandle		pic;
Rect				picRect;
extern	Rect	FuncPictRect;

	GetPort(&CurrentPort);
	pic = (PicHandle) GetResource ('PICT', Pictnum);
	FuncPictRect	= (**pic).picFrame;
	OffsetRect (&FuncPictRect, -FuncPictRect.left, -FuncPictRect.top);	/* to (0, 0) */
	myOffPort = NewOffPort (FuncPictRect);	/* draw fish into offscreen port */
	SetPort	(myOffPort);
	/*DrawPicture(pic, &picRect);*/
	DrawPicture(pic, &FuncPictRect);
	ReleaseResource	(pic);
	SetPort	(CurrentPort);
	/*DisposeOffPort (myOffPort);*/			/* throw away offscreen port */
	return	(myOffPort);
}

DisposeOffPort (thePort)
GrafPtr	thePort;
{
	ClosePort (thePort);
	DisposPtr (thePort->portBits.baseAddr);
	DisposPtr (&thePort->portBits);
	DisposPtr (thePort);
}


PadWithSpaces(theStr,StrSize)
char	theStr[];
int		StrSize;
{
	int	n,strLength;
	
	strLength=strlen(theStr);
	for(n=strLength;n<StrSize;++n){
		theStr[n]=' ';
	}
	theStr[StrSize]='\0';
}

max(a,b)
int	a,b;
{
	int	max;
	
	max= ((a >= b) ? a : b);
	return	max;
}
min(a,b)
int	a,b;
{
	int	min;
	
	min= ((a <= b) ? a : b);
	return	min;
}

CreateFile(FileName,type,creator)
char 	FileName[];
OSType	type,creator;
{
Integer	f;
FInfo	fndrInfo;	/* finder info */
char 	volName[255],theStr[255];
int		vRefNum;
long	int	freeBytes;
OSErr	theErr;

	theErr=GetVol (volName,&vRefNum);/*get default volume name and reference number*/
	CtoPstr(FileName);
 	if ((theErr=GetFInfo (FileName, vRefNum, &fndrInfo))== noErr){/* exists */
		FSDelete(FileName, vRefNum);/*remove it so we can create a new one*/
	}
	/*it doesn't exist.  create it. */
	if ((theErr=Create (FileName, vRefNum,creator,type)) != noErr){
		sprintf(theStr,"Can't Create %s,theErr = %d",FileName,theErr);
		DoError(theStr);
		SysBeep(1);
		SysBeep(1);
		SysBeep(1);
		Quit_Program();
	}
	PtoCstr(FileName);
}

GetLOC(rsrcNum,left,top)
int	rsrcNum;
int	*left,*top;
{
	Handle	LOCHandle;
	Ptr		LOCPtr;
	int		*theLOC;
	char	str[255];
	extern	int	UsingBigScreen;
	
	if(UsingBigScreen) (LOCHandle=(Handle) GetResource('BLOC',rsrcNum));
	else	(LOCHandle=(Handle) GetResource('WLOC',rsrcNum));
	if(LOCHandle!=NIL){
		/*Get the pointer that is held in the handle*/
		/*HNoPurge(LOCHandle);*/
		LOCPtr=(*LOCHandle);
		/*Type cast generic pointer to a 'Pointer to an Integer*/
		/*This way we can address the array in a normal manner
					or use pointer arithmetic*/
		theLOC=(int *)LOCPtr;
		*left=theLOC[0];
		*top=theLOC[1];
		
		/*DBG"in GetLOC x=%x	y=%x\n",*left,*top);*/
		/*HPurge(LOCHandle);*/
		/*DisposHandle(LOCHandle);*//*causes crash*/
		return	TRUE;
	}
	else{
		if(UsingBigScreen) 
			sprintf(str,"Error getting BLOC Resource ID=%d",rsrcNum);
		else
			sprintf(str,"Error getting WLOC Resource ID=%d",rsrcNum);
		DoError(str);
		/*HPurge(LOCHandle);*/
		DisposHandle(LOCHandle);
		return FALSE;
	}
}

MoveWindowToLOC (thePtr, defaultX, defaultY, TF,rsrcNum)
GrafPtr	thePtr;
int	defaultX,defaultY,rsrcNum;
Boolean	TF;
{
	int	l,t,r,b;
	int	LOCleft,LOCtop;
	int	GetOK;
	extern	int left,top,right,bottom;
	
	GetOK=GetLOC(rsrcNum,&LOCleft,&LOCtop);
	l=thePtr->portRect.left;
	t=thePtr->portRect.top;
	r=thePtr->portRect.right;
	b=thePtr->portRect.bottom;
	if( (!GetOK||(LOCleft+left+r)>right)||((LOCtop+top+20+b)>bottom)
				||((LOCtop)<top+40)||((LOCleft)<left) ){/*out of window bounds*/
		MoveWindow (thePtr, defaultX, defaultY, TF);
	}
	else{/*move to saved location*/
		MoveWindow (thePtr, LOCleft, LOCtop, TF);
	}
}

WriteLOC(rsrcNum,left,top)
int		rsrcNum;
int	left,top;
{
	Handle	LOCHandle;
	Ptr		LOCPtr;
	int		*theLOC;
	char	str[255];
	extern	int	UsingBigScreen;
	
	/*DBG"rsrcNum=%d topLeft=(%1.4x,%1.4x)\n",rsrcNum,left,top);*/
	if(UsingBigScreen) (LOCHandle=(Handle) GetResource('BLOC',rsrcNum));
	else	(LOCHandle=(Handle) GetResource('WLOC',rsrcNum));

	if(LOCHandle!=NIL){
		HNoPurge(LOCHandle);
		/*Get the pointer that is held in the handle*/
		LOCPtr=(*LOCHandle);
		/*Type cast generic pointer to a 'Pointer to an Integer*/
		/*This way we can address the array in a normal manner
					or use pointer arithmetic*/
		theLOC=(int *)LOCPtr;
		theLOC[0]=left;
		theLOC[1]=top;
		ChangedResource(LOCHandle);
		WriteResource(LOCHandle);
		HPurge(LOCHandle);
		/*DisposHandle(LOCHandle);
		DBG"After DisposHandle\n");*//*causes crash*/
		return	TRUE;
	}
	else{
		if(UsingBigScreen) 
			sprintf(str,"Error getting BLOC Resource ID=%d",rsrcNum);
		else
			sprintf(str,"Error getting WLOC Resource ID=%d",rsrcNum);
		DoError(str);
		DisposHandle(LOCHandle);
		return FALSE;
	}
}

void GetMacType (env)
SysEnvRec *env;
{
	DBG"Version:           %d\n", env->environsVersion);
	DBG"Machine Type:      ");
	switch (env->machineType) {
		case envMac:
			DBG"64K ROM\n");
			break;
		case envXL:
			DBG"Mac XL\n");
			break;
		default:
		case envMachUnknown:
			DBG"Unknown machine\n");
			break;
		case env512KE:
			DBG"Mac 512KE\n");
			break;
		case envMacPlus:
			DBG"Mac Plus\n");
			break;
		case envSE:
			DBG"Mac SE\n");
			break;
		case envMacII:
			DBG"Mac II\n");
			break;
		case envMacIIx:
			DBG"Mac IIx\n");
			break;
/*		case envMacIIcx:
			DBG"Mac IIcx\n");
			break;
		case envSE30:
			DBG"Mac SEx\n");
			break;*/
	}
    DBG"System Version:    %x\n", env->systemVersion);
    DBG"Processor:         ");
	switch (env->processor) {
		default:
		case envCPUUnknown:
			DBG"Unknown\n");
			break;
		case env68000:
			DBG"68000\n");
			break;
		case env68010:
			DBG"68010\n");
			break;
		case env68020:
			DBG"68020\n");
			break;
		case env68030:
			DBG"68030\n");
			break;
	}
    DBG"                   %s FPU\n", (env->hasFPU) ? "Has" : "No");
    DBG"                   %s Color\n", (env->hasColorQD) ? "Has" : "No");
    DBG"Keyboard:          ");
	switch (env->keyBoardType){
		case envUnknownKbd:
			DBG"Unknown\n");
			break;
		case envMacKbd:
			DBG"Mac\n");
			break;
		case envMacAndPad:
			DBG"Mac/Keypad\n");
			break;
		case envMacPlusKbd:
			DBG"Mac Plus\n");
			break;
		case envAExtendKbd:
			DBG"Extended ADB\n");
			break;
		case envStandADBKbd:
			DBG"Standard ADB\n");
			break;
	}
    DBG"Appletalk Version: %d\n", env->atDrvrVersNum);
    DBG"Blessed Folder:    %d\n", env->sysVRefNum);
}
