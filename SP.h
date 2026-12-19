/*SP.h*/
#include <QuickDraw.h>
#include <WindowMgr.h>
#include <MemoryMgr.h>
#include <EventMgr.h>
#include <TextEdit.h>
#include <FontMgr.h>
#include <ControlMgr.h>
#include <MenuMgr.h>
#include <DialogMgr.h>
#include <ToolboxUtil.h>
#include	<stdio.h>
#include	<StdFilePkg.h>
/*#include"MacinTalk.h"*/
/*#include	<ColorToolbox.h>
#include	<Color.h>*/

#define	MACII
/*#undef	MACII*/
#ifdef	MACII
	#define	BGCOLOR		blueColor
	#define	FGCOLOR		yellowColor
#endif
#ifndef	MACII
	#define	BGCOLOR		blackColor
	#define	FGCOLOR		whiteColor
#endif
/*
	TransSkel multiple-window demonstration: Header file.
	
	#includes standard header files used by all demo modules, #defines
	demo resource numbers and some values used many places, such as nil.

	14 Jun 1986	Paul DuBois
	29 Jan 1989 Conversion for TransSkel 2.0.  Integer should be a
				typedef for compiler 2-byte integer type.  Longint should
				be a typedef for the 4-byte integer type.
*/


# include	<WindowMgr.h>	/* pulls in MacTypes, QuickDraw */
# include	<MenuMgr.h>

/* from Event Manager */
/*# define	shiftKey	0x0200*/

# define	nil		(0L)

typedef	int		Integer;
typedef long	Longint;


#define PI  3.14159265358979323846
/*
	resource numbers
*/

# define	aboutAlrt		1000
# define	getInfoDlog		1001

# define	fileMenuRes		1001
# define	editMenuRes		1002

# define	GraphicsWindRes	1000
# define	editWindRes		1001
# define	zoomWindRes		1002
# define	rgnWindRes		1003

# define	helpTextRes		1000


extern	MenuHandle	EditMenu;

extern	WindowPtr	helpWind;
extern	WindowPtr	editWind;
extern	WindowPtr	zoomWind;
extern	WindowPtr	rgnWind;

/* Macro to pass points by value */
#define  Pt2ROM(x)	(x)

/* external functions */
/*extern	Str255		*CtoPstr();
extern	char		*PtoCstr();*/

#define	DBG	if(DebugOn)	fprintf(fp,
#define	CR	if(DebugOn)	fprintf(fp,"\n");
#define	PARM_NOT_NULL(x)	(ParmData=ReadParameter(x))!=NULL
#define	CURSORTIME	500

#define	NOT_CONNECTED		0
#define	CONTINUE_ANYWAY		1
#define	ASSUMED_CONNECTED	2

#define	MAXARGUMENTS	5
#define	MAXCHARS		255

/*  Menu Constants  */
#define	DESK_ID			100
#define	FILE_ID			101
#define	EDIT_ID			102
#define	OPTIONS_ID		103
#define	FONT_ID			104
#define	COLOR_ID		105
#define	GRAPHICS_ID		106
#define	TEST_ID			107
#define	WINDOWS_ID		108
#define	DIALOGS_ID		109
#define	MIDI_ID			110
#define	TIMER_ID		111
#define	DEBUG_ID		112
#define	SPLIT_QUICKIES_ID	113
#define	MP_QUICKIES_ID		114	/*MIDI/Program Number */
#define	AMP_QUICKIES_ID		115	/*Amplitude Envelope Quickies menu */
#define	FILTER_QUICKIES_ID	116	/*Filter Envelope Quickies menu */
#define	DSP_ID				117
#define	HARMONICS_ID		118

