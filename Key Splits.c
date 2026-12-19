/*Key Splits.c-Barry Kirsch 11/8/89*/
#include"SP.h"
#include"Arch Defines.h"
#define	LOC				1010
#define	FUDGE			0
#define	OK				1
#define	CANCEL			2
#define	REVERT_BUT		3
#define	KEYSPLIT_USR	4
#define	TOPKEY_ED		6
#define	TOPKEY_ARW_USR	7
#define	RAD1_ITEM		8
#define	RAD2_ITEM		9
#define	CHECK1_ITEM		10
#define	KEYS_DLOG		149
#define	KEY_HEIGHT		10
#define	SQR_OFFSET		10
#define	SLIDER_OFFSET	28
#define	RECT_HEIGHT		30
#define	HEXDISP			1			
#define	MIDINOTE		2		
#define	KEYWIDTH		5	
/*#define	KEYSPLIT_USR	13*/
#define	PROG_ED			5
#define	PROG_ARW_USR	14
#define	PATCH_ED		7
#define	PATCH_NAME_ED	9
#define	PATCH_ARW_USR	15*/
/*-----------------------Prototypes-----------------------*/
extern	int			*ReadParameter();
extern	int			*ParmData;
int	*ReadProgramParms();

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	int 		left,right,top,bottom;
extern	Boolean		IsDefiningRgn,IsFirstPoint;
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/
extern	Rect		WhichSplitRect[6];
extern	WindowPtr	PaletteWind;
extern	DialogPtr	EnvDlg[3];	
extern	Rect		aBigRect;
extern	int			SendOnlyOnOK;
		DialogPtr	SplitDlg;
		DialogPtr	tempPort;
		DialogPtr	MakeSplitDlg();
pascal void 		RedrawSplits ();
pascal void 		RedrawArrows ();
extern	int			TopKey[6];
extern	int			Patch[6];
extern	int			Program;/*SP program 1-32*/
extern	int			WhichSplit;
		Point		OldPt;
		int			OrigPatch[6],OrigTopKey[6];
		int			TopKeyDisp;
		Handle		TopKeyCheck;
		Boolean		MirageSetsTopKey=FALSE;
extern	int			ConnectStatus;
		Rect		SplitRect[6];
extern	PicHandle	thePicture;
		Rect		KeysPictRect;
extern	GrafPtr NewOffPort ();

