#include"SP.h"

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
#define		PICTWIDTH		469
#define		PICTHEIGHT		69
#define		KEYWIDTH		14
#define		KEYHEIGHT		69
#define		BLKKEYHEIGHT	42
#define		BLKKEYWIDTH		13
#define		OCTAVEWIDTH		91
#define		BLKOFFSET		6
#define		SKIP_TO_F		39

extern	Boolean	IsDefiningRgn,IsFirstPoint;
extern	RgnHandle	KeyRgn[70];
extern	WindowPtr	KeysWind;
/*This Module has the routines to play notes from a MacClavier Window*/
/*Another routine will play notes through the MacAlphaNum Keyboard*/
RgnHandle	CRgn[1],CSRgn[1],DRgn[1],DSRgn[1],ERgn[1];
RgnHandle	FRgn[1],FSRgn[1],GRgn[1],GSRgn[1],ARgn[1];
RgnHandle	ASRgn[1],BRgn[1];
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/

static DoKey (ch, mods)
char	ch;
Integer	mods;
{
	Point		pt;
	int	oct;
	long	finalTicks;
	/*cmdKey	0x0100
	shiftKey 		0x0200
	alphaLock 		0x0400
	optionKey 		0x0800
	controlKey	0x1000
	*/
	DBG"ch=%c  mods=%x\n",ch,mods);

	mods &=0xFF00;/*gets rid of lower 8 bits of garbage*/
	if(mods==shiftKey)	oct=12;
	else	oct=0;
		switch(ch & 0x00FF){
			case 'c':
				NoteOn (SerialPort,0x90,oct+36,64);
				Delay(60,&finalTicks);
				NoteOn (SerialPort,0x80,oct+36,64);
			break;
			case 'f':SysBeep(1);break;
			case 'v':SysBeep(1);break;
			case 'g':SysBeep(1);break;
			case 'b':SysBeep(1);break;
			case 'n':SysBeep(1);break;
			case 'j':SysBeep(1);break;
			case 'm':SysBeep(1);break;
			case 'k':SysBeep(1);break;
			case ',':SysBeep(1);break;
			case 'l':SysBeep(1);break;
			case '.':SysBeep(1);break;
			default:SysBeep(1);SysBeep(1);break;
		}
}

DefineKeyRgns()
{
	CRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(0,1);
		LineTo(0,68);
		LineTo(13,68);
		LineTo(13,42);
		LineTo(7,42);
		LineTo(7,0);
		LineTo(0,1);
	CloseRgn(CRgn[0]);

	CSRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(7,0);
		LineTo(15,0);
		LineTo(15,41);
		LineTo(7,41);
		LineTo(7,0);
	CloseRgn(CSRgn[0]);

	DRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(14,68);
		LineTo(14,42);
		LineTo(15,41);
		LineTo(15,0);
		LineTo(21,0);
		LineTo(21,41);
		LineTo(26,41);
		LineTo(26,68);
		LineTo(14,68);
	CloseRgn(DRgn[0]);

	DSRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(21,1);
		LineTo(31,1);
		LineTo(31,41);
		LineTo(21,41);
		LineTo(21,1);
	CloseRgn(DSRgn[0]);

	ERgn[0] = NewRgn();
	OpenRgn();
		MoveTo(32,1);
		LineTo(39,1);
		LineTo(39,68);
		LineTo(26,68);
		LineTo(26,42);
		LineTo(29,42);
		LineTo(32,1);
	CloseRgn(ERgn[0]);

	FRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(40,1);
		LineTo(40,68);
		LineTo(52,68);
		LineTo(52,42);
		LineTo(46,42);
		LineTo(46,1);
		LineTo(40,1);
	CloseRgn(FRgn[0]);

	FSRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(46,1);
		LineTo(54,1);
		LineTo(54,41);
		LineTo(47,41);
		LineTo(46,1);
	CloseRgn(FSRgn[0]);

	GRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(54,2);
		LineTo(60,2);
		LineTo(60,41);
		LineTo(65,40);
		LineTo(65,68);
		LineTo(52,68);
		LineTo(52,42);
		LineTo(55,42);
		LineTo(54,2);
	CloseRgn(GRgn[0]);

	GSRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(60,1);
		LineTo(67,1);
		LineTo(67,40);
		LineTo(60,40);
		LineTo(60,1);
	CloseRgn(GSRgn[0]);

	ARgn[0] = NewRgn();
	OpenRgn();
		MoveTo(66,42);
		LineTo(66,68);
		LineTo(77,68);
		LineTo(77,42);
		LineTo(73,43);
		LineTo(73,0);
		LineTo(67,0);
		LineTo(67,41);
		LineTo(66,42);
	CloseRgn(ARgn[0]);

	ASRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(73,2);
		LineTo(80,2);
		LineTo(80,40);
		LineTo(73,40);
		LineTo(73,2);
	CloseRgn(ASRgn[0]);

	BRgn[0] = NewRgn();
	OpenRgn();
		MoveTo(80,1);
		LineTo(90,1);
		LineTo(90,68);
		LineTo(79,68);
		LineTo(79,42);
		LineTo(82,42);
		LineTo(80,1);
	CloseRgn(BRgn[0]);

}