/**********Menu items**********/
/*********************PICTURE DEFINITIONS*********************/
#define	CLAVIER		128
#define	CF_KEY_DN	129
#define	DGA__KEY_DN	130
#define	EB__KEY_DN	131
#define	HI_C_KEY_DN	132
#define	CF_KEY_UP	133
#define	DGA__KEY_UP	134
#define	EB__KEY_UP	135
#define	HI_C_KEY_UP	136
#define	ARCHPICT	140
/*********************MACRO DEFINITIONS************************/
#define		EqualTo				==
#define		NotEqualTo			!=
#define		AND					&&
#define		OR					||
#define		Equals				=

#define 	AnEventOcurred	GetNextEvent(everyEvent,&theEvent)
#define 	WhatEvent			theEvent.what
#define		CmdKeyDown		(theEvent->modifiers & cmdKey)
#define		OptKeyDown		(theEvent->modifiers & optionKey)
#define		TheCharacter		theEvent->message & charCodeMask

#define	NIL		0
#define	MAX_WIND	5
/*MIDI definitions*/
#define	NON	0x90
#define	NOF	0x80
#define	BYTEMASK	0x000000FF
/*******************************DIALOG DEFINES*************/
#define	ABOUT_ID		127
#define	SETUP_DIA_ID	128
#define	DUMP_DIA_ID		129
#define	KEYPAD_DIA_ID	130

/*SAMPLE DUMP DIALOG*/
#define	DUMP_NOW_BUT	1
#define	DUMP_BY_26_RAD	2
#define	DUMP_ABS_RAD	3
#define	START_ED		6
#define	END_ED			7
#define	CANC_BUT		8

#define	DUMP_CURRENT	1
#define	DUMP_ABS		2


/*KEY_PAD DIALOG*/
#define	ENT_BUT			1
#define	CANCEL_BUT		16

#define	RECORD_BUT		2
#define	PLAY_BUT		3
#define	LOAD_SEQ_BUT	4
#define	SAVE_SEQ_BUT	15

#define	LOAD_UP_BUT		17
#define	LOAD_LO_BUT		18
#define	LOAD_ALL_BUT	32
#define	SAMP_UP_BUT		19
#define	SAMP_LO_BUT		20

#define	BUT1			5
#define	BUT2			6
#define	BUT3			7
#define	BUT4			8
#define	BUT5			9
#define	BUT6			10
#define	BUT7			11
#define	BUT8			12
#define	BUT9			13
#define	BUT0			14

#define	PARM_BUT		24
#define	VALU_BUT		25
#define	CTL_DN_BUT		26
#define	CTL_UP_BUT		27

#define	QUIT_BUT		29
#define	NON_BUT			30
#define	NOF_BUT			31


#define	OK_BUTTON		1

#define	SYS_EX					0xf0
#define	ENSONIQ					0x0f
#define	MIRAGE					0x01
#define	END_COMMAND				0x7f

#define	COMMAND_CODE			0x01

#define	DUMP_PROG_LO			0x03
#define	DUMP_PROG_UP			0x13

#define	WAVE_DUMP_REQ			0x04  /*Used to ask the Mirage to 
										dump the current wavesample 
										as selected by Wavesample Select, 
										parameter[26]*/

#define	WAVE_DUMP_ABS_REQ		0x0b  /*Used to ask the Mirage to 
										send waveform data from the 
										absolute addresses specified 
										in the message*/

#define	WAVE_DUMP_ABS_DATA		0x0c  /*Used to send or receive data to 
										or from the Mirage from pointers
										passed in the message*/

#define	PROG_DUMP_LO_DATA		0x05  /*Used to send lower programs 
										to the Mirage*/

#define	PROG_DUMP_UP_DATA		0x15  /*Used to send upper programs 
										to the Mirage*/
/*MIDI_SETUP DIALOG*/