static	Event (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt;
	short		type;
	char		progtext[255],patchtext[255],topkeytext[255],tempText[255];
	int			patch,topkey,temp;
	Handle		itemHandle[10];
	int			itemType;
	Rect		box,itemRect[10];
	char		str[255];

	GetMouse(&pt);
	GetPort (&theDialog);
	GetDItem(theDialog, KEYSPLIT_USR, &itemType,
							&itemHandle[1],&itemRect[1]);
	GetDItem(theDialog, TOPKEY_ARW_USR, &itemType,
							&itemHandle[4],&itemRect[4]);
	GetDItem(theDialog, CHECK1_ITEM, &itemType,
							&itemHandle[5],&itemRect[5]);
	GetDItem(theDialog, RAD1_ITEM, &itemType,
							&itemHandle[6],&itemRect[6]);
	GetDItem(theDialog, RAD2_ITEM, &itemType,
							&itemHandle[7],&itemRect[7]);
	switch (item)
	{
		case OK:
			if(theDialog==SplitDlg){
			}
			SkelRmveDlog(theDialog);
		break;
		case CANCEL:
			TopKey[WhichSplit]=OrigTopKey[WhichSplit];
			Patch[WhichSplit]=OrigPatch[WhichSplit];
			WriteParameter((WhichSplit*2),OrigTopKey[WhichSplit]);
			WriteParameter((WhichSplit*2)+1,OrigPatch[WhichSplit]);			
			SkelRmveDlog(theDialog);
		break;
		case REVERT_BUT:
			temp=TopKey[WhichSplit];
			TopKey[WhichSplit]=OrigTopKey[WhichSplit];
			OrigTopKey[WhichSplit]=temp;

			temp=Patch[WhichSplit];
			Patch[WhichSplit]=OrigPatch[WhichSplit];
			OrigPatch[WhichSplit]=temp;
			
			WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
			WriteParameter((WhichSplit*2)+1,Patch[WhichSplit]);			
			RestoreSplitItems();
		break;
		case	RAD1_ITEM:/*MIDI NOTE DISPLAY*/
			if(TopKeyDisp==HEXDISP){
				SetCtlValue(itemHandle[6],1);/*set midi note*/
				SetCtlValue(itemHandle[7],0);
				TopKeyDisp=MIDINOTE;
				sprintf(str,"%d",TopKey[WhichSplit]);
				CtoPstr(str);
				SetDText (theDialog, TOPKEY_ED, str);
				PtoCstr(str);
			}	
		break;
		case	RAD2_ITEM:/*HEXDISP Radio button*/
			if(TopKeyDisp==MIDINOTE){
				SetCtlValue(itemHandle[6],0);
				SetCtlValue(itemHandle[7],1);
				TopKeyDisp=HEXDISP;	
				sprintf(str,"%x",TopKey[WhichSplit]);
				CtoPstr(str);
				SetDText (theDialog, TOPKEY_ED, str);
				PtoCstr(str);
			}
		break;
		case CHECK1_ITEM:
			if(MirageSetsTopKey == TRUE){
				SetCtlValue(itemHandle[5],0);
				MirageSetsTopKey=FALSE;	
			}		
			else{
				SetCtlValue(itemHandle[5],1);
				MirageSetsTopKey=TRUE;			
			}
		break;
		case KEYSPLIT_USR:
			Follow_Split_Markers(pt);
			if(!SendOnlyOnOK){
				WriteParameter(WhichSplit*2,TopKey[WhichSplit]);
			}
		break;
		case TOPKEY_ARW_USR:
			if(pt.v<=(itemRect[4].bottom-
					(itemRect[4].bottom-itemRect[4].top)/2)){/*up*/
				TopKey[WhichSplit]++;
				if(TopKey[WhichSplit]<=0x60){
					if(!SendOnlyOnOK){
					WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
					}
					if(TopKeyDisp==HEXDISP){
						sprintf(str,"%x",TopKey[WhichSplit]);
					}
					else{
						sprintf(str,"%d",TopKey[WhichSplit]);
					}
					CtoPstr(str);
					SetDText (theDialog, TOPKEY_ED, str);
					PtoCstr(str);
					SelIText(theDialog,TOPKEY_ED,0,100);
					InvalRect(&itemRect[1]);
				}
				else TopKey[WhichSplit]=0x60;
			}
			if(pt.v>(itemRect[4].bottom-
					(itemRect[4].bottom-itemRect[4].top)/2)){/*down*/
				TopKey[WhichSplit]--;
				if(TopKey[WhichSplit]>=1){
					if(!SendOnlyOnOK){
					WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
					}
					if(TopKeyDisp==HEXDISP){
						sprintf(str,"%x",TopKey[WhichSplit]);
					}
					else{
						sprintf(str,"%d",TopKey[WhichSplit]);
					}
					CtoPstr(str);
					SetDText (theDialog, TOPKEY_ED, str);
					PtoCstr(str);
					SelIText(theDialog,TOPKEY_ED,0,100);
					InvalRect(&itemRect[1]);
				}
				else TopKey[WhichSplit]=1;
			}

		break;
		case TOPKEY_ED:
			GetDText (theDialog, TOPKEY_ED, topkeytext);
			PtoCstr(topkeytext);
		/*	DBG"the topkey =%s\n",topkeytext);*/
			if(TopKeyDisp==HEXDISP){
				topkey=HexStrToNum(topkeytext);
			}
			else {
				topkey=atoi(topkeytext);			
			}
			if((topkey>=0)&&(topkey<=0x7f)){
				TopKey[WhichSplit]=topkey;
				InvalRect(&itemRect[1]);
				if(!SendOnlyOnOK){
				WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
				}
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
extern	MenuHandle	SplitQuickiesMenu;

	GetPort (&theDialog);
	SkelRmveMenu (SplitQuickiesMenu);
	SplitDlg=nil;
	DisposDialog (theDialog);
}

RestoreSplitItems()
{
	char	str[255];
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	GrafPtr	tempPort;
/*---------------*/
	if(SplitDlg!=nil){
		DBG"In RestoreSplitItems\n");
		WaitCursor();
		/*DBG"before GetDItem KEYSPLIT_USR\n");*/
		GetPort(&tempPort);
		SetPort(SplitDlg);
		GetDItem(SplitDlg, KEYSPLIT_USR, &itemType,
								&itemHandle,&itemRect);
		if(TopKeyDisp==HEXDISP){
			sprintf(str,"%x",TopKey[WhichSplit]);
		}
		else{
			sprintf(str,"%d",TopKey[WhichSplit]);
		}
		CtoPstr(str);
		SetDText (SplitDlg, TOPKEY_ED, str);
		PtoCstr(str);
		
		/*Restore UsrItem*/
		InvalRect(&itemRect);
		InitCursor();	
		SetPort(tempPort);
	}/*end if !=nil*/
}

/*This code will be better when I find a way to find out what the 
	current program is on the Mirage.  I could have the user NOT 
	touch the Mirage keypad, and only make program changes from 
	this application ONLY.  That way I can keep track of the 
	current program in Mirage memory.*/
	
GetSplitInfo()
{
	int	i;

	WaitCursor();
	DBG"In getsplit info\n");
	for(i=0;i<6;i++){
		if(PARM_NOT_NULL((2*i)+1))	Patch[i]=ParmData[0];
		if(PARM_NOT_NULL((2*i)))	TopKey[i]=ParmData[0];
		/*Store current values in case CANCEL is pressed*/
		OrigPatch[i]=Patch[i];
		OrigTopKey[i]=TopKey[i];
		/*GetPatchParms(thePatch,Name);*/
	}
}	

