/*envelope routines*/
/*Envelopes.c by Barry Kirsch 10/10/89*/
#include"SP.h"
#include"Arch Defines.h"
#include<math.h>
#define		LOC			1017
/*------------Envelope Globals----------*/
pascal 	void 		DrawEnvelope ();
		DialogPtr	EnvDlg[3];
		DialogPtr	EditEnvelope();

/*------------External Variables----------*/
extern	int			*ReadParameter();
extern	int			*ParmData;
extern	int			ConnectStatus;
extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	GrafPtr 	NewOffPort ();
extern	Boolean		IsDefiningRgn,IsFirstPoint;
extern	int			TopKey[6];
extern	int			Patch[6];
extern	int			WhichSplit;
extern	int			SendOnlyOnOK;

/*array elements are [WhichEnv][WhichSplit]*/
int		Attack[3][6],Peak[3][6],Decay[3][6],Sustain[3][6];
int		Release[3][6],Decay_kbd[3][6],Peak_vs[3][6],Sustain_vs[3][6];
int		OrigAttack[3][6],OrigPeak[3][6],OrigDecay[3][6];
int		OrigSustain[3][6],OrigRelease[3][6],OrigDecay_kbd[3][6];
int		OrigPeak_vs[3][6],OrigSustain_vs[3][6];
int		TempAttack,TempPeak,TempDecay;
int		TempSustain,TempRelease,TempDecay_kbd;
int		TempPeak_vs,TempSustain_vs;


int		CopyA,CopyP,CopyD,CopyS,CopyR,CopyDK,CopyPV,CopySV;

Rect	A_Rect,D_Rect,R_Rect;/*used to drag end points*/
int		usrtop,usrleft,usrright,usrbottom;
int		Px,Ssx,Sfx,Rx;/*Ssx is start sustain x, Sfx is finish*/
int		Py,Sy,Ry;

static	Close ()
{
GrafPtr		thePort;

	GetPort(&thePort);
	SkelRmveWind ((WindowPtr) thePort);
}


static	Clobber ()
{
DialogPtr	theDialog;
extern	MenuHandle	AmpEnvQuickiesMenu,FiltEnvQuickiesMenu;

	GetPort (&theDialog);
	if(WhichEnvIsThis()==0||WhichEnvIsThis()==1){
		SkelRmveMenu (AmpEnvQuickiesMenu);
	}
	else if(WhichEnvIsThis()==2){
		SkelRmveMenu (FiltEnvQuickiesMenu);
	}
	EnvDlg[WhichEnvIsThis()]=nil;
	DisposDialog (theDialog);
}

