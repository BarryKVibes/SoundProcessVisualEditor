/*SendMIDIString.c by Barry Kirsch 1/20/90*/
#include "SP.h"

#define	SENDMIDI_DIALOG	150

char	MIDIString[256];

extern	FILE			*fp,*fopen();
extern	int			DebugOn;
DialogPtr	SendStrDialog;
DialogPtr MakeMIDIStrDlg();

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

DialogPtr MakeMIDIStrDlg ()
{
DialogPtr	theDialog;

	theDialog = GetNewDialog (SENDMIDI_DIALOG, nil, -1L);
	(void) SkelDialog (theDialog, nil, Close, Clobber);
		CtoPstr(MIDIString);
		SetDText (theDialog, 3, MIDIString);
		PtoCstr(MIDIString);
		SelIText(theDialog,3,0,500);
	ShowWindow(theDialog);/*make it visible*/
	return (theDialog);
}