DoSplitIdle()
{
	long	input;
	char	str[255];
	DialogPtr	theDialog;
	Handle		itemHandle;
	int			itemType;
	Rect		box,itemRect;

	GetPort (&theDialog);
	GetDItem(theDialog, KEYSPLIT_USR, &itemType,
							&itemHandle,&itemRect);

	if(MirageSetsTopKey==TRUE){
		input = ((SerialPort == MODEM) ? RxMIDIA() : RxMIDIB());
		if((input&0xFF)==0x90){
			input = ((SerialPort == MODEM) ? SuckMIDI(MODEM) : SuckMIDI(PRINTER));
			TopKey[WhichSplit]=input&0xFF;
			if(TopKeyDisp==HEXDISP){
				sprintf(str,"%x",TopKey[WhichSplit]);
			}
			else{
				sprintf(str,"%d",TopKey[WhichSplit]);
			}
			CtoPstr(str);
			SetDText (SplitDlg, TOPKEY_ED, str);
			PtoCstr(str);
			
			/*Restore UsrItem*/
			InvalRect(&itemRect);
			FlushMIDI(SerialPort);
			if(!SendOnlyOnOK){
			WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
			}
		}
	}
	else{
		FlushMIDI(SerialPort);
	}
}	

pascal void RedrawArrows (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	Rect	theRect;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	int		l,r,t,b;
	int		theSplit;
	PicHandle	thePicture;
	Rect	tempRect,picRect;

	switch(item){
		case	TOPKEY_ARW_USR:
			GetDItem(dlog, TOPKEY_ARW_USR, &itemType,&itemHandle,&itemRect);
			DisplaythePict(146,itemRect);
		break;
		default:break;
	}/*end sw*/
}
pascal void RedrawSplits (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateSplitPictures();
}