MakeKeysRgns()
{
	GrafPtr	GraphicsPort;
	int		leftk,rightk,topk,bottomk;
	Rect	bkeyRect,wkeyRect;
	int		keyWidth;
	int		n,octnum;
	
	GetPort(&GraphicsPort);
	DefineKeyRgns();
	for(n=0;n<61;n++){
		octnum=n/12;/*keeps track of what octave were on*/
		if(n%12==0){/*Is a C key*/
			KeyRgn[n]=NewRgn();/*n corresponds to a C key since % 12*/
			OpenRgn();
				FrameRgn(CRgn[0]);
			CloseRgn(KeyRgn[n]);
			OffsetRgn(CRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
		
		if(n%12==1){/*Is a C# key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(CSRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(CSRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==2){/*Is a D key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(DRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(DRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==3){/*Is a D# key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(DSRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(DSRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==4){/*Is a E key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(ERgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(ERgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==5){/*Is a F key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(FRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(FRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==6){/*Is a F# key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(FSRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(FSRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==7){/*Is a G key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(GRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(GRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==8){/*Is a G# key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(GSRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(GSRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==9){/*Is a A key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(ARgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(ARgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==10){/*Is a A# key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(ASRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(ASRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
		if(n%12==11){/*Is a B key*/
			KeyRgn[n]=NewRgn();OpenRgn();FrameRgn(BRgn[0]);CloseRgn(KeyRgn[n]);
			OffsetRgn(BRgn[0],OCTAVEWIDTH,0);
		}/*end if*/
	
	}/*end for*/
}


WhiteKeyDown()
{
}
BlackKeyDown()
{
}

Check_KeyRgn(pt)
Point	pt;
{
	int	n;
	Rect	wkeyRect,bkeyRect;
	GrafPtr	GraphicsPort;
	int		keyWidth;
	int		leftk,rightk,topk,bottomk;

	GetPort(&GraphicsPort);
	
/*	WhiteKeyDown();*/
	keyWidth=KEYWIDTH;
	leftk=GraphicsPort->portRect.left;
	rightk=keyWidth;
	topk=GraphicsPort->portRect.bottom-KEYHEIGHT;
	bottomk=GraphicsPort->portRect.bottom;
	SetRect(&wkeyRect,leftk,topk,rightk,bottomk);
	for(n=0;n<61;n++){
		if((n%12==0)||(n%12==2)||(n%12==4)||(n%12==5)||
			(n%12==7)||(n%12==9)||(n%12==11)){
			if(PtInRgn(pt,KeyRgn[n])) {
			
	/*		InvertRgn(KeyRgn[n]);*/
			NoteOn (SerialPort,0x90,n+36,64);		
				if((n%12==0)||(n%12==5))
					if((n==60))
						DisplaythePict(HI_C_KEY_DN,wkeyRect);
					else DisplaythePict(CF_KEY_DN,wkeyRect);
				else if((n%12==2)||(n%12==7)||(n%12==9))
					DisplaythePict(DGA__KEY_DN,wkeyRect);
				else if((n%12==4)||(n%12==11))
					DisplaythePict(EB__KEY_DN,wkeyRect);
		
				while(StillDown()){/*track mouse*/}
					NoteOn (SerialPort,0x90,n+36,0);
					if((n%12==0)||(n%12==5))
					if((n==60))
						DisplaythePict(HI_C_KEY_UP,wkeyRect);
					else DisplaythePict(CF_KEY_UP,wkeyRect);
				else if((n%12==2)||(n%12==7)||(n%12==9))
					DisplaythePict(DGA__KEY_UP,wkeyRect);
				else if((n%12==4)||(n%12==11))
					DisplaythePict(EB__KEY_UP,wkeyRect);
			return;
			}/*end if PtInRgn*/
			OffsetRect(&wkeyRect,keyWidth-1,0);
		}/*end if a white key*/
	}/*end for n white key*/


	
	/*Check Black Keys*/
/*	BlackKeyDown();*/
	keyWidth=BLKKEYWIDTH;
	leftk=GraphicsPort->portRect.left+BLKOFFSET;
	rightk=keyWidth+BLKOFFSET;
	topk=GraphicsPort->portRect.top;
	bottomk=GraphicsPort->portRect.top+BLKKEYHEIGHT;
	SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
	for(n=1;n<61;n+=12){/*C SHARP*/
		if(PtInRgn(pt,KeyRgn[n])) {
			NoteOn (SerialPort,0x90,n+36,64);
			DisplaythePict(137,bkeyRect);
			while(StillDown()){/*track mouse*/}
			NoteOn (SerialPort,0x90,n+36,0);
			DisplaythePict(138,bkeyRect);
			return;
			}/*end if PtInRgn*/
	OffsetRect(&bkeyRect,OCTAVEWIDTH,0);
	}/*end for n blackkey*/

	SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
	OffsetRect(&bkeyRect,KEYWIDTH-1,0);
	for(n=3;n<61;n+=12){/*D SHARP*/
		if(PtInRgn(pt,KeyRgn[n])) {
			NoteOn (SerialPort,0x90,n+36,64);
			DisplaythePict(137,bkeyRect);
			while(StillDown()){/*track mouse*/}
			NoteOn (SerialPort,0x90,n+36,0);
			DisplaythePict(138,bkeyRect);
			return;
			}/*end if PtInRgn*/
		OffsetRect(&bkeyRect,OCTAVEWIDTH,0);
	}/*end for n*/

	SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
	OffsetRect(&bkeyRect,SKIP_TO_F,0);
	for(n=6;n<61;n+=12){/*F SHARP*/
		if(PtInRgn(pt,KeyRgn[n])) {
			NoteOn (SerialPort,0x90,n+36,64);
			DisplaythePict(137,bkeyRect);
			while(StillDown()){/*track mouse*/}
			NoteOn (SerialPort,0x90,n+36,0);
			DisplaythePict(138,bkeyRect);
			return;
			}/*end if PtInRgn*/
		OffsetRect(&bkeyRect,OCTAVEWIDTH,0);
	}/*end for n*/

	SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
	OffsetRect(&bkeyRect,SKIP_TO_F+KEYWIDTH-1,0);
	for(n=8;n<61;n+=12){/*G SHARP*/
		if(PtInRgn(pt,KeyRgn[n])) {
			NoteOn (SerialPort,0x90,n+36,64);
			DisplaythePict(137,bkeyRect);
				while(StillDown()){/*track mouse*/}
			NoteOn (SerialPort,0x90,n+36,0);
			DisplaythePict(138,bkeyRect);
			return;
			}/*end if PtInRgn*/
		OffsetRect(&bkeyRect,OCTAVEWIDTH,0);
	}/*end for n*/

	SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
	OffsetRect(&bkeyRect,SKIP_TO_F+2*KEYWIDTH-2,0);
	for(n=10;n<61;n+=12){/*A SHARP*/
		if(PtInRgn(pt,KeyRgn[n])) {
			NoteOn (SerialPort,0x90,n+36,64);
			DisplaythePict(137,bkeyRect);
				while(StillDown()){/*track mouse*/}
			NoteOn (SerialPort,0x90,n+36,0);
			DisplaythePict(138,bkeyRect);
			return;
			}/*end if PtInRgn*/
		OffsetRect(&bkeyRect,OCTAVEWIDTH,0);
	}/*end for n*/
}

static Mouse (pt, t, mods)
Point	pt;
long	t;
int		mods;
{
	
		if(IsDefiningRgn){
			MakeRgn(pt,0,0);
		}	
		else{
			Check_KeyRgn(pt);
		}
}

KeysIdle()
{
	GrafPtr	TempPort;
	long	data;
	BYTE	vel,theKeyDown;
	static	BYTE	status;
	PORT	port;
	Point	pt;
	unsigned short count,start;
	short	i;
	long	longtemp;
	
	GetPort(&TempPort);
	Display_Mouse();
	/*Poll queue for note on MIDI data*/
	port = SerialPort;
	if((data = ((port == MODEM) ? RxMIDIA() : RxMIDIB()))!=0L){/*get first byte*/
		/*DBG"data=%lx\n",data);*/
		if((data&0x80)!=0x80){/*if not status, it is running data*/
			theKeyDown=(BYTE)data;/*got noteon since was not satatus byte*/
			/*DBG"running byte=%x\n",theKeyDown);*/
			start=2;/*just get velocity since already got key*/
			count=2;
			}
		else {/*is status*/
			status=(BYTE)(data&0xF0);
			/*DBG"first status byte=0x%x\n",status);*/
			count=messageSize(status);
			start=1;
			}
		/*get rest of data that is expected*/
		for(i=start;i<=count;++i){
			if(i==1){
				theKeyDown=SuckMIDI(SerialPort);
				/*DBG"theKeyDown=%x\n",theKeyDown);*/
			}
			else{
				vel=SuckMIDI(SerialPort);
				/*DBG"vel=0x%x\n",vel);*/
			}
			/*if(((theKeyDown-36)%12==0)||((theKeyDown-38)%12==0)||
				((theKeyDown-40)%12==0)||((theKeyDown-43)%12==0)
				||((theKeyDown-41)%12==0)||((theKeyDown-45)%12==0)||
				((theKeyDown-47)%12==0)||((theKeyDown-49)%12==0)){*/
				/*DBG"status=0x%x\n",status);*/
				if(status == 0x90)/*NON*/
					ShowMIDIKeys(theKeyDown-36,TRUE,FALSE);/*highlight key*/
				else if(status == 0x80)/*NOF*/
					ShowMIDIKeys(theKeyDown-36,FALSE,FALSE);/*unhighlight key*/
			/*}*//*end if white key*/
		}/*end for*/
		/*CR*/
	}/*end if not an empty queue*/
}/*end keys idle*/

static	DoWActivate(active)
Boolean	active;
{
	if(active){
		PrintWindow();
		FlushMIDI(SerialPort);
	}
}

static	DoWUpdate (resized)
Boolean	resized;
{
GrafPtr	GraphicsPort;
Rect	arect;
	GetPort(&GraphicsPort);
/*	EraseRect (&GraphicsPort->portRect);*/
/*	ClipRect(&windRect);*/
	DisplaythePict(CLAVIER,GraphicsPort->portRect);
/*	ClipRect(&aBigRect);*/
}


/************************Keyboard Window*************/
KeyWindInit()
{
Rect		keysRect,r, r2;
Str255		s;
extern	Rect	screen;
GrafPtr	GraphicsPort;
extern	DoWClose(),DoWClobber();
extern	int 		left,right,top,bottom;
int	lscreen,rscreen,tscreen,bscreen;

	lscreen=((left+right)/2)-(PICTWIDTH/2);
	rscreen=lscreen+PICTWIDTH;
	SetRect (&keysRect, left+35, bottom-PICTHEIGHT, left+PICTWIDTH+35,bottom);
	KeysWind = NewWindow (nil, &keysRect, "\pClavier", true,
				 altDBoxProc, -1L, true, nil);
	(void) SkelWindow (KeysWind,
				Mouse,		/* mouseclicks */
				DoKey,		/* key clicks */
				DoWUpdate,	/* updates */
				DoWActivate,		/* activate/deactivate events */
				DoWClose,	/* close window, remove from menu */
				DoWClobber,	/* dispose of window */
				KeysIdle,		/* idle proc */
				true);		/* irrelevant, since no idle proc */
	MakeKeysRgns();
}/*end windInit*/

ShowMIDIKeys(n,KeyDown,PlayIt)
int		n;
Boolean	KeyDown,PlayIt;
{
	Rect	wkeyRect,bkeyRect;
	GrafPtr	GraphicsPort;
	int		keyWidth;
	int		leftk,rightk,topk,bottomk;
	int		OctNum,offset;
	
	GetPort(&GraphicsPort);
	/*DBG"in ShowMIDIKeys\n");
	DBG"KeyDown is %x\n",KeyDown);
	DBG"KeyNum is %x\n",n);*/
	keyWidth=KEYWIDTH;
	leftk=GraphicsPort->portRect.left;
	rightk=keyWidth;
	topk=GraphicsPort->portRect.bottom-KEYHEIGHT;
	bottomk=GraphicsPort->portRect.bottom;
	SetRect(&wkeyRect,leftk,topk,rightk,bottomk);
	OctNum=n/12;
	/*DBG"OctNum=%d\n",OctNum);*/
	OffsetRect(&wkeyRect,OctNum*(keyWidth-1)*7,0);/*offset by octave*/
	switch(n%12){
		case	0:offset=0;break;
		case	2:offset=1;break;
		case	4:offset=2;break;
		case	5:offset=3;break;
		case	7:offset=4;break;
		case	9:offset=5;break;
		case	11:offset=6;break;
		default: break;
	}
	OffsetRect(&wkeyRect,(keyWidth-1)*offset,0);/*offset by note*/
	if((n%12==0)||(n%12==2)||(n%12==4)||(n%12==5)||
			(n%12==7)||(n%12==9)||(n%12==11)){
		if(KeyDown==TRUE){			
			if((n%12==0)||(n%12==5))
				if((n==60))
					DisplaythePict(HI_C_KEY_DN,wkeyRect);
				else
					DisplaythePict(CF_KEY_DN,wkeyRect);
			else if((n%12==2)||(n%12==7)||(n%12==9))
				DisplaythePict(DGA__KEY_DN,wkeyRect);
			else if((n%12==4)||(n%12==11))
				DisplaythePict(EB__KEY_DN,wkeyRect);
			if(PlayIt)	NoteOn (SerialPort,0x90,n+36,64);
		}	/*end if keydown true*/
		if(KeyDown==FALSE){			
			if((n%12==0)||(n%12==5))
				if((n==60))
					DisplaythePict(HI_C_KEY_UP,wkeyRect);
				else DisplaythePict(CF_KEY_UP,wkeyRect);
			else if((n%12==2)||(n%12==7)||(n%12==9))
				DisplaythePict(DGA__KEY_UP,wkeyRect);
			else if((n%12==4)||(n%12==11))
				DisplaythePict(EB__KEY_UP,wkeyRect);
			if(PlayIt)	NoteOn (SerialPort,0x80,n+36,64);
		}	/*end if keydown true*/
	}/*end if a white key*/

	/*Check Black Keys*/
	if((n%12==1)||(n%12==3)||(n%12==6)||(n%12==8)||(n%12==10)){
		keyWidth=BLKKEYWIDTH;
		leftk=GraphicsPort->portRect.left+BLKOFFSET;
		rightk=keyWidth+BLKOFFSET;
		topk=GraphicsPort->portRect.top;
		bottomk=GraphicsPort->portRect.top+BLKKEYHEIGHT;
	
		SetRect(&bkeyRect,leftk,topk,rightk,bottomk);
		OffsetRect(&bkeyRect,OCTAVEWIDTH*(n/12),0);
		switch(n%12){
			case	1:break;
			case	3:OffsetRect(&bkeyRect,KEYWIDTH-1,0);break;
			case	6:OffsetRect(&bkeyRect,SKIP_TO_F,0);break;
			case	8:OffsetRect(&bkeyRect,SKIP_TO_F+KEYWIDTH-1,0);break;
			case	10:OffsetRect(&bkeyRect,SKIP_TO_F+2*KEYWIDTH-2,0);break;
			default:break;
		}
		if(KeyDown==TRUE){
			DisplaythePict(137,bkeyRect);
			if(PlayIt)	NoteOn (SerialPort,0x90,n+36,64);
		}
		else{
			DisplaythePict(138,bkeyRect);
			if(PlayIt)	NoteOn (SerialPort,0x80,n+36,64);
		}
	}/*end if black key*/
}


