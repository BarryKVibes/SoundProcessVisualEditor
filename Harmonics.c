/*Wave Parameters routines*/
/*Harmonics.c by Barry Kirsch 4/16/90*/
#include <stdlib.h>/*needed for malloc*/
#include"SP.h"
#include <math.h>
#define	LOC						1009
#define	STEP					5
#define	VERT					1
#define	HOR						2
#define	HARMONICS_DIALOG		154
#define	TEN_SLIDER_PICT			160
#define	OK_ITEM					1
#define	CANCEL_ITEM				2
#define	REVERT_ITEM				3
#define	HARMONICS_USR_ITEM		4
#define	HLEVEL_ED1				7	/*Harmonic Level 1*/
#define	GRAPH_USR_ITEM			18
#define	CALCULATE_BUT			19	/*Calculate Wave*/
#define	SLIDER_H_OFFSET			28 /*#of pixels*/
#define	SLIDER_BKGD_PICT		144
#define	SLIDER_PICT				145
#define	PICT_RECT_EXTENSION		7
#define	NEW_DATA				1
#define	OLD_DATA				2
/*------------Harmonics Globals----------*/
double	maxValue,*HarmonicWave;/*Use malloc*/
pascal 	void 		DrawHarmonics ();
pascal 	void 		DrawWave ();
		DialogPtr	HarmonicsDlg;
		DialogPtr	EditHarmonics();
		int			HarmonicLevel[11],OrigHarmonicLevel[11];
		Rect		SliderBkgdRect[11],tempSliderBkgdRect[11];/*Harmonic Slider Background*/
		Rect		SliderRect[11],tempSliderRect[11];
/*------------External Variables----------*/
extern	int			*ReadParameter();
extern	int			*ParmData;
extern	int			ConnectStatus;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	GrafPtr 	NewOffPort ();
extern	Boolean		IsDefiningRgn,IsFirstPoint;
extern	int			SendOnlyOnOK;
extern	int			Patch[6];
extern	int			WhichSplit;

static	Close ()
{
GrafPtr		thePort;

	GetPort(&thePort);
	SkelRmveWind ((WindowPtr) thePort);
}


static	Clobber ()
{
	DialogPtr	theDialog;
	extern	MenuHandle	HarmonicsQuickiesMenu;

	GetPort (&theDialog);
	SkelRmveMenu(HarmonicsQuickiesMenu);
	HarmonicsDlg=nil;
	DisposDialog (theDialog);
	free(HarmonicWave);
}

static	HarmonicsEvent (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt,newPt;
	char		str[255];
	int			theNum,n,temp;
	short		type;
	Rect		box;
	Handle		itemHandle;
	int			itemType;
	Rect		itemRect;
	GrafPtr		myOffPort;
	Rect		OffRect;
/*---------------*/
	GetPort (&thePort);
	GetDItem(HarmonicsDlg, HARMONICS_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
	switch (item)
	{
		case OK_ITEM:
			/*get which wave was selected*/
			SendHarmonicsParmsToMirage();
			CalculateWave();
			SkelRmveDlog(thePort);
		break;
		case 2:/*Cancel item*/
			for(n=0;n<11;++n){
				HarmonicLevel[n]=OrigHarmonicLevel[n];
			}
			SendHarmonicsParmsToMirage();
			SkelRmveDlog(thePort);
		break;
		case 3:/*Revert item*/
			for(n=0;n<11;++n){
				temp=HarmonicLevel[n];
				HarmonicLevel[n]=OrigHarmonicLevel[n];
				OrigHarmonicLevel[n]=temp;
			}
			SendHarmonicsParmsToMirage();
			/*Now Update screen USER ITEM and edit Items*/
			RestoreHarmonicsEditItems();
		break;
		case	HLEVEL_ED1:/*7*/
		case	HLEVEL_ED1+1:
		case	HLEVEL_ED1+2:
		case	HLEVEL_ED1+3:
		case	HLEVEL_ED1+4:
		case	HLEVEL_ED1+5:
		case	HLEVEL_ED1+6:
		case	HLEVEL_ED1+7:
		case	HLEVEL_ED1+8:
		case	HLEVEL_ED1+9:
		case	HLEVEL_ED1+10:/*18*/
			GetDText (thePort, item, str);
			PtoCstr(str);
			theNum=StringToNums(str);
			CtoPstr(str);
			if((theNum>=0)&&(theNum<=63)){
				HarmonicLevel[item-HLEVEL_ED1]=theNum;
				if(!SendOnlyOnOK){
					if((item-HLEVEL_ED1)<10){
						WriteParameter(21+item-HLEVEL_ED1,
							HarmonicLevel[item-HLEVEL_ED1]);
					}
					else{
						WriteParameter(19,HarmonicLevel[10]);
					}
				}
				UpdateHarmonics(item-HLEVEL_ED1);/*DrawHarmonics routine*/
			}/*if in range*/
		break;
		case	HARMONICS_USR_ITEM:
			GetMouse(&pt);
			if(IsDefiningRgn){
				MakeRgn(pt,0,0);
			}	
			else{
				for(n=0;n<11;++n){
					if(PtInRect(pt,&SliderBkgdRect[n])){
						HideCursor();
						while(StillDown()){
							GetMouse(&newPt);
							if(newPt.v!=pt.v){
								HarmonicLevel[n]=63-
									(pt.v-itemRect.top)+5;
								PutInRange(&HarmonicLevel[n],0,63);
								sprintf(str,"%d",HarmonicLevel[n]);
								CtoPstr(str);
								SetDText (HarmonicsDlg, HLEVEL_ED1+n, str);
								PtoCstr(str);
							}
							if(newPt.v!=pt.v){
								pt.v=newPt.v;
								UpdateHarmonics(n+1);
							}
						}/*end while*/
						UpdateHarmonics(n+1);
						ShowCursor();
						SendHarmonicsParmsToMirage();
						break;
					}/*end if in SliderBkgdRect*/
				}/*end for n*/
			}/*end else not defining region*/
		break;
		case	CALCULATE_BUT:
			CalculateWave();/*This is a SP command (see MIDI Data.c)*/
			UpdateWave(NEW_DATA);
		break;
		default:
		break;
	}/*end sw item hit*/
}

pascal void DrawWave (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateWave(OLD_DATA);
}
UpdateWave(New_Old)
int	New_Old;
{
	
/*0000 003E 007D 00BB 00F8 0135 0170 01A9 01E1 0217 024B 027D 
  02AC 02D8 0302 0329 034C 036C 0388 03A1 03B7 03C8 03D6 03E0
  03E6 03E8 03E6 03E0 03D6 03C8 03B7 03A1 0388 036C 034C 0329 
  0302 02D8 02AC 027D 024B 0217 01E1 01A9 0170 0135 00F8 00BB 
  007D 003E 0000 FFC2 FF83 FF45 FF08 FECB FE90 FE57 FE1F FDE9 
  FDB5 FD83 FD54 FD28 FCFE FCD7 FCB4 FC94 FC78 FC5F FC49 FC38 
  FC2A FC20 FC1A FC18 FC1A FC20 FC2A FC38 FC49 FC5F FC78 FC94 
  FCB4 FCD7 FCFE FD28 FD54 FD83 FDB5 FDE9 FE1F FE57 FE90 FECB 
  FF08 FF45 FF83 FFC2*/	
	Handle	itemHandle;
	int		itemType,n,startHarmonic,endHarmonic;
	Rect	itemRect,OffRect,PictRect,tempRect,tempPictRect;
	GrafPtr	thePort,myOffPort;
	extern	PicHandle		thePicture;
	int		l,t,r,b,y;
	double	arg;
	int		HarmNum;
	Handle	SineHandle[10];
	Ptr		SinePtr[10];
	int		*SineTable[10];
	char	str[255];
	
	GetPort(&thePort);
	GetDItem(HarmonicsDlg, GRAPH_USR_ITEM, &itemType,&itemHandle,&itemRect);
	l=itemRect.left;t=itemRect.top;r=itemRect.right;b=itemRect.bottom;
	
	WaitCursor();
	EraseRect(&itemRect);
	FrameRect(&itemRect);
	MoveTo(l,(b-t)/2);
	LineTo(r,(b-t)/2);
	if(New_Old==NEW_DATA){
		maxValue=0.0;
		HarmNum=0;
		arg=2.0*PI/(r-l);
		for(HarmNum=0;HarmNum<10;++HarmNum){
			/*Table good to 3 decimal points, seems good enough*/
			/*Get the handle to each HTBL resource which holds the sin tables*/
			if((SineHandle[HarmNum]=(Handle) GetResource('HTBL',101+HarmNum))!=NIL){
				/*Get the pointer that is held in the handle*/
				SinePtr[HarmNum]=(*SineHandle[HarmNum]);
				/*Type cast generic pointer to a 'Pointer to an Integer*/
				/*This way we can address the array in a normal manner
					or use pointer arithmetic*/
				SineTable[HarmNum]=(int *)SinePtr[HarmNum];
			}
			else{
				sprintf(str,"Error getting HTBL Resource ID=%d",101+HarmNum);
				DoError(str);
			}
		}	
		for(n=0;n<=(r-l)/2;++n){
			if((n%10)==0)	AnimateCursor(200,205);
			HarmonicWave[n]=0.0;
			for(HarmNum=0;HarmNum<10;++HarmNum){
				HarmonicWave[n]+=(HarmonicLevel[HarmNum]/63000.0)*
								(double)(SineTable[HarmNum][n])/*/1000.0*/;
			}
			HarmonicWave[(r-l)-n]=-HarmonicWave[n];/*since odd symmetric*/
			if(HarmonicWave[n]>maxValue)	maxValue=HarmonicWave[n];
		}
	}
	MoveTo(l,(b-t)/2);
	for(n=0;n<r-l;++n){
		y=((b-t)/2)-((b-t)/2)*HarmonicWave[n]/maxValue;
		MoveTo(l+n,y);
		LineTo(l+n,y);
	}
	InitCursor();
}

pascal void DrawHarmonics (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateHarmonics(0);
}

UpdateHarmonics(WhichHarmonic)
int	WhichHarmonic;/*0 means all,10 is Wave Amplitude*/
{
	Handle	itemHandle;
	int		itemType,n,startHarmonic,endHarmonic;
	Rect	itemRect,OffRect,PictRect,tempRect,tempPictRect;
	GrafPtr	thePort,myOffPort;
	extern	PicHandle		thePicture;

	GetPort(&thePort);
	GetDItem(HarmonicsDlg, HARMONICS_USR_ITEM, &itemType,&itemHandle,&itemRect);			
	
	thePicture = GetPicture(SLIDER_BKGD_PICT);
	HLock(thePicture);
	PictRect.left=0;
	PictRect.top=0;
	PictRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left;
	PictRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top;
	HUnlock(thePicture);

	OffRect.left=0;
	OffRect.top=0;
	OffRect.right=PictRect.right-PictRect.left+PICT_RECT_EXTENSION;
	OffRect.bottom=PictRect.bottom-PictRect.top;
			
	if(WhichHarmonic==0){ startHarmonic=0;endHarmonic=10;}
	else{ startHarmonic=WhichHarmonic-1;endHarmonic=WhichHarmonic-1;}

	for(n=startHarmonic;n<=endHarmonic;++n){
		myOffPort = NewOffPort (OffRect);
		SetPort(myOffPort);/*draw to offscreen*/
		DisplaythePict(SLIDER_BKGD_PICT,PictRect);
		tempRect=SliderRect[0];
		OffsetRect(&tempRect,0,63-HarmonicLevel[n]);
		DisplaythePict(SLIDER_PICT,tempRect);
		SetPort(thePort);
		/*copy from offscreen to theDialog port*/
		tempPictRect=PictRect;
		OffsetRect(&tempPictRect,SLIDER_H_OFFSET*n,0);
		tempPictRect.right+=PICT_RECT_EXTENSION;
		CopyBits(&myOffPort->portBits,&thePort->portBits,
			&OffRect,&tempPictRect,srcCopy,nil);
		DisposeOffPort (myOffPort);
	}/*end for*/
}

GetHarmonicsInfo()
{
	int	n;
	
	/*get the Harmonics values from the Mirage*/
	for(n=0;n<10;++n){
		if(PARM_NOT_NULL(n+21))
			HarmonicLevel[n]=ParmData[0];
		/*Store current values in case CANCEL is pressed*/
		OrigHarmonicLevel[n]=HarmonicLevel[n];
	}
	if(PARM_NOT_NULL(19))
		HarmonicLevel[10]=ParmData[0];/*Wave Amplitude*/
	OrigHarmonicLevel[10]=HarmonicLevel[10];
}

DialogPtr EditHarmonics(x,y)
int	x,y;
{
	short	type;
	Rect	box;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	char	theStr[255];
	int		l,t,r,b,n;
	
	if(HarmonicsDlg==nil){/*only create if it doesn't exist*/
		if (!(HarmonicWave = (double *)malloc(150*sizeof(double)))){
			DoError("The HarmonicWave is too big to load.");
		}
		HarmonicsDlg = GetNewDialog (HARMONICS_DIALOG, nil, -1L);	
		SetDProc (HarmonicsDlg, HARMONICS_USR_ITEM, DrawHarmonics);
		SetDProc (HarmonicsDlg, GRAPH_USR_ITEM, DrawWave);
		GetDItem(HarmonicsDlg, HARMONICS_USR_ITEM, &itemType,&itemHandle,&itemRect);

		DefineSliderRegions();

		if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
			if(PARM_NOT_NULL((2*WhichSplit)+1))
				Patch[WhichSplit]=ParmData[0];
			WriteParameter(54,Patch[WhichSplit]);
			GetHarmonicsInfo();/*read from mirage, current parms*/
		}
		for(n=0;n<11;++n){
			sprintf(theStr,"%d",HarmonicLevel[n]);
			CtoPstr(theStr);
			SetDText (HarmonicsDlg, HLEVEL_ED1+n, theStr);
			PtoCstr(theStr);
		}
		SelIText(HarmonicsDlg,HLEVEL_ED1,0,100);	
		SetWTitle(HarmonicsDlg,"\pHarmonics Parameters");
		(void) SkelDialog (HarmonicsDlg, HarmonicsEvent, Close, Clobber);
		
		MoveWindowToLOC (HarmonicsDlg, x, y, false,LOC);
		ShowWindow(HarmonicsDlg);/*make it visible*/
		return (HarmonicsDlg);
	}/*if dlog DNE*/
	else{/*already exists*/
		SelectWindow(HarmonicsDlg);
	}
}