UpdateSplitPictures()
{
	GrafPtr	myOffPort,theDialog;
	Rect	theRect;
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	int		l,r,t,b;
	int		theSplit;
	PicHandle	thePicture;
	Rect	tempRect,picRect,OffRect;
	int		kbdwidth;
	
	GetPort (&theDialog);
	GetDItem(theDialog, KEYSPLIT_USR, &itemType,
							&itemHandle,&itemRect);

	thePicture = GetPicture(141);
	tempRect=(**thePicture).picFrame;

	OffRect.left=0;
	OffRect.top=0;
	OffRect.right=itemRect.right-itemRect.left;
	OffRect.bottom=itemRect.bottom-itemRect.top;

	l=OffRect.left;
	t=OffRect.top;
	r=OffRect.right;
	b=OffRect.bottom;
	/*DBG"OffRect (%d,%d,%d,%d)\n",l,t,r,b);*/

	picRect.left=l;
	picRect.bottom=b;
	picRect.top=b-(tempRect.bottom-tempRect.top);
	picRect.right=l+(tempRect.right-tempRect.left);

	myOffPort = NewOffPort (OffRect);

	SetPort(myOffPort);/*draw to offscreen*/
		DisplaythePict(141,picRect);
		tempRect=itemRect;
		FrameRect(&picRect);
	SetPort(theDialog);
	/*ClipRect(&itemRect);*/
	/*FIRST	DEFINE THE RECTS*/
	kbdwidth=r-l-(b-picRect.top-KEY_HEIGHT)-KEYWIDTH;
	for(theSplit=5;theSplit>=0;theSplit--){
SplitRect[theSplit].left=l+SLIDER_OFFSET-KEY_HEIGHT+SQR_OFFSET*theSplit;
SplitRect[theSplit].bottom=b-SLIDER_OFFSET-(SQR_OFFSET*theSplit);
SplitRect[theSplit].top=SplitRect[theSplit].bottom-RECT_HEIGHT;
SplitRect[theSplit].right=(int)(SplitRect[theSplit].left+
			(kbdwidth/61.0)*(TopKey[theSplit]-35));
/*DBG"l,picRect.top,r,b=(%d,%d,%d,%d)\n",l,picRect.top,r,b);*/
	}/*end for*/

	/*NOW DRAW THE RECTS*/
	/*Draw to offscreen bitmap*/
	SetPort(myOffPort);
	for(theSplit=5;theSplit>=0;theSplit--){
			EraseRect(&SplitRect[theSplit]);
			if(theSplit==WhichSplit){
				FillRect(&SplitRect[theSplit],ltGray);
			}
			FrameRect(&SplitRect[theSplit]);
	}
	SetPort(theDialog);
	/*copy from offscreen to theDialog port*/
	CopyBits(&myOffPort->portBits,&theDialog->portBits,
		&OffRect,&itemRect,srcCopy,nil);
	DisposeOffPort (myOffPort);
}

Follow_Split_Markers(pt)
Point	pt;
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	DialogPtr	theDialog;
	char	str[255];
	int		i,kbdwidth,WhichEnv;
	extern	Rect	WhichPatchRect[48];
	
	GetPort (&theDialog);
	GetDItem(theDialog, KEYSPLIT_USR, &itemType,
							&itemHandle,&itemRect);
	for(i=0;i<6;++i){/*Which SplitRect was hit (Check front to back)*/
		if(PtInRect(pt,&SplitRect[i])){
			if(i!=WhichSplit){/*if we hit a split other than current split*/
				SetPort(PaletteWind);
				InvertRect(&WhichSplitRect[i]);/*select new split*/
				InvertRect(&WhichSplitRect[WhichSplit]);/*de-select old split*/
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*deselect old*/
				WhichSplit=i;/*remember new split*/
				GetSplitInfo();/*get patch and topkey info for all splits*/
				/*DBG"Before WriteParameter Patch\n");*/
				WriteParameter(54,Patch[WhichSplit]);/*Set Patch Select*/
				InvertRect(&WhichPatchRect[Patch[WhichSplit]-1]);/*select new patch rect*/
				SetPort(theDialog);
				RestoreAllDialogs();
			}/*end if not already which split selected*/
		break;/*exit the for loop*/
		}/*if in a rect*/
	}/*end for*/
		
	while(StillDown()){
		if(pt.h<itemRect.left+SLIDER_OFFSET-KEY_HEIGHT+
									SQR_OFFSET*WhichSplit){
			pt.h=itemRect.left+SLIDER_OFFSET-KEY_HEIGHT+
									SQR_OFFSET*WhichSplit;
		}
		if(pt.h>=itemRect.right-SQR_OFFSET*(5-WhichSplit)-SQR_OFFSET){
			pt.h=itemRect.right-SQR_OFFSET*(5-WhichSplit)-SQR_OFFSET;
		}
		if(pt.h!=OldPt.h){	/*only update if topkey was changed*/
			SplitRect[WhichSplit].right=pt.h;/*1/31/90*/
			OldPt.h=pt.h;
			kbdwidth=KeysPictRect.right-KeysPictRect.left-
						(KeysPictRect.bottom-KeysPictRect.top-KEY_HEIGHT);
						/*DBG"kbdwidth=%d\n",kbdwidth);*/
		/*	TopKey[WhichSplit]=(pt.h-SQR_OFFSET*(WhichSplit+1))/
					(kbdwidth/61.0)+0x24;*/
			TopKey[WhichSplit]=(pt.h-SplitRect[WhichSplit].left)/
								(kbdwidth/60.0)+0x24;
		/*	DBG"TopKey[%d]=%x\n",WhichSplit,TopKey[WhichSplit]);*/
			if(TopKeyDisp==HEXDISP){
				sprintf(str,"%x",TopKey[WhichSplit]);
			}
			else{
				sprintf(str,"%d",TopKey[WhichSplit]);
			}
			CtoPstr(str);
			SetDText (theDialog, TOPKEY_ED, str);
			PtoCstr(str);
			UpdateSplitPictures();
		}
		GetMouse(&pt);
	}/*end while still down*/
	/*Send to Mirage*/
	if(!SendOnlyOnOK){
		WriteParameter((WhichSplit*2),TopKey[WhichSplit]);
	}
	ClipRect(&aBigRect);
	InvalRect(&itemRect);
}