#define	INITSCCA_RADIO	3
#define	RESETSCCA_RADIO	4
#define	INITSCCB_RADIO	5
#define	RESETSCCB_RADIO	6
/* Uses of the routines available
	PROCEDURE InitSCCA;
	{call this once at the beginning of your application if you are going to use the}
	{modem port for MIDI}

	PROCEDURE TxMIDIA (TheData : integer);
	{use this procedure to transmit a byte of MIDI data through the modem port}
	{the MIDI byte is in the lower 8 bits of the word}

	FUNCTION RxMIDIA : LongInt;
	{use this function to get a byte of MIDI data and the counter value associated}
	{with that byte through the modem port}
	{the MIDI byte is in the lower 8 bits of the longword}
	{the upper 3 bytes of the longword contain the counter value when the byte}
	{arrived at the Macintosh}

	PROCEDURE MIDIThruA (Thrucode : integer);
	{this is for the MIDI thru function}
	{the Thrucode variable is as follows:}
	{0 = no MIDIThru function}
	{1 = MIDIThru on the same channel}
	{2 = MIDIThru on the opposite channel}

	PROCEDURE ResetSCCA;
	{call this procedure when your application is done if you called InitSCCA at}
	{the beginning of your application or the system will crash}

	PROCEDURE InitSCCB;
	{call this once at the beginning of your application if you are going to use the}
	{printer port for MIDI}

	PROCEDURE TxMIDIB (TheData : integer);
	{use this procedure to transmit a byte of MIDI data through the printer port}
	{the MIDI byte is in the lower 8 bits of the word}

	FUNCTION RxMIDIB : LongInt;
	{use this function to get a byte of MIDI data and the counter value associated}
	{with that byte through the printer port}
	{the MIDI byte is in the lower 8 bits of the longword}
	{the upper 3 bytes of the longword contain the counter value when the byte}
	{arrived at the Macintosh}

	PROCEDURE MIDIThruB (Thrucode : integer);
	{this is for the MIDI thru function}
	{the Thrucode variable is as follows:}
	{0 = no MIDIThru function}
	{1 = MIDIThru on the same channel}
	{2 = MIDIThru on the opposite channel}

	PROCEDURE ResetSCCB;
	{call this procedure when your application is done if you called InitSCCB at}
	{the beginning of your application or the system will crash}

	PROCEDURE InitTimer (TimrValue : integer);
	{call this procedure once at the beginning of your application if you are going to}
	{make use of time-stamping.  1 millisecond = decimal 782}

	PROCEDURE LoadTimer (TimrValue : integer);
	{call this procedure if you want to change the interval of time that the counter}
	{is incremented.  1 millisecond = decimal 782}

	PROCEDURE StartCounter;
	{call this procedure to set the counter value to 1}

	FUNCTION GetCounter : LongInt;
	{call this function to get the current value of the counter}

	PROCEDURE QuitTimer;
	{call this procedure when your application is done if you called InitTimer at}
	{the beginning of your application or the system will crash}

*/
/*PROTOTYPES*/
extern	pascal long GetCounter();
extern	pascal long RxMIDIA();
extern	pascal long RxMIDIB();
extern	pascal void	InitSCCA();
extern	pascal void	TxMIDIA ();
extern	pascal void	MIDIThruA ();
extern	pascal void	ResetSCCA();
extern	pascal void	InitSCCB();
extern	pascal void	TxMIDIB ();
extern	pascal void	MIDIThruB ();
extern	pascal void	InitTimer ();
extern	pascal void	LoadTimer ();
extern	pascal void	StartCounter();
extern	pascal void	QuitTimer();

/*	MidiMerger.h:
		This allows a Mac program to send stuff to a device, while also
		allowing input from a keyboard to go to the device as well,
		merging input from both sources. The structure isn't brilliant;
		I've just copied the structure from the assembly routines, so
		the two ports work independently. I will do this properly
		sometime. */
		
typedef unsigned char BYTE;

typedef enum {
	MODEM, PRINTER
} PORT;

extern void startMidi(PORT port);
extern void stopMidi(PORT port);

extern void channelise(PORT port, int channel);
extern void noChannelise(PORT port);

extern void idleMidi(PORT input, PORT output);
										/*	Idle from one port to another,
											processing the messages. */

extern void transmitMidi(PORT port, BYTE *message);
										/*	Send a complete MIDI message. */