static	EnvEvent (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt,newPt;
	float		fnum;
	char		str[255];
	int			theNum;
	short		type;
	Rect		box;
	Handle		itemHandle;
	int			itemType;
	Rect		itemRect;
	GrafPtr		myOffPort;
	Rect		OffRect;
	int			WhichEnv;
/*---------------*/
	GetPort (&thePort);
	WhichEnv=WhichEnvIsThis();
	GetDItem(EnvDlg[WhichEnv], ENV_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
	switch (item)
	{
		case OK_ITEM:
			/*get which wave was selected*/
			SkelRmveDlog(thePort);
		break;
		case 2:/*Cancel item*/
			/*Store current values in case CANCEL is pressed*/
			Attack[WhichEnv][WhichSplit]=OrigAttack[WhichEnv][WhichSplit];
			Peak[WhichEnv][WhichSplit]=OrigPeak[WhichEnv][WhichSplit];
			Decay[WhichEnv][WhichSplit]=OrigDecay[WhichEnv][WhichSplit];
			Sustain[WhichEnv][WhichSplit]=OrigSustain[WhichEnv][WhichSplit];
			Release[WhichEnv][WhichSplit]=OrigRelease[WhichEnv][WhichSplit];
			Decay_kbd[WhichEnv][WhichSplit]=OrigDecay_kbd[WhichEnv][WhichSplit];
			Peak_vs[WhichEnv][WhichSplit]=OrigPeak_vs[WhichEnv][WhichSplit];
			Sustain_vs[WhichEnv][WhichSplit]=OrigSustain_vs[WhichEnv][WhichSplit];

			SendParmsToMirage();
			SkelRmveDlog(thePort);
		break;
		case 3:/*Revert item*/
			/*Store current values in case Revert is pressed*/
			TempAttack=Attack[WhichEnv][WhichSplit];
			TempPeak=Peak[WhichEnv][WhichSplit];
			TempDecay=Decay[WhichEnv][WhichSplit];
			TempSustain=Sustain[WhichEnv][WhichSplit];
			TempRelease=Release[WhichEnv][WhichSplit];
			TempDecay_kbd=Decay_kbd[WhichEnv][WhichSplit];
			TempPeak_vs=Peak_vs[WhichEnv][WhichSplit];
			TempSustain_vs=Sustain_vs[WhichEnv][WhichSplit];

			Attack[WhichEnv][WhichSplit]=OrigAttack[WhichEnv][WhichSplit];
			Peak[WhichEnv][WhichSplit]=OrigPeak[WhichEnv][WhichSplit];
			Decay[WhichEnv][WhichSplit]=OrigDecay[WhichEnv][WhichSplit];
			Sustain[WhichEnv][WhichSplit]=OrigSustain[WhichEnv][WhichSplit];
			Release[WhichEnv][WhichSplit]=OrigRelease[WhichEnv][WhichSplit];
			Decay_kbd[WhichEnv][WhichSplit]=OrigDecay_kbd[WhichEnv][WhichSplit];
			Peak_vs[WhichEnv][WhichSplit]=OrigPeak_vs[WhichEnv][WhichSplit];
			Sustain_vs[WhichEnv][WhichSplit]=OrigSustain_vs[WhichEnv][WhichSplit];

			OrigAttack[WhichEnv][WhichSplit]=TempAttack;
			OrigPeak[WhichEnv][WhichSplit]=TempPeak;
			OrigDecay[WhichEnv][WhichSplit]=TempDecay;
			OrigSustain[WhichEnv][WhichSplit]=TempSustain;
			OrigRelease[WhichEnv][WhichSplit]=TempRelease;
			OrigDecay_kbd[WhichEnv][WhichSplit]=TempDecay_kbd;
			OrigPeak_vs[WhichEnv][WhichSplit]=TempPeak_vs;
			OrigSustain_vs[WhichEnv][WhichSplit]=TempSustain_vs;

			SendParmsToMirage();
			/*Now Update screen USER ITEM and edit Items*/
			RestoreEditItems(WhichEnv);
		break;
		case	ATK_ED_ITEM:/*atk ed item*/
		case	PK_ED_ITEM:/*pk ed item*/
		case	DKY_ED_ITEM:/*dk ed item*/
		case	SUS_ED_ITEM:/*sus ed item*/
		case	RLS_ED_ITEM:/*rls ed item*/
		case	DKBD_ED_ITEM:/*dkk ed item*/
		case	PKVS_ED_ITEM:/*pkvs ed item*/
		case	SUSVS_ED_ITEM:/*susvs ed item*/
			GetDText (thePort, item, str);
			PtoCstr(str);
			theNum=StringToNums(str);
			CtoPstr(str);
			if((theNum>=0)&&(theNum<=31)){
				if(item==ATK_ED_ITEM){
					Attack[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
								SetOscPair(WhichEnv+1);/*osc pair*/
								WriteParameter(61,Attack[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
								WriteParameter(89,Attack[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=ATK_ED_ITEM*/
				if(item==PK_ED_ITEM){
					Peak[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(62,Peak[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(90,Peak[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=PK_ED_ITEM*/
				if(item==DKY_ED_ITEM){
					Decay[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(63,Decay[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(91,Decay[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=DKY_ED_ITEM*/
				if(item==SUS_ED_ITEM){
					Sustain[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(64,Sustain[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(92,Sustain[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=SUS_ED_ITEM*/
				if(item==RLS_ED_ITEM){
					Release[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(65,Release[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(93,Release[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=RLS_ED_ITEM*/
				if(item==DKBD_ED_ITEM){
					Decay_kbd[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(66,Decay_kbd[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(94,Decay_kbd[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=DKBD_ED_ITEM*/
				if(item==PKVS_ED_ITEM){
					Peak_vs[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(67,Peak_vs[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(95,Peak_vs[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=PKVS_ED_ITEM*/
				if(item==SUSVS_ED_ITEM){
					Sustain_vs[WhichEnv][WhichSplit]=theNum;
					if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
						if((WhichEnv==0)||
							(WhichEnv==1)){/*if DCA envelope*/
							if(!SendOnlyOnOK){
							SetOscPair(WhichEnv+1);/*osc pair*/
							WriteParameter(68,Sustain_vs[WhichEnv][WhichSplit]);
							}
						}/*end if DCA envelope*/
						if(WhichEnv==2){/*if VCF envelope*/
							if(!SendOnlyOnOK){
							WriteParameter(96,Sustain_vs[WhichEnv][WhichSplit]);
							}
						}
					}/*end if connected*/
					InvalRect(&itemRect);/*DrawEnvelope routine*/
				}/*end if=SUSVS_ED_ITEM*/
			}/*end if num in range*/
		break;
		case	ENV_USR_ITEM:
			GetMouse(&pt);
			if(IsDefiningRgn){
				MakeRgn(pt,0,0);
			}	
			else{	if(PtInRect(pt,&A_Rect)){
				pt.h=Px;	pt.v=Py;
				while(StillDown()){
					GetMouse(&newPt);
					/*if(newPt.h<itemRect.left) newPt.h=itemRect.left;
					if(newPt.v<itemRect.top) newPt.v=itemRect.top;
					if(newPt.h>itemRect.right) newPt.h=itemRect.right;
					if(newPt.v>itemRect.bottom) newPt.v=itemRect.bottom;*/
						
					if(newPt.v!=pt.v){
						Peak[WhichEnv][WhichSplit]=(usrbottom-pt.v)*31/(usrbottom-usrtop);
						PutInRange(&Peak[WhichEnv][WhichSplit],0,31);
						
						sprintf(str,"%d",Peak[WhichEnv][WhichSplit]);
						CtoPstr(str);
						SetDText (EnvDlg[WhichEnv], PK_ED_ITEM, str);
						PtoCstr(str);
						UpdateEnv();
					}
					if(newPt.h!=pt.h){
						Attack[WhichEnv][WhichSplit]=31-(((180.0*atan(((float)usrbottom-(float)newPt.v)/
						((float)newPt.h-(float)usrleft)))/PI)-45.0)*31.0/45.0;
						PutInRange(&Attack[WhichEnv][WhichSplit],0,31);
						
						sprintf(str,"%d",Attack[WhichEnv][WhichSplit]);
						CtoPstr(str);
						SetDText (EnvDlg[WhichEnv], ATK_ED_ITEM, str);
						PtoCstr(str);
						UpdateEnv();
					}/*end if moved horizontal*/
					if((newPt.v!=pt.v)||(newPt.h!=pt.h)){
						pt.h=newPt.h;
						pt.v=newPt.v;
					}
				}/*end while*/
			}/*end else*/
			else	if(PtInRect(pt,&D_Rect)){
				pt.h=Ssx;	pt.v=Sy;
				while(StillDown()){
					GetMouse(&newPt);						
					if(newPt.v!=pt.v){
						Sustain[WhichEnv][WhichSplit]=(usrbottom-pt.v)*31/(usrbottom-usrtop);
						PutInRange(&Sustain[WhichEnv][WhichSplit],0,31);
						
						Sy=usrbottom-Sustain[WhichEnv][WhichSplit]*(usrbottom-usrtop)/31;
						if(Sy<=Py)	Sy=Py+1;
						pt.v=newPt.v;
						sprintf(str,"%d",Sustain[WhichEnv][WhichSplit]);
						CtoPstr(str);
						SetDText (EnvDlg[WhichEnv], SUS_ED_ITEM, str);
						PtoCstr(str);
						UpdateEnv();
					}
					if(newPt.h!=pt.h){
						Ssx=newPt.h;
						Decay[WhichEnv][WhichSplit]=31-(45-(180.0/PI)*atan(((float)Ssx-(float)Px)/
							((float)Sy -(float)Py)))*(31.0/45.0);
						PutInRange(&Decay[WhichEnv][WhichSplit],0,31);
						pt.h=newPt.h;
						sprintf(str,"%d",Decay[WhichEnv][WhichSplit]);
						CtoPstr(str);
						SetDText (EnvDlg[WhichEnv], DKY_ED_ITEM, str);
						PtoCstr(str);
						UpdateEnv();
					}
				}/*end while*/
			}/*end else*/
			else	if(PtInRect(pt,&R_Rect)){
				pt.h=Rx;	pt.v=Ry;
				while(StillDown()){
					GetMouse(&newPt);
					newPt.v=itemRect.bottom;
					if(newPt.h<itemRect.left) newPt.h=itemRect.left;
					if(newPt.h>itemRect.right) newPt.h=itemRect.right;
					if(newPt.h!=pt.h){
						Rx=newPt.h;
						Release[WhichEnv][WhichSplit]=31-(45-(180.0/PI)*atan(((float)Rx-(float)Sfx)/
							((float)Ry -(float)Sy)))*(31.0/45.0);
						PutInRange(&Release[WhichEnv][WhichSplit],0,31);
						pt.h=newPt.h;
						sprintf(str,"%d",Release[WhichEnv][WhichSplit]);
						CtoPstr(str);
						SetDText (EnvDlg[WhichEnv], RLS_ED_ITEM, str);
						PtoCstr(str);
						UpdateEnv();
					}
				}/*end while*/
			}/*end else*/
	
			SendParmsToMirage();
			InvalRect(&itemRect);/*causes an update to call
								the void DrawEnvelope routine*/
		}/*end else not defining region*/
		break;
		default:
		break;
	}/*end sw item hit*/
}

pascal void DrawEnvelope (dlog, item)
DialogPtr	dlog;
Integer		item;
{
	UpdateEnv();
}

UpdateEnv()
{
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
	long	STATUS,LData;
	BYTE	firstbyte;
	GrafPtr	thePort;
	Str255	title;
	GrafPtr	myOffPort;
	Rect	OffRect;
	int		WhichEnv;
	/*	Since Transkel doesn't let me handle activate events for modeless
	dialogs directly, I need to know which envelope window pops up in
	case it is clicked on and not created with the arch wind.  Since a
	new creation tells us which is the current WhichEnv, an activate event
	must tell us that also.  I use this routine since transkel uses this
	routine when we update the ENV_USR_ITEM which happens automatically 
	when the window is activated.
		First Check if this routine is called when the window is in front.
	Get the current pointer the the front window then see if each 
	EnvDlgExists[], if it does check it against each EnvDlg[] to 
	determine WhichEnv.*/
	GetPort(&thePort);
	WhichEnv=WhichEnvIsThis();
	GetDItem(EnvDlg[WhichEnv], ENV_USR_ITEM, &itemType,&itemHandle,&itemRect);			

	OffRect.left=0;
	OffRect.top=0;
	OffRect.right=itemRect.right-itemRect.left;
	OffRect.bottom=itemRect.bottom-itemRect.top;
	
	myOffPort = NewOffPort (OffRect);
	SetPort(myOffPort);/*draw to offscreen*/
		/*EraseRect(&itemRect);
		FrameRect(&itemRect);*/
		EraseRect(&OffRect);
		FrameRect(&OffRect);
	MoveTo(usrleft,usrbottom);

	Py=usrbottom-Peak[WhichEnv][WhichSplit]*(usrbottom-usrtop)/31;
	Px=usrleft+(usrbottom-Py)/(tan((((31-Attack[WhichEnv][WhichSplit])*(45.0/31.0)+45)*PI/180)));
	LineTo(Px,Py);
	SetRect(&A_Rect,Px-3,Py-3,Px+3,Py+3);
	
	Sy=usrbottom-Sustain[WhichEnv][WhichSplit]*(usrbottom-usrtop)/31;
	Ssx=Px+(abs(Sy-Py)*(-tan((((31-Decay[WhichEnv][WhichSplit])*(45.0/31.0)+135.0)*PI/180))));
	LineTo(Ssx,Sy);
	SetRect(&D_Rect,Ssx-3,Sy-3,Ssx+3,Sy+3);
	
	Sfx=Ssx+20;
	LineTo(Sfx,Sy);

	Ry=usrbottom;
	Sy=usrbottom-Sustain[WhichEnv][WhichSplit]*(usrbottom-usrtop)/31;
	Rx=Sfx+((Ry-Sy)*(-tan((((31-Release[WhichEnv][WhichSplit])*(45.0/31.0)+135.0)*PI/180))));
	LineTo(Rx,Ry);
	SetRect(&R_Rect,Rx-3,Ry-3,Rx+3,Ry+3);

	InvertRect(&A_Rect);
	InvertRect(&D_Rect);
	InvertRect(&R_Rect);
	SetPort(thePort);
	/*copy from offscreen to theDialog port*/
	CopyBits(&myOffPort->portBits,&thePort->portBits,
		&OffRect,&itemRect,srcCopy,nil);
	DisposeOffPort (myOffPort);

}
GetEnvInfo(WhichEnv)
int	WhichEnv;
{
	if((WhichEnv==0)||(WhichEnv==1)){/*if DCA envelope*/
		/*Make sure Oscillator Pair Select is 
		associated with current envelope*/
		/*DBG"in GetEnvInfo WhichSplit=%d\n",WhichSplit);*/
		SetOscPair(WhichEnv+1);	/*range is 01-02*/
		/*get the envelope values from the Mirage*/
		if(PARM_NOT_NULL(61))	Attack[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(62))	Peak[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(63))	Decay[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(64))	Sustain[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(65))	Release[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(66))	Decay_kbd[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(67))	Peak_vs[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(68))	Sustain_vs[WhichEnv][WhichSplit]=ParmData[0];
	}/*end if DCA envelope*/
	if(WhichEnv==2){/*if VCF envelope*/
		if(PARM_NOT_NULL(89))	Attack[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(90))	Peak[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(91))	Decay[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(92))	Sustain[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(93))	Release[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(94))	Decay_kbd[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(95))	Peak_vs[WhichEnv][WhichSplit]=ParmData[0];
		if(PARM_NOT_NULL(96))	Sustain_vs[WhichEnv][WhichSplit]=ParmData[0];	
	}
	/*Store current values in case CANCEL is pressed*/
	OrigAttack[WhichEnv][WhichSplit]=Attack[WhichEnv][WhichSplit];
	OrigPeak[WhichEnv][WhichSplit]=Peak[WhichEnv][WhichSplit];
	OrigDecay[WhichEnv][WhichSplit]=Decay[WhichEnv][WhichSplit];
	OrigSustain[WhichEnv][WhichSplit]=Sustain[WhichEnv][WhichSplit];
	OrigRelease[WhichEnv][WhichSplit]=Release[WhichEnv][WhichSplit];
	OrigDecay_kbd[WhichEnv][WhichSplit]=Decay_kbd[WhichEnv][WhichSplit];
	OrigPeak_vs[WhichEnv][WhichSplit]=Peak_vs[WhichEnv][WhichSplit];
	OrigSustain_vs[WhichEnv][WhichSplit]=Sustain_vs[WhichEnv][WhichSplit];
}

DialogPtr EditEnvelope(WhichEnv,x,y)
int	WhichEnv;
int	x,y;
{
short	type;
Rect	box;
Handle	itemHandle;
int		itemType;
Rect	itemRect;
char	theStr[255];
	
	if(EnvDlg[WhichEnv]==nil){/*only create if it doesn't exist*/
	
		SetDAFont(geneva);	
		EnvDlg[WhichEnv] = GetNewDialog (ENVED_DIALOG, nil, -1L);
		SetDAFont(systemFont);	
		
		SetDProc (EnvDlg[WhichEnv], ENV_USR_ITEM, DrawEnvelope);
		GetDItem(EnvDlg[WhichEnv], ENV_USR_ITEM, &itemType,&itemHandle,&itemRect);
		
		if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
			if(PARM_NOT_NULL((2*WhichSplit)+1))	Patch[WhichSplit]=ParmData[0];
			WriteParameter(54,Patch[WhichSplit]);
			GetEnvInfo(WhichEnv);/*read from mirage, current parms*/
		}
		sprintf(theStr,"%d",Attack[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], ATK_ED_ITEM, theStr);
		PtoCstr(theStr);
		SelIText(EnvDlg[WhichEnv],ATK_ED_ITEM,0,100);
		
		sprintf(theStr,"%d",Peak[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], PK_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		sprintf(theStr,"%d",Decay[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], DKY_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		sprintf(theStr,"%d",Sustain[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], SUS_ED_ITEM, theStr);
		PtoCstr(theStr);
		
		sprintf(theStr,"%d",Release[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], RLS_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		sprintf(theStr,"%d",Decay_kbd[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], DKBD_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		sprintf(theStr,"%d",Peak_vs[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], PKVS_ED_ITEM, theStr);
		PtoCstr(theStr);
	
		sprintf(theStr,"%d",Sustain_vs[WhichEnv][WhichSplit]);
		CtoPstr(theStr);
		SetDText (EnvDlg[WhichEnv], SUSVS_ED_ITEM, theStr);
		PtoCstr(theStr);
	
/*		usrleft=itemRect.left;
		usrtop=itemRect.top;
		usrright=itemRect.right;
		usrbottom=itemRect.bottom-3;
*/
		usrleft=0;
		usrtop=0;
		usrright=itemRect.right-itemRect.left;
		usrbottom=itemRect.bottom-3-itemRect.top;
		if(WhichEnv==0)
			SetWTitle(EnvDlg[WhichEnv],"\pOsc Pair 1 DCA Envelope");
		else if(WhichEnv==1)
			SetWTitle(EnvDlg[WhichEnv],"\pOsc Pair 2 DCA Envelope");
		else if(WhichEnv==2)
			SetWTitle(EnvDlg[WhichEnv],"\pVCF Envelope");
		(void) SkelDialog (EnvDlg[WhichEnv], EnvEvent, Close, Clobber);
		
		MoveWindowToLOC (EnvDlg[WhichEnv], x, y, false,LOC+WhichEnv);
		ShowWindow(EnvDlg[WhichEnv]);/*make it visible*/
		return (EnvDlg[WhichEnv] );
	}/*if dlog DNE*/
	else{/*already exists*/
		SelectWindow(EnvDlg[WhichEnv]);
	}
}

RestoreEditItems(WhichEnv)
int	WhichEnv;
{
	char	str[255];
	Handle	itemHandle;
	int		itemType;
	Rect	itemRect;
/*---------------*/
	GetDItem(EnvDlg[WhichEnv], ENV_USR_ITEM, &itemType,
							&itemHandle,&itemRect);
			sprintf(str,"%d",Attack[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], ATK_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Peak[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], PK_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Decay[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], DKY_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Sustain[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], SUS_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Release[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], RLS_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Decay_kbd[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], DKBD_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Peak_vs[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], PKVS_ED_ITEM, str);
			PtoCstr(str);
			
			sprintf(str,"%d",Sustain_vs[WhichEnv][WhichSplit]);
			CtoPstr(str);
			SetDText (EnvDlg[WhichEnv], SUSVS_ED_ITEM, str);
			PtoCstr(str);
			/*Restore UsrItem*/
			InvalRect(&itemRect);
}

CopyEnvParms()
{
	int	WhichEnv;
	
	WhichEnv=WhichEnvIsThis();
	CopyA=Attack[WhichEnv][WhichSplit];
	CopyP=Peak[WhichEnv][WhichSplit];
	CopyD=Decay[WhichEnv][WhichSplit];
	CopyS=Sustain[WhichEnv][WhichSplit];
	CopyR=Release[WhichEnv][WhichSplit];
	CopyDK=Decay_kbd[WhichEnv][WhichSplit];
	CopyPV=Peak_vs[WhichEnv][WhichSplit];
	CopySV=Sustain_vs[WhichEnv][WhichSplit];
}

PasteEnvParms()
{
	int	WhichEnv;
	
	WhichEnv=WhichEnvIsThis();
	Attack[WhichEnv][WhichSplit]=CopyA;
	Peak[WhichEnv][WhichSplit]=CopyP;
	Decay[WhichEnv][WhichSplit]=CopyD;
	Sustain[WhichEnv][WhichSplit]=CopyS;
	Release[WhichEnv][WhichSplit]=CopyR;
	Decay_kbd[WhichEnv][WhichSplit]=CopyDK;
	Peak_vs[WhichEnv][WhichSplit]=CopyPV;
	Sustain_vs[WhichEnv][WhichSplit]=CopySV;
	/*Now Update screen USER ITEM and edit Items*/
	SendParmsToMirage();
	RestoreEditItems(WhichEnv);
}

SendParmsToMirage()
{
	int	WhichEnv;
	
	WhichEnv=WhichEnvIsThis();
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		if((WhichEnv==0)||(WhichEnv==1)){/*if DCA envelope*/
			/*Make sure Oscillator Pair Select is 
			associated with current envelope*/
			/*DBG"WhichEnv=%d\n",WhichEnv);*/
			SetOscPair(WhichEnv+1);	/*range is 01-02*/
			/*get the envelope values from the Mirage*/
			WriteParameter(61,Attack[WhichEnv][WhichSplit]);
			WriteParameter(62,Peak[WhichEnv][WhichSplit]);
			WriteParameter(63,Decay[WhichEnv][WhichSplit]);
			WriteParameter(64,Sustain[WhichEnv][WhichSplit]);
			WriteParameter(65,Release[WhichEnv][WhichSplit]);
			WriteParameter(66,Decay_kbd[WhichEnv][WhichSplit]);
			WriteParameter(67,Peak_vs[WhichEnv][WhichSplit]);
			WriteParameter(68,Sustain_vs[WhichEnv][WhichSplit]);
		}/*end if DCA envelope*/
		if(WhichEnv==2){/*if VCF envelope*/
			WriteParameter(89,Attack[WhichEnv][WhichSplit]);
			WriteParameter(90,Peak[WhichEnv][WhichSplit]);
			WriteParameter(91,Decay[WhichEnv][WhichSplit]);
			WriteParameter(92,Sustain[WhichEnv][WhichSplit]);
			WriteParameter(93,Release[WhichEnv][WhichSplit]);
			WriteParameter(94,Decay_kbd[WhichEnv][WhichSplit]);
			WriteParameter(95,Peak_vs[WhichEnv][WhichSplit]);
			WriteParameter(96,Sustain_vs[WhichEnv][WhichSplit]);
		}
	}/*end if connected*/
}
int	WhichEnvIsThis()
{
	GrafPtr	thePort;
	int	WhichEnv;
	
	GetPort(&thePort);
	if(EnvDlg[0]!=nil) if(thePort == EnvDlg[0]) WhichEnv=0;
	if(EnvDlg[1]!=nil) if(thePort == EnvDlg[1]) WhichEnv=1;
	if(EnvDlg[2]!=nil) if(thePort == EnvDlg[2]) WhichEnv=2;
	
	return	WhichEnv;
}

DoFiltQuickies(item)
{
	int	i;
	switch (item) {			
		case 1:/*Brass*/
			StuffEnvParms(WhichEnvIsThis(),3,24,15,14,15,0,0,0);
		break;
		case 2:/*Percussion*/
			StuffEnvParms(WhichEnvIsThis(),0,26,23,0,23,0,0,0);
		break;
		case 3:/*Strings*/
			StuffEnvParms(WhichEnvIsThis(),0,8,16,1,31,0,0,0);
		break;
		case 4:/*Piano*/
			StuffEnvParms(WhichEnvIsThis(),0,24,22,0,12,0,0,0);
		break;
		case 5:/*Organ*/
			StuffEnvParms(WhichEnvIsThis(),0,16,11,14,22,0,0,0);
		break;
		case 7:/*Long Sweep - Long Release*/
			StuffEnvParms(WhichEnvIsThis(),31,15,15,15,31,0,0,0);
		break;
		case 8:/*Long Sweep - Short Release*/
			StuffEnvParms(WhichEnvIsThis(),31,15,15,15,0,0,0,0);
		break;
		case 9:/*Short Sweep - Long Release*/
			StuffEnvParms(WhichEnvIsThis(),0,15,15,0,31,0,0,0);
		break;
		default:
		break;
	}/*end sw*/	
}/*DoFiltQuickies*/

DoAmpQuickies (item)
Integer	item;
{
	int	i;
	int	WhichEnv;
	switch (item) {			
		case 1:/*Brass*/
			StuffEnvParms(WhichEnvIsThis(),7,31,0,8,9,0,0,31);
		break;
		case 2:/*Percussion*/
			StuffEnvParms(WhichEnvIsThis(),0,19,14,0,14,0,31,0);
		break;
		case 3:/*Strings*/
			StuffEnvParms(WhichEnvIsThis(),11,15,13,15,17,0,31,31);
		break;
		case 4:/*Piano*/
			StuffEnvParms(WhichEnvIsThis(),0,0,21,0,18,0,31,0);
		break;
		case 5:/*Organ*/
			StuffEnvParms(WhichEnvIsThis(),4,10,20,10,9,0,31,31);
		break;
		default:
		break;
	}/*end sw*/	
}/*end DoAmpQuickies*/

PutInRange(theValue,low,high)
int	*theValue;
int	low,high;
{
	if(*theValue<low){
		*theValue=low;
	}
	else if(*theValue>high){
		*theValue=high;
	}
}

StuffEnvParms(WhichEnv,a,p,d,s,r,dk,pv,sv)
int	WhichEnv,a,p,d,s,r,dk,pv,sv;
{
	Attack[WhichEnv][WhichSplit]=a;
	Peak[WhichEnv][WhichSplit]=p;
	Decay[WhichEnv][WhichSplit]=d;
	Sustain[WhichEnv][WhichSplit]=s;
	Release[WhichEnv][WhichSplit]=r;
	Decay_kbd[WhichEnv][WhichSplit]=dk;
	Peak_vs[WhichEnv][WhichSplit]=pv;
	Sustain_vs[WhichEnv][WhichSplit]=sv;
	/*Now Update screen USER ITEM and edit Items*/
	SendParmsToMirage();
	RestoreEditItems(WhichEnv);
}

DoEnvFilter(theEvent)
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