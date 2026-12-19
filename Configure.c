/*Configure.c-Barry Kirsch 10/31/89*/
#include"SP.h"

#define	RAD1	3
#define	RAD2	4
#define	RAD3	5
#define	RAD4	6

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
		DialogPtr	ConfigDlg;
		DialogPtr	MakeConfig();
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/
extern	int			ConnectStatus;

static	Event (item, event)
Integer		item;
EventRecord	*event;
{
	DialogPtr	theDialog;
	Boolean		value;
	Point		pt;
	short		type;
	char		patchtext[255],topkeytext[255];
	int			topkey;
	Handle		itemHandle;
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	int			itemType;
	Rect		box,itemRect;

	GetMouse(&pt);
	GetPort (&theDialog);
	GetDItem(theDialog, RAD1, &itemType,&radHand1,&itemRect);
	GetDItem(theDialog, RAD2, &itemType,&radHand2,&itemRect);
	GetDItem(theDialog, RAD3, &itemType,&radHand3,&itemRect);
	GetDItem(theDialog, RAD4, &itemType,&radHand4,&itemRect);
	
	switch (item)
	{
		case 1:
			SkelRmveDlog(theDialog);
		break;
		case 2:
			SkelRmveDlog(theDialog);
		break;
		case RAD1:
			SetCtlValue(radHand1,1);
			SetCtlValue(radHand2,0);
			SerialPort=MODEM;
		break;
		case RAD2:
			SetCtlValue(radHand1,0);
			SetCtlValue(radHand2,1);
			SerialPort=PRINTER;
		break;
		case RAD3:
			ConnectStatus=ASSUMED_CONNECTED;/*needed so Connected()
			 								will respond*/
			if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
				SetCtlValue(radHand3,1);
				SetCtlValue(radHand4,0);
			}
		break;
		case RAD4:
			SetCtlValue(radHand3,0);
			SetCtlValue(radHand4,1);
			ConnectStatus=CONTINUE_ANYWAY;
		break;
		default:
		break;
	}/*end sw item hit*/
}

static	Close ()
{
	GetPort (&thePort);			/* grafport of window to be closed */
	SkelRmveWind ((WindowPtr) thePort);
}


static	Clobber ()
{
DialogPtr	theDialog;

	GetPort (&theDialog);
	DisposDialog (theDialog);
	ConfigDlg=nil;
}

DialogPtr MakeConfig()
{
short	type;
char	str[255];
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	int			itemType;
	Rect		box,itemRect;

	ConfigDlg = GetNewDialog (257, nil, -1L);

	GetDItem(ConfigDlg, RAD1, &itemType,&radHand1,&itemRect);
	GetDItem(ConfigDlg, RAD2, &itemType,&radHand2,&itemRect);
	GetDItem(ConfigDlg, RAD3, &itemType,&radHand3,&itemRect);
	GetDItem(ConfigDlg, RAD4, &itemType,&radHand4,&itemRect);

	if(SerialPort==0){/*0 Modem, 1=Printer*/
		SetCtlValue(radHand1,1);
	}
	else{
		SetCtlValue(radHand2,1);
	}
	
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SetCtlValue(radHand3,1);
	}
	else if((ConnectStatus=Connected())==CONTINUE_ANYWAY){
		SetCtlValue(radHand4,1);
	}

	(void) SkelDialog (ConfigDlg, Event, Close, Clobber);
	ShowWindow(ConfigDlg);/*make it visible*/
	return (ConfigDlg);
}