DialogPtr MakeSplitDlg(x,y)
int	x,y;
{
	short	type;
	char	str[255];
	Handle		itemHandle[10];
	int			itemType;
	Rect		box,itemRect[10];
	GrafPtr		theDialog;
	
	if(SplitDlg==nil){
		TxMIDIA(0xC0);/*Program change on channel 1*/
		TxMIDIA(Program-1);/*The MIDI program*/
		thePicture = GetPicture(141);
		KeysPictRect=(**thePicture).picFrame;
		OrigTopKey[WhichSplit]=TopKey[WhichSplit];
		OrigPatch[WhichSplit]=Patch[WhichSplit];
	
		if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
			GetSplitInfo();
		}
		SplitDlg = GetNewDialog (KEYS_DLOG, nil, -1L);
		SetDProc (SplitDlg, KEYSPLIT_USR, RedrawSplits);
		SetDProc (SplitDlg, TOPKEY_ARW_USR, RedrawArrows);
		
		if(TopKeyDisp==HEXDISP){
				sprintf(str,"%x",TopKey[WhichSplit]);
		}
		else{
			sprintf(str,"%d",TopKey[WhichSplit]);
		}
		CtoPstr(str);
		SetDText (SplitDlg, TOPKEY_ED, str);
		PtoCstr(str);
		SelIText(SplitDlg,TOPKEY_ED,0,100);
		
		GetDItem(SplitDlg, RAD1_ITEM, &itemType,
							&itemHandle[1],&itemRect[1]);
		GetDItem(SplitDlg, RAD2_ITEM, &itemType,
							&itemHandle[2],&itemRect[2]);

		if(TopKeyDisp==HEXDISP){
			SetCtlValue(itemHandle[1],0);
			SetCtlValue(itemHandle[2],1);
		}	
		else {
			SetCtlValue(itemHandle[1],1);/*set midi note radio but*/
			SetCtlValue(itemHandle[2],0);
		}	
		(void) SkelDialog (SplitDlg, Event, Close, Clobber);
		MoveWindowToLOC (SplitDlg, x, y, false,LOC);
		ShowWindow(SplitDlg);/*make it visible*/
		return (SplitDlg );
	}/*end if it doesn't exist*/
	else{/*already exists, just bring up front*/
		SelectWindow(SplitDlg);
	}
}

DoKeySplitFilter(theEvent)
EventRecord	*theEvent;
{
	int	evtMods,what,theKey;
	
	evtMods = theEvent->modifiers;/*I did this*/
	what = theEvent->what;
	theKey = theEvent->message & charCodeMask;
	if((what == keyDown || what == autoKey)){
		if((theKey>='0'&&theKey<='9')/*allow numbers*/
			/*||(theKey==0x0d)||(theKey==0x03)*//*return,enter*/
			||(theKey==0x08)||(theKey==0x09)/*Backspace,tab*/){
			return false;
		}
		else if(TopKeyDisp==HEXDISP){
			if((theKey>='a'&&theKey<='f')||
				(theKey>='A'&&theKey<='F')){/*Hex Characters*/
				return false;
			}
		}
		else{
			SysBeep(1);
			return true;/*don't allow any other keys*/
		}
	}
	return false;/*allow other events*/
}