RestoreHarmonicsEditItems()
{
	char	str[255];
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	int		n;
/*---------------*/
	GetDItem(HarmonicsDlg, HARMONICS_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
	for(n=0;n<11;++n){
		sprintf(str,"%d",HarmonicLevel[n]);
		CtoPstr(str);
		SetDText (HarmonicsDlg, HLEVEL_ED1+n, str);
		PtoCstr(str);
	}
	/*Restore UsrItem*/
	InvalRect(&itemRect);
}


SendHarmonicsParmsToMirage()
{
	int	n;
	/*get the Harmonics values from the Mirage*/
	for(n=0;n<10;++n){
		WriteParameter(21+n,HarmonicLevel[n]);
	}
	WriteParameter(19,HarmonicLevel[10]);
}

StuffHarmonicsParms(h0,h1,h2,h3,h4,h5,h6,h7,h8,h9)
int	h0,h1,h2,h3,h4,h5,h6,h7,h8,h9;
{
	HarmonicLevel[0]=h0;
	HarmonicLevel[1]=h1;
	HarmonicLevel[2]=h2;
	HarmonicLevel[3]=h3;
	HarmonicLevel[4]=h4;
	HarmonicLevel[5]=h5;
	HarmonicLevel[6]=h6;
	HarmonicLevel[7]=h7;
	HarmonicLevel[8]=h8;
	HarmonicLevel[9]=h9;
	/*Now Update screen USER ITEM and edit Items*/
	SendHarmonicsParmsToMirage();
	RestoreHarmonicsEditItems();
}

DoHarmonicsFilter(theEvent)
EventRecord	*theEvent;
{
	int	evtMods,what,theKey;
	
	evtMods = theEvent->modifiers;/*I did this*/
	what = theEvent->what;
	theKey = theEvent->message & charCodeMask;
	if((what == keyDown || what == autoKey)){
		if((theKey>='0'&&theKey<='9')||/*allow numbers*/
			(theKey==0x0d)||(theKey==0x08)||/*return,Backspace*/
			(theKey==0x03)||(theKey==0x09)){/*enter,tab*/
			return false;
		}
		else{
			SysBeep(1);
			return true;/*don't allow any other keys*/
		}
	}
	return false;/*allow other events*/
}

DefineSliderRegions()
{
	int	n;
	Rect	PictRect;
	
	SetRect(&SliderBkgdRect[0],0,0,23,82);
	for(n=0;n<10;++n){
		SliderBkgdRect[n+1]=SliderBkgdRect[n];
		OffsetRect(&SliderBkgdRect[n+1],SLIDER_H_OFFSET,0);
	}
	
	thePicture = GetPicture(SLIDER_PICT);
	HLock(thePicture);
	PictRect.left=1;
	PictRect.top=4;
	PictRect.right=(**thePicture).picFrame.right-
							(**thePicture).picFrame.left+1;
	PictRect.bottom=(**thePicture).picFrame.bottom-
							(**thePicture).picFrame.top+4;
	HUnlock(thePicture);

	SliderRect[0]=PictRect;
	for(n=1;n<11;++n){
		OffsetRect(&PictRect,SLIDER_H_OFFSET,0);
		SliderRect[n]=PictRect;
	}
}

DoHarmonicsQuickies(item)
{
	int	i;
	
	/*From Musical Applications of Microprocessors page 86*/
	switch (item) {			
		case 1:/*Ramp Up Wave*/
			StuffHarmonicsParms(63,32,21,16,13,10,9,8,7,6);
		break;
		case 2:/*Triangle Wave*/
			StuffHarmonicsParms(63,0,7,0,3,0,1,0,0,0);
		break;
		case 3:/*Square Wave*/
			StuffHarmonicsParms(63,0,21,0,13,0,9,0,7,0);
		break;
		case 4:/*10% Pulse Wave*/
			StuffHarmonicsParms(63,60,55,49,41,32,23,14,7,0);
		break;
		case 5:/*Sine Wave*/
			StuffHarmonicsParms(63,0,0,0,0,0,0,0,0,0);
		break;
		default:
		break;
	}/*end sw*/	
}/*DoHarmonicsQuickies*/
