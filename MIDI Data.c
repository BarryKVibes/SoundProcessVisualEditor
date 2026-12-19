#define	MIDI_MGR
#undef	MACTUTOR_MIDI

#define	MAXDATA		10000
#define	MAXTICKS	3 /*number of ticks*/
#define	MAXDELAY	100 /*number of loops*/
/*MIDI Data.c by Barry Kirsch 1/26/90*/
#include"SP.h"
#include"Arch Defines.h"

#ifdef	MACTUTOR_MIDI
	/*PROTOTYPES*/
	pascal long GetCounter();
	pascal long RxMIDIA();
	pascal long RxMIDIB();
	pascal void	InitSCCA();
	pascal void	TxMIDIA ();
	pascal void	MIDIThruA ();
	pascal void	ResetSCCA();
	pascal void	InitSCCB();
	pascal void	TxMIDIB ();
	pascal void	MIDIThruB ();
	pascal void	InitTimer ();
	pascal void	LoadTimer ();
	pascal void	StartCounter();
	pascal void	QuitTimer();
	/* MIDI Manager Routines */			
	
	pascal long SndDispVersion(short toolnum)
	short toolnum;
	{
		return((long)nil);
	}
	
	pascal OSErr MIDISignIn(OSType clientID, long refCon, Handle icon, Str255 name)
	OSType clientID;
	long refCon;
	Handle icon;
	Str255 name;
	{
		return((OSErr)nil);
	}
	pascal void MIDISignOut(OSType clientID)
	OSType clientID;
	{
	}
	pascal MIDIIDListHdl MIDIGetClients()
	{
		return((MIDIIDListHdl)nil);
	}
	pascal void MIDIGetClientName(OSType clientID, Str255 name)
	OSType clientID;
	Str255 name;
	{
	}
	pascal void MIDISetClientName(OSType clientID, Str255 name)
	OSType clientID;
	Str255 name;
	{
	}
	pascal MIDIIDListHdl MIDIGetPorts(OSType clientID)
	OSType clientID;
	{
		return((MIDIIDListHdl)nil);
	}
	pascal OSErr MIDIAddPort(OSType clientID, short BufSize, short *refnum, MIDIPortParamsPtr init)
	OSType clientID;
	short BufSize,*refnum;
	MIDIPortParamsPtr init;
	{
		return((OSErr)nil);
	}
	pascal MIDIPortInfoHdl MIDIGetPortInfo(OSType clientID, OSType portID)
	OSType clientID,portID;
	{
		return((MIDIPortInfoHdl)nil);
	}
	pascal OSErr MIDIConnectData(OSType srcClID, OSType srcPortID, OSType dstClID, OSType dstPortID)
	OSType srcClID,srcPortID,dstClID,dstPortID;
	{
		return((OSErr)nil);
	}
	pascal OSErr MIDIUnConnectData(OSType srcClID, OSType srcPortID, OSType dstClID, OSType dstPortID)
	OSType srcClID,srcPortID,dstClID,dstPortID;
	{
		return((OSErr)nil);
	}
	pascal OSErr MIDIConnectTime(OSType srcClID, OSType srcPortID, OSType dstClID, OSType dstPortID)
	OSType srcClID,srcPortID,dstClID,dstPortID;
	{	
		return((OSErr)nil);
	}
	pascal OSErr MIDIUnConnectTime(OSType srcClID, OSType srcPortID, OSType dstClID, OSType dstPortID)
	OSType srcClID,srcPortID,dstClID,dstPortID;
	{
		return((OSErr)nil);
	}
	pascal void MIDIFlush(short refnum)
	short refnum;
	{
	}
	pascal ProcPtr MIDIGetReadHook(short refnum)
	short refnum;
	{
		return((ProcPtr)nil);
	}
	pascal void MIDISetReadHook(short refnum, ProcPtr hook)
	short refnum;
	ProcPtr hook;
	{
	}
	
	pascal void MIDIGetPortName(OSType clientID, OSType portID, Str255 name)
	OSType clientID,portID;
	Str255 name;
	{
	}
	pascal void MIDISetPortName(OSType clientID, OSType portID, Str255 name)
	OSType clientIDportID;
	Str255 name;
	{
	}
	pascal void MIDIWakeUp(short refnum, long time, long period, ProcPtr timeProc)
	short refnum;
	long time,period;
	ProcPtr timeProc;
	{
	}
	pascal void MIDIRemovePort(short refnum)
	short refnum;
	{
	}
	pascal short MIDIGetSync(short refnum) 
	short refnum;
	{
		return((short)nil);
	}
	pascal void MIDISetSync(short refnum, short sync)
	short refnum,sync;
	{
	}
	pascal long MIDIGetCurTime(short refnum)
	short refnum;
	{
		return((short)nil);
	}
	pascal void MIDISetCurTime(short refnum, long time)
	short refnum;
	long time;
	{
	}
	pascal void MIDIStartTime(short refnum)
	short refnum;
	{
	}
	pascal void MIDIStopTime(short refnum)
	short refnum;
	{
	}
	pascal void MIDIPoll(short refnum, long offsetTime)
	short refnum;
	long offsetTime;
	{
	}
	pascal OSErr MIDIWritePacket(short refnum, MIDIPacketPtr packet)
	short refnum;
	MIDIPacketPtr packet;
	{
		return((OSErr)nil);
	}
	pascal Boolean MIDIWorldChanged(OSType clientID)
	OSType clientID;
	{
		return((Boolean)nil);
	}
	pascal long MIDIGetOffsetTime(short refnum)
	short refnum;
	{
		return((long)nil);
	}
	pascal void MIDISetOffsetTime(short refnum, long offsetTime)
	short refnum;
	long offsetTime;
	{
	}
	pascal long MIDIConvertTime(short srcformat, short dstformat, long time)
	short srcformat,dstformat;
	long time;
	{
		return((long)nil);
	}
	pascal long MIDIGetRefCon(short refnum)
	short refnum;
	{
		return((long)nil);
	}
	pascal void MIDISetRefCon(short refnum, long refCon)
	short refnum;
	long refCon;
	{
	}
	pascal long MIDIGetClRefCon(OSType clientID)
	OSType clientID;
	{
		return((long)nil);
	}
	pascal void MIDISetClRefCon(OSType clientID, long refCon)
	OSType clientID;
	long refCon;
	{
	}
	pascal short MIDIGetTCFormat(short refnum)
	short refnum;
	{
		return((short)nil);
	}
	pascal void MIDISetTCFormat(short refnum, short format)
	short refnum,format;
	{
	}
	pascal void MIDISetRunRate(short refnum, short rate, long time)
	short refnum,rate;
	long time;
	{
	}
	pascal Handle MIDIGetClientIcon(OSType clientID)
	OSType clientID;
	{
		return((Handle)nil);
	}
#endif
#ifdef MIDI_MGR
	#include"MIDI.h"
	pascal long RxMIDIA();
	pascal long RxMIDIB();
	pascal void	InitSCCA();
	pascal void	TxMIDIA ();
	pascal void	MIDIThruA ();
	pascal void	ResetSCCA();
	pascal void	InitSCCB();
	pascal void	TxMIDIB ();
	pascal void	MIDIThruB ();
	pascal void	InitTimer ();
	pascal void	LoadTimer ();
	pascal void	StartCounter();
	pascal void	QuitTimer();
#endif

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
extern	long	STATUS;
extern	int		TopKey[6];
extern	int		Patch[6];
extern	int		OscWave[4];
extern	int		Attack[3],Peak[3],Decay[3],Sustain[3];
extern	int		Release[3],Decay_kbd[3],Peak_vs[3],Sustain_vs[3];
extern	int		Volume[7];
extern	int		Coarse[4],Fine[4];/*tuning parameters*/
extern	int		ConnectStatus;
extern	Boolean		SerialPort;/*0 Modem, 1=Printer*/
extern	int		n;/*general counter*/
typedef unsigned short COUNT;
#define INFINITY	0xFFFF		/*	We measure MIDI messages with an
									unsigned short, so don't exceed 64K
									of system exclusive. */
									
#define SOX				0xF0		/*	Start of exclusive. */
#define EOX				0xF7		/*	End of exclusive. */
#define TOP_BIT			0x80
#define REALTIME		0xF8		/*	Bits determining real-time. */
#define ACTIVE_SENSE	0xFE		/*	Active-sensing real-time msg. */

/*-----------------------Prototypes-----------------------*/
int	*GetStatus();
int	*ReadParameter();
int	*ReadPatchParms();
int	*ReadConfigParms();
int	*ReadProgramParms();
int	*ReadWavesampParms();
int	*ReadWaveParms();
int	*ReadWavesamp();
int	*ReadWave();
int	*ReadKbdTunTab();
int	*ReadETaST();
int	*ReadDefaultPtchParms();
int	*ReadLFOTable();
BYTE SuckMIDI();
void	SendComputerControl();

pascal	Boolean	AlertFilterProc(theDialogPtr,theEvent,itemHit)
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
int	*GetStatus()
{
	BYTE	msg,msgcode,STATUS,STATUSCODE,low_nybble,hi_nybble;
	BYTE	dummy1,dummy2,dummy3;
	int		n,i;
	CursHandle	theCursor;
	static	int		DATA[MAXDATA];/*static so it doesn't go away from memory*/
	
	dummy1=SuckMIDI(SerialPort);/*SysEx $F0*/
	dummy2=SuckMIDI(SerialPort);/*Ensoniq Code $0F*/
	dummy3=SuckMIDI(SerialPort);/*Soundprocess code $7F*/
	msgcode=SuckMIDI(SerialPort);/*message type $00 is STATUS*/
	msg=SuckMIDI(SerialPort);/*STATUS code $00-$12*/
	
	/*DBG"dummy1=0x%x\n",dummy1);
	DBG"dummy2=0x%x\n",dummy2);
	DBG"dummy3=0x%x\n",dummy3);
	DBG"msgcode=0x%x\n",msgcode);
	DBG"msg=0x%x\n",msg);*/
	
	if(msgcode==0x00){/*a STATUS message follows*/
		switch(msg){
			case	0x00:	break;/*System OK*/
			case	0x01:	midiError("Not Computer Control");break;
			case	0x02:	midiError("Undefined error");break;
			case	0x03:	midiError("Qualifier over range");break;
			case	0x04:	midiError("Qualifier under range");break;
			case	0x05:	midiError("DATA over range");break;
			case	0x06:	midiError("DATA under range");break;
			case	0x07:	midiError("Buffer overflow");break;
			case	0x08:	midiError("Undefined disk error");break;
			case	0x09:	midiError("Bank not found");break;
			case	0x0A:	midiError("Unformatted disk");break;
			case	0x0B:	midiError("No disk in drive");break;
			case	0x0C:	midiError("Write protected disk");break;
			case	0x0D:	midiError("Not a Soundprocess disk");break;
			case	0x0E:	midiError("Can't load or save to System Disk");
							break;
			case	0x0F:	midiError("TYPO in manual Can't calculate on MASOS loaded Wave");
							break;
			case	0x10:	midiError("TYPO in manual Source-Destination type match error");
							break;
			case	0x11:	
				midiError("TYPO in manual Can't load MASOS Wave on harmonic defined Wave");
							break;
			default:	break;
		}/*end switch*/
	dummy3=SuckMIDI(SerialPort);/*EOX $F7*/
	/*DBG"EOX $F7 expected=0x%x\n",dummy3);*/
	}/*end if STATUS MESSAGE*/

	if(msgcode!=0x00){	/*DATA format follows*/
		WaitCursor();
		i=0;
		do
		{
			/*either byte could be f7 therefore check both*/
			DATA[i]=0;
			low_nybble=SuckMIDI(SerialPort);
			/*DBG"low_nybble=0x%x\t",low_nybble);*/
			if(low_nybble!=0xF7){
				DATA[i]=low_nybble;
				hi_nybble=SuckMIDI(SerialPort);
				/*DBG"hi_nybble=0x%x\n",hi_nybble);*/
				if(hi_nybble!=0xF7){
					DATA[i]=DATA[i]+(hi_nybble*16);/*shift hi_nybble 4 bits*/
				}
			}
		/*	DBG"DATA[%d]=%d\n",i,DATA[i]);
			DBG"data=0x%x%x\n",hi_nybble,low_nybble);*/
		++i;
		}
		while ((low_nybble != 0xF7)&&(hi_nybble != 0xF7));/*end of exclusive*/
		InitCursor ();
		/*CR*/
	}/*end if status is OK*/
	return(&DATA[0]);
}
/*
		STATUS message sent by Soundprocess
	CODE:	$00
		$F0		System Exclusive
		$0F		Ensoniq Code
		$7F		Soundprocess code
		$00		STATUS
		$00-$12	STATUS code
		$F7		EOX

	STATUS Codes:
		$00		System OK
		$01		Not Computer Control
		$02		Undefined error
		$03		Qualifier over range
		$04		Qualifier under range
		$05		DATA over range
		$06		DATA under range
		$07		Buffer overflow
		$08		Undefined disk error
		$09		Bank not found
		$0A		Unformatted disk
		$0B		No disk in drive
		$0C		Write protected disk
		$0D		Not a Soundprocess disk
		$0E		Can't load or save to System Disk
		$10		Can't calculate on MASOS loaded Wave
		$11		Source-Destination type match error
		$10		Can't load MASOS Wave on harmonic defined Wave
*/
/*-----------------------Connected--------------------*/
/*	Determines if the Mirage is connected to the Mac by seeing
if any STATUS info is returned after a Send Computer Control
message is sent to the Mirage.  If no response after 1000 loops
it is assumed that there is no connection*/
int	Connected()
{
	BYTE	msg,msgcode,STATUS,STATUSCODE,low_nybble,hi_nybble;
	long	dummy;
	int		i;
	static int	firsterror=TRUE;
	short	theitem;
	/*Allow editing even if we are not connected*/
	if(ConnectStatus==CONTINUE_ANYWAY){
		return(ConnectStatus);
	}
	
	/*Talk to Mirage to see if we are connected*/
	else if(ConnectStatus==ASSUMED_CONNECTED){

		/*DBG"ARE WE CONNECTED?\n");
		DBG"\tSend Computer Control\n");*/
		FlushMIDI(SerialPort);/*clear buffer for get status*/
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x02);/*"Computer Control" command*/
		TxMIDIA(0xF7);/*EOX*/
		/*Soundprocess returns a "STATUS message.*/
		i=0;
		do
		{
			++i;
			/*DBG"i=%d\t",i);*/
			dummy = ((SerialPort == MODEM) ? RxMIDIA() : RxMIDIB());/*SysEx $F0*/
			/*DBG"data=%lx\n",dummy);*/
			if(i>100){
				/*make a dialog box w/ options to allow editing anyway*/
				/*DoError("Sorry, We Are Not Connected");*/
				ConnectStatus=NOT_CONNECTED;
				if(firsterror == TRUE){
					theitem=Alert(147,AlertFilterProc);
					firsterror = FALSE;
				}
				else if (firsterror != TRUE){
					theitem=Alert(148,AlertFilterProc);
					firsterror=TRUE;
				}
				switch(theitem){
					case	2:/*OK*/
						if(ConnectStatus==NOT_CONNECTED){
							/*Check if re-connected*/
							FlushMIDI(SerialPort);
							if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
								/*ConnectStatus=ASSUMED_CONNECTED;*/
								dummy=SuckMIDI(SerialPort);/*Ensoniq Code $0F*/
								dummy=SuckMIDI(SerialPort);/*Soundprocess code $7F*/
								msgcode=SuckMIDI(SerialPort);/*message type $00 is STATUS*/
								msg=SuckMIDI(SerialPort);/*STATUS code $00-$12*/
								if(msgcode==0x00){/*everything OK*/
									SendFrontPanelControl();
									/*DBG"We Are Connected\n");*/
									return(ConnectStatus);
								}
								else midiError("We thought we were connected but we were not?");
							}/*end if connected()*/
						}/*end if NOT_CONNECTED*/
						else{/*we are not connected*/
							return(ConnectStatus);
						}
					break;
					case	1:/*Continue Anyway*/
						ConnectStatus=CONTINUE_ANYWAY;
						/*DoError("We Are Not Connected but continue anyway");
						*/
						return(ConnectStatus);
					break;
					case	3:/*Quit*/
						Quit_Program();
					break;
					default:
					break;
				}/*end switch*/
			}
		}
		while (dummy == 0L);
		dummy=SuckMIDI(SerialPort);/*Ensoniq Code $0F*/
		dummy=SuckMIDI(SerialPort);/*Soundprocess code $7F*/
		msgcode=SuckMIDI(SerialPort);/*message type $00 is STATUS*/
		msg=SuckMIDI(SerialPort);/*STATUS code $00-$12*/
		if(msgcode==0x00){/*everything OK*/
			SendFrontPanelControl();
			/*DBG"We Are Connected\n");*/
			return(ConnectStatus);
		}
	}/*end if ASSUMED_CONNECTED*/
}
NoteOn (MIDIPort,on_off,notenum,vel)
PORT	MIDIPort;
int	on_off,notenum,vel;/*does not work with type BYTE, why?*/
{
	/*transmitMidi(port, message)*/
	if(MIDIPort==MODEM){	
		TxMIDIA(on_off);
		TxMIDIA(notenum);
		TxMIDIA(vel);
	}
	else if(MIDIPort==PRINTER){	
		TxMIDIB(on_off);
		TxMIDIB(notenum);
		TxMIDIB(vel);
	}
	else midiError("Not a MODEM or PRINTER port requested");
}

BYTE SuckMIDI(port)
PORT port;
{
	long input;
	int		i=0;
	static int	firsterror=TRUE;
	
	do
	{
		input = ((port == MODEM) ? RxMIDIA() : RxMIDIB());
		++i;
		if(i>1000){/*time out*/
			midiError("Timed out, no data in queue");
			/*if(firsterror == TRUE){
				Alert(147,nil);
				firsterror = FALSE;
			}
			else if(firsterror != TRUE){
				Alert(148,nil);
				firsterror==TRUE;
			}*/
		}
	}
	while (input == 0L);
	
	return(input&0xFF);
}

/*	midiError *MUST* be provided by the client application - it can be null
	if you want to live dangerously... message is a C ('\0' terminated)
	string. The state of the MidiMerge library is undefined after it has
	needed to call midiError. Perhaps I need a reset command... */
/*extern midiError(char *message);*/
 midiError(message)
 char *message;
 {
 	DoError(message);
 }

/*	Local/library prototypes. */
COUNT messageSize(BYTE status);
void putByte(PORT port, BYTE byte);
BYTE mustReadByte(PORT port);
swallowRealtime(PORT input, PORT output, BYTE *byte);
BYTE channeliseByte(BYTE byte, int channel);
echoMessage(PORT input, PORT output, BYTE firstByte);
assert(char *message, Boolean cond);
extern printf(char *template, ...);
static diagnostic(char *template, ...);

static BYTE inputStatus[2] = {0, 0},
			outputStatus[2] = {0, 0};
				/*	Keep tracks of the last status bytes for both ports. To
					do merging, we keep track of the assumed status bytes
					on input and output. */

Boolean channelling[2] = {FALSE, FALSE};
							/*	Are we channelising the input? */
int mockChannel[2];			/*	If so, the mock channel. */


/**************System Exclusive Control Commands***************/
void	SendComputerControl()
/*Enables recognition of all System Exclusive messages.
Display shows "CC".  All front panel keys are disabled except 
for the <STOP> key.  All Channel messages are still recognized.*/
{
	/*DBG"\tSend Computer Control\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	TxMIDIA(0xF0);/*System Exclusive*/
	TxMIDIA(0x0F);/*Ensoniq Code*/
	TxMIDIA(0x7F);/*Soundprocess code*/
	TxMIDIA(0x02);/*"Computer Control" command*/
	TxMIDIA(0xF7);/*EOX*/
	/*Soundprocess returns a "STATUS message.*/
	GetStatus();
}	

SendFrontPanelControl()
/*Returns SoundProcess to it's normal operating mode with the 
front panel enabled.  Any further Sytem Exclusive messages will 
be ignored.*/
{
	/*DBG"\tSendFrontPanelControl\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	TxMIDIA(0xF0);/*System Exclusive*/
	TxMIDIA(0x0F);/*Ensoniq Code*/
	TxMIDIA(0x7F);/*Soundprocess code*/
	TxMIDIA(0x01);/*"Front Panel Control" command*/
	TxMIDIA(0xF7);/*EOX*/
	/*Soundprocess returns a "STATUS message.*/
	GetStatus();
}	

/**************System Exclusive Dump Messages***************/
/*The Dump messages are used to send and receive Soundprocess Parameters,
Waves, Wavesamples and varioud internal tables.*/
/*		Code Bit Format:
			00xx xxxx	READ data from Soundprocess to external computer
			01xx xxx Write data to Soundprocess from external computer.
			
			x=Dump message code.
Example:	F0 0F 7F 03 21 F7		A request is sent to Soundprocess
										for the value of Parameter 33.
			F0 0F 7F 43 21 01 00 F7	Parameter 33 is set to value of 01
			
DATA format:	Each byte is split into 2 nybbles and sent separately
				as 2 bytes with the high nybble set to zero.  The low
				nybble of the original byte is sent first.
				For example, a "D3" is sent as "03" followed by a "OD".*/
				

int	*ReadParameter(parameter)
int	parameter;/*SHOULD THIS BE OF TYPE Short?*/
/*"Parameter"	READ any one of the 100 Soundprocess Parameters.*/
/*	CODE:	$03*/
{
	int	*ptr;

	/*DBG"ReadParameter %d\n",parameter);*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x03);/*READ parameter*/
		TxMIDIA(parameter);/*Parameter number 0-99*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Parameter" message or a
		 "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}/*end if connected*/
	else return(NULL);
}

WriteParameter(parameter,DATA)
int	parameter,DATA;
/*"Parameter"	WRITE any one of the 100 Soundprocess Parameters.*/
/*	CODE:	$43*/
{

	/*DBG"WriteParameter %d with Data=%d\n",parameter,DATA);*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x43);/*WRITE parameter*/
		TxMIDIA(parameter);/*Parameter number0-99*/
		/*DBG"DATA=%d\t",DATA);
		DBG"LODATA=%x\t",0x0F&DATA);
		DBG"HIDATA=%x\n",(0xF0&DATA)/0x0F);*/
		TxMIDIA(0x0F&DATA);/*Lo Nybble*/
		TxMIDIA((0xF0&DATA)/0x0F);/*Hi Nybble*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		GetStatus();
		SendFrontPanelControl();
	}/*end if connected*/
}

int	*ReadPatchParms(PatchNum)
int	PatchNum;
/*			READ or WRITE any of the 48 PATCH PARAMETER BLOCKS.
			Parameters [61]-[84] if both Oscillator Pairs and
			Parameters [85]-[98] form the DATA block.  Note that 
			each Patch can be given an 8 character PATCH NAME.*/
/*	CODE:	$04*/
{
	int	*ptr;

	/*DBG"ReadPatchParms\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x04);/*Read PATCH PARAMETER BLOCK*/
		TxMIDIA(PatchNum);/*Patch Number 1-48*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a either a Write "Patch Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}/*end if connected*/
	else return(NULL);
}
WritePatchParms(PatchNum,DATA)
int	PatchNum,*DATA;
/*			READ or WRITE any of the 48 PATCH PARAMETER BLOCKS.
			Parameters [61]-[84] if both Oscillator Pairs and
			Parameters [85]-[98] form the DATA block.  Note that 
			each Patch can be given an 8 character PATCH NAME.*/
/*	CODE:	$44*/
{
	int	x,y;
	long	finalTicks;
	/*DBG"WritePatchParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x44);/*Write PATCH PARAMETER BLOCK*/
		TxMIDIA(PatchNum);/*Patch Number 1-48*/
		for(n=0;n<=69;++n){
			/*PATCH PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
			DBG"DATA[%d]=%x\n",n,DATA[n]);
		}
		TxMIDIA(0xF7);/*EOX*/
		/*Delay because buffer may be overflowing*/
		/*Delay (MAXTICKS, &finalTicks);*/
	/*	for(x=0;x<MAXDELAY;++x){
		y=x;
		}
		DBG"finalTicks=%lx\n",finalTicks);*/
		/*SP returns a "STATUS" message*/
		/*	PATCH PARAMETER BLOCK - 70 bytes*/
		/*	Byte offset		Parameters
		0-23			[61]-[84] of Oscillator Pair 1
		24-47			[61]-[84] of Oscillator Pair 2
		48-61			[85]-[98]
		62-69			8 ASCII characters for Patch Name*/
		/*DBG"Status message=%d\n",SuckMIDI(MODEM));*/
		SendFrontPanelControl();
	}/*end if connected*/
}
int	*ReadConfigParms()
/*			READ or WRITE the CONFIGURATION PARAMETER BLOCK.
			Parameters [31]-[53] form the DATA block*/
/*	CODE:	$05*/
{
	int	*ptr;

	/*DBG"ReadConfigParms\n");*/
	FlushMIDI(SerialPort);
	/*DBG"Connect status=%d\n",Connected());*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
	/*DBG"Connect status=%d\n",ConnectStatus);*/
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x05);/*Read CONFIGURATION PARAMETER BLOCK*/
		TxMIDIA(0x00);
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Configuration Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}

WriteConfigParms(DATA)
int	*DATA;
/*			READ or WRITE the CONFIGURATION PARAMETER BLOCK.
			Parameters [31]-[53] form the DATA block*/
/*	CODE:	$45*/
{
	/*DBG"WriteConfigParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x45);/*Write CONFIGURATION PARAMETER BLOCK*/
		TxMIDIA(0x00);
		for(n=0;n<23;++n){
		/*DBG"DATA[%d]=%d\n",n,DATA[n]);*/
			/*CONFIGURATION PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	CONFIGURATION PARAMETER BLOCK - 23 bytes*/
		/*	Byte offset		Parameters
		0-22			[31]-[53]*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadProgramParms(ProgNum)
int	ProgNum;
/*			READ or WRITE any of the 32 PROGRAM PARAMETER BLOCKS.
			Parameters [00]-[11] of each Program form the DATA block*/
/*	CODE:	$06*/
{
	int	*ptr;
	/*static	int	Data[100];*/

	/*DBG"ReadProgramParms ProgNum=%d\n",ProgNum);*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x06);/*Read PROGRAM PARAMETER BLOCK*/
		TxMIDIA(ProgNum);/*Program number*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Programs Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}

WriteProgramParms(ProgNum,DATA)
int	ProgNum,*DATA;
/*			READ or WRITE any of the 23 PROGRAM PARAMETER BLOCKS.
			Parameters [00]-[11] of each Program form the DATA block*/
/*	CODE:	$46*/
{
	/*DBG"WriteProgramParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x46);/*Write PROGRAM PARAMETER BLOCK*/
		TxMIDIA(ProgNum);/*Program Number 1-32*/
		for(n=0;n<12;++n){
			/*PROGRAM PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	PROGRAM PARAMETER BLOCK - 12 bytes*/
		/*	Byte offset		Parameters
		0-11			[00]-[11]*/
		GetStatus();
		SendFrontPanelControl();
	}	
}
int	*ReadWavesampParms(WaveSampNum)
int	WaveSampNum;
/*			READ or WRITE any of the 16 WAVESAMPLE PARAMETER BLOCKS.
			Parameters [56]-[58] of each Wavesample form the DATA block*/
/*	CODE:	$07*/
{
	int	*ptr;

	/*DBG"ReadWavesampParms\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x07);/*Read WAVESAMPLE PARAMETER BLOCK*/
		TxMIDIA(WaveSampNum);/*Wavesample number 1-16*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Wavesample Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteWavesampParms(WaveSampNum,DATA)
int	WaveSampNum,*DATA;
/*			READ or WRITE any of the 16 WAVESAMPLE PARAMETER BLOCKS.
			Parameters [56]-[58] of each Wavesample form the DATA block*/
/*	CODE:	$47*/
{
	/*DBG"WriteWavesampParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x47);/*Write WAVESAMPLE PARAMETER BLOCK*/
		TxMIDIA(WaveSampNum);/*Wavesample number 1-16*/
		for(n=0;n<3;++n){
			/*WAVESAMPLE PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	WAVESAMPLE PARAMETER BLOCK - 3 bytes*/
		/*	Byte offset		Parameters
		00-02			[56]-[58]*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadWaveParms(WaveNum)
int	WaveNum;
/*			READ or WRITE any of the 56 WAVE PARAMETER BLOCKS.
			Parameters [18]-[30] of each Wave form the DATA block*/
/*	CODE:	$08*/
{
	int	*ptr;

	/*DBG"ReadWaveParms\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x08);/*Read WAVE PARAMETER BLOCK*/
		TxMIDIA(WaveNum);/*Wave number 17-72*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Wave Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteWaveParms(WaveNum,DATA)
int	WaveNum,*DATA;
/*			READ or WRITE any of the 56 WAVE PARAMETER BLOCKS.
			Parameters [18]-[30] of each Wave form the DATA block*/
/*	CODE:	$48*/
{
	/*DBG"WriteWaveParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x48);/*Write WAVE PARAMETER BLOCK*/
		TxMIDIA(WaveNum);/*Wave number 17-72*/
		for(n=0;n<12;++n){
			/*WAVE PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
	/*SP returns a "STATUS" message*/
	/*	WAVESAMPLE PARAMETER BLOCK - 12 bytes*/
	/*	Byte offset		Parameters
		00-11			[18]-[30]*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadWavesamp(WaveNum)
int	WaveNum;
/*			READ or WRITE any of the 16 WAVESAMPLES.*/
/*	CODE:	$09*/
{
	int	*ptr;

	/*DBG"ReadWavesamp\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x09);/*Read WAVESAMPLE*/
		TxMIDIA(WaveNum);/*Wave number 1-16*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Wavesample" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteWavesamp(WaveNum,DATA)
int	WaveNum,*DATA;
/*			READ or WRITE any of the 16 WAVESAMPLES.*/
/*	CODE:	$49*/
{
	/*DBG"WriteWavesamp\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x49);/*Write WAVESAMPLE*/
		TxMIDIA(WaveNum);/*Wave number 17-72*/
		for(n=0;n<23;++n){
			/*WAVESAMPLE in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	WAVESAMPLE*/
		/*	_Byte offset_	_Description_
		00-4095			Wavesamples 1-8
		00-8191			Wavesamples 9-16
		Valid values for the data in Wavesamples are $01 - $0FF.
		A value of $80 will produce zero volts at the output.
		Values of $00 are normally avoided since they are used 
		as loop markers in the Mirage hardware which cause the 
		oscillators to stop.*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadWave(WaveNum)
int	WaveNum;
/*			READ or WRITE any of the 56 WAVES.*/
/*	CODE:	$0A*/
{
	int	*ptr;

	/*DBG"ReadWave\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0A);/*Read WAVE*/
		TxMIDIA(WaveNum);/*Wave number 17-72*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Wave" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteWave(WaveNum,DATA)
int	WaveNum,*DATA;
/*			READ or WRITE any of the 56 WAVES.*/
/*	CODE:	$4A*/
{
	/*DBG"WriteWave\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x4A);/*Write WAVE*/
		TxMIDIA(WaveNum);/*Wave number 17-72*/
		for(n=0;n<256;++n){
			/*WAVE in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	WAVE - 256 bytes*/
		/*	Valid values for waves are $01 - $FF. A value of $80 will 
		produce zero volts at the output.  Values of $00 are used as 
		loop markers in the Mirage hardware which cause the oscillators to stop
	
		This message handles only single pages at a time.  If a Wave is 
		larger than one page, multiple "Wave" Dump messages should be 
		made.  For example, if Wave 21 is four pages long, the external 
		computer should dump Waves 21, 22, 23, and 24 using four consecutive 
		"Wave"Dump messages.*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadKbdTunTab(WaveNum)
int	WaveNum;
/*			READ or WRITE the KEYBOARD TUNING TABLE.*/
/*	CODE:	$0B*/
{
	int	*ptr;

	/*DBG"ReadKbdTunTab\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0B);/*Read KEYBOARD TUNING TABLE*/
		TxMIDIA(0x00);
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Keyboard Tuning Table" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteKbdTunTab(WaveNum,DATA)
int	WaveNum,*DATA;
/*			READ or WRITE the KEYBOARD TUNING TABLE.*/
/*	CODE:	$4B*/
{
	/*DBG"WriteKbdTunTab\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x4B);/*Write KEYBOARD TUNING TABLE*/
		TxMIDIA(0x00);
		for(n=0;n<264;++n){
			/*KEYBOARD TUNING TABLE in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*	KEYBOARD TUNING TABLE*/
		/*	264 bytes of coarse (00-09) and fine($00-$FF) note tuning pairs*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadETaST()
/*			READ or WRITE the ENVELOPE TIME AND SLOPE TABLE.*/
/*	CODE:	$0C*/
{
	int	*ptr;

	/*DBG"ReadETaST\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0C);/*Read ENVELOPE TIME AND SLOPE TABLE*/
		TxMIDIA(0x00);
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Envelope Time and Slope Table" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteETaST(DATA)
int	*DATA;
/*			READ or WRITE the ENVELOPE TIME AND SLOPE TABLE.*/
/*	CODE:	$4C*/
{
	/*DBG"WriteETaST\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x4C);/*Write ENVELOPE TIME AND SLOPE TABLE*/
		TxMIDIA(0x00);
		for(n=0;n<128;++n){
			/*ENVELOPE TIME AND SLOPE TABLE in DATA format(128 bytes*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadDefaultPtchParms(PatchNum)
int	PatchNum;
/*			READ or WRITE the DEFAULT PATCH PARAMETER BLOCK.*/
/*	CODE:	$0D*/
{
	int	*ptr;

	/*DBG"ReadDefaultPtchParms\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0D);/*Read DEFAULT PATCH PARAMETER BLOCK*/
		TxMIDIA(PatchNum);/*Patch Number 1-48*/
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "Default Patch Parameters" message
		 or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteDefaultPtchParms(PatchNum,DATA)
int	PatchNum,*DATA;
/*			READ or WRITE the DEFAULT PATCH PARAMETER BLOCK.*/
/*	CODE:	$4D*/
{
	/*DBG"WriteDefaultPtchParms\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x4D);/*Write DEFAULT PATCH PARAMETER BLOCK*/
		TxMIDIA(PatchNum);/*Patch Number 1-48*/
		for(n=0;n<62;++n){
			/*DEFAULT PATCH PARAMETER BLOCK in DATA format*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*DEFAULT PATCH PARAMETER BLOCK - 62 bytes*/
		/*_Byte offset_		_Parameters_
		0-23			[61]-[84] of Oscillator Pair 1
		24-47			[61]-[84] of Oscillator Pair 2
		48-61			[85]-[98]*/
		GetStatus();
		SendFrontPanelControl();
	}
}
int	*ReadLFOTable()
/*			READ or WRITE the LFO Table.*/
/*	CODE:	$0E*/
{
	int	*ptr;

	/*DBG"ReadLFOTable\n");*/
	FlushMIDI(SerialPort);
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0E);/*Read LFO TABLE*/
		TxMIDIA(0x00);
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns either a WRITE "LFO TABLE" message
		or a "STATUS" message if there is an error*/
		ptr=GetStatus();
		SendFrontPanelControl();
		return(ptr);
	}
	else return(NULL);
}
WriteLFOTable(DATA)
int	*DATA;
/*			READ or WRITE the LFO Table.*/
/*	CODE:	$4E*/
{
	/*DBG"WriteLFOTable\n");*/
	FlushMIDI(SerialPort);/*clear buffer for get status*/
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x4E);/*Write LFO TABLE*/
		TxMIDIA(0x00);
		for(n=0;n<256;++n){
			/*LFO TABLE in DATA format(256 bytes)*/
			TxMIDIA(0x0F&DATA[n]);/*Lo Nybble*/
			TxMIDIA((0xF0&DATA[n])/0x0F);/*Hi Nybble*/
			DBG"DATA[%d]=%x\n",n,DATA[n]);
		}
		TxMIDIA(0xF7);/*EOX*/
		/*SP returns a "STATUS" message*/
		/*GetStatus();*/
		SendFrontPanelControl();
	}
}
LoadSndBnk(BankNum)
int	BankNum;
/*			Loads a Sound Bank from disk.*/
/*	CODE:	$0F*/
{
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x0F);/*LOAD SOUND BANK*/
		TxMIDIA(BankNum);/*Bank Number 1-3*/
		TxMIDIA(0xF7);/*EOX*/
		SendFrontPanelControl();
	}
}
SaveSndBnk(BankNum)
int	BankNum;
/*			Saves a Sound Bank from disk.*/
/*	CODE:	$10*/
{
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x10);/*SAVE SOUND BANK*/
		TxMIDIA(BankNum);/*Bank Number 1-3*/
		TxMIDIA(0xF7);/*EOX*/
		SendFrontPanelControl();
	}
}
ExecuteDiskFunction()
/*			Executes Disk Function specified by Parameters[13]-[16].*/
/*	CODE:	$11*/
{
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x11);/*EXECUTE DISK FUNCTION*/
		TxMIDIA(0xF7);/*EOX*/
		SendFrontPanelControl();
	}
}
CalculateWave()
/*			Calculates Wave specified by Parameters[18]-[30].*/
/*	CODE:	$12*/
{
	if((ConnectStatus=Connected())==ASSUMED_CONNECTED){
		SendComputerControl();
		TxMIDIA(0xF0);/*System Exclusive*/
		TxMIDIA(0x0F);/*Ensoniq Code*/
		TxMIDIA(0x7F);/*Soundprocess code*/
		TxMIDIA(0x12);/*CALCULATE WAVE*/
		TxMIDIA(0xF7);/*EOX*/
		SendFrontPanelControl();
	}
}

/*--------------------------------------------------------------*/
/*	M i d i M e r g e r
	Nick Rothwell, December '88.
 */
		
assert(message, cond)
char *message;
Boolean cond;
{
	if (!cond)  midiError(message);
}

diagnostic(template, a, b, c, d, e, f)
char *template;
{
	printf(template, a, b, c, d, e, f);
}

/*	diagnostics: uncomment the first #define if you want them. */

/*	#define DIAGNOSTIC(args)	diagnostic args; */
#define DIAGNOSTIC(args)	;	/*Just the semicolon. */

/*	messageSize: how many data bytes to a message with this status? */
COUNT messageSize(status)
BYTE status;
{
	switch (status&0xF0)		/*	Discard lowest nybble (it's the channel,
									except for the system messages). */
	{
		case 0x80:				/*	NOTE OFF. */
		case 0x90:				/*	NOTE ON. */
		case 0xA0:				/*	POLYPHONIC AFTERTOUCH. */
		case 0xB0:				/*	CONTROL CHANGE. */
			return(2);

		case 0xC0:				/*	PROGRAM CHANGE. */
		case 0xD0:				/*	CHANNEL AFTERTOUCH. */
			return(1);
			
		case 0xE0:				/*	PITCH-WHEEL. */
			return(2);
			
		case 0xF0:				/*	SYSTEM MESSAGE... */
			switch (status)
			{
			   /* Common: */
				case 0xF0:		/*	START OF EXCLUSIVE. */
					return(INFINITY);
					
				case 0xF1:		/*	MIDI TIME CODE 1/4 FRAME. */
					return(2);
					
				case 0xF2:		/*	SONG POSITION POINTER. */
					return(2);
					
				case 0xF3:		/*	SONG SELECT. */
					return(1);
					
				case 0xF4:		/*	undefined. */
				case 0xF5:		/*	undefined. */
					midiError("Unexpected status byte: 0xF4/0xF5");
					
				case 0xF6:		/*	TUNE REQUEST. */
				case 0xF7:		/*	END OF EXCLUSIVE. */
					return(0);
					
			   /* Realtime: */
				case 0xF8:		/*	TIMING CLOCK. */
				case 0xF9:		/*	undefined. */
				case 0xFA:		/*	START. */
				case 0xFB:		/*	CONTINUE. */
				case 0xFC:		/*	STOP. */
				case 0xFD:		/*	undefined. */
				case 0xFE:		/*	ACTIVE SENSING. */
				case 0xFF:		/*	SYSTEM RESET. */
					midiError("Unexpected real-time byte.");
			}
	}
	
	midiError("messageSize: couldn't switch");
}

void channelise(port, channel)
PORT port;
int channel;
{
	channelling[port] = TRUE;
	mockChannel[port] = channel;
}

void noChannelise(port)
PORT port;
{
	channelling[port] = FALSE;
}

void putByte(port, byte)
PORT port;
BYTE byte;
{
	switch (port)
	{
		case MODEM:		TxMIDIA(byte);	break;
		case PRINTER:	TxMIDIB(byte);
	}
}

BYTE mustReadByte(port)
PORT port;
{
	long input;
	
	do
	{
		input = ((port == MODEM) ? RxMIDIA() : RxMIDIB());
	}
	while (input == 0L);
	
	return(input&0xFF);
}

/*	swallowRealtime: passed a byte by reference. If the byte is a
	System real-time byte, echo it out and busy-wait for a real one, and
	assign the byte with this. swallowRealtime is fine when half way
	through processing a message, but DON'T call it when waiting for a
	message, as then an arriving real-time byte will have you busy-wait
	until the next interesting input. */
	
static swallowRealtime(input, output, byte)
PORT input, output;
BYTE *byte;
{
	while (((*byte)&REALTIME) == REALTIME)
	{
		if (*byte != ACTIVE_SENSE)  putByte(output, *byte);
				/*	Don't echo active sensing bytes. */
		*byte = mustReadByte(input);
	}
}

BYTE channeliseByte(byte, channel)
BYTE byte;
int channel;
{
	int topBits = byte&0xF0;

	if (topBits == 0xF0)			/* Don't do the system messages. */
		return(byte);
	else
		return(topBits|(channel-1));
}

/*	echoMessage: we've just seen "firstByte" on the input port, so we
	swallow an entire MIDI message. "firstByte" may be a status byte, or
	we may have to assume running status. */

echoMessage(input, output, firstByte)
PORT input, output;
BYTE firstByte;
{
	int dataBytesIn;
	COUNT len, i;
	BYTE nextByte;
	
	DIAGNOSTIC(("echoMessageA: %x\n", firstByte))
	
	if (firstByte&TOP_BIT)				/*	Status byte? */
	{
	  /*I think it's safe to channelise the status byte first, and then
	  	use the new one for input running status. If the external device
	  	changes channel, it will re-send status byte, but I'll just see
	  	it as running status. */
	  	
	  	if (channelling[input])
	  		firstByte = channeliseByte(firstByte, mockChannel[input]);
	  		
		inputStatus[input] = firstByte;
		dataBytesIn = 0;			/*	Haven't read any data bytes yet.
										(there may not be any!) */
	}
	else
		dataBytesIn = 1;			/*	We have the first data byte. */
		
	if (inputStatus[input] != outputStatus[output])
						/*	Input status byte differs from the
							running status byte on the output. */
	{
		putByte(output, inputStatus[input]);
		outputStatus[output] = inputStatus[input];
		DIAGNOSTIC(("Set output status %x\n", outputStatus[output]))
	}
	
	if (dataBytesIn == 1)  putByte(output, firstByte);
									/*	Echo out the first data byte, if
										we've read it. */
										
	len = messageSize(inputStatus[input]);
	DIAGNOSTIC(("Message size(%x)=%d\n", inputStatus[input], len))
	for (i = dataBytesIn; i < len; i++)
	{		/*	Read and echo the outstanding message, but be prepared for
				a status byte before the loop exits - we do System Exclusives
				by assuming infinite length, and dropping out when we hit
				the EOX. */
		nextByte = mustReadByte(input);
		swallowRealtime(input, output, &nextByte);
		if (nextByte & TOP_BIT)		/*	Yup, here's a status byte. It should
										only be an EOX, and we should only be
										processing an SOX. */
		{
			assert("Unexpected status byte",
				   (nextByte == EOX) && (inputStatus[input] == SOX)
				  );
			putByte(output, EOX);
			outputStatus[output] = EOX;
			return;
		}
		else
			putByte(output, nextByte);
	}
	
}

/*	Idle: this *MUSTN'T* be called if the Mac application is half way
	through outputting a message. It can't, I hope, since I only provide
	routines for outputting entire messages. */
void idleMidi(input, output)
PORT input, output;
{
	long inWord;
	BYTE inRealtime;
	Boolean going = TRUE;
	
	while (going)
	{
	   /*Assumption: we NEVER leave external MIDI messages half-done. */
		inWord = ((input == MODEM) ? RxMIDIA() : RxMIDIB());
		if (inWord != 0L)		/*	Something from external source. */
		{
			if ((inRealtime = (inWord&REALTIME)) == REALTIME)
			{					/*	Real-time: just echo and return. */
				DIAGNOSTIC(("Real-time idle.\n"))
				
				if (inRealtime != ACTIVE_SENSE)
					putByte(output, inRealtime);
					
				going = FALSE;
			}
			else
				echoMessage(input, output, inWord&0xFF);
		}						/*	Swallow and echo the entire message,
									loop round to see if there's more. */
		else
			going = FALSE;		/*	If there's nothing, return. */
	}
}

/*	transmitMidi: takes a message (sequence of bytes), the first of which *MUST*
	be a status byte. It interprets this to calculate the message length, and
	outputs the message atomically.
		System exclusives must have the terminating EOX, which is also sent
	out. */
	
void transmitMidi(port, message)
PORT port;
BYTE *message;
{
	BYTE status = *message, b;
	COUNT len, i;
	assert("sendMidiA: expecting status byte", (status & TOP_BIT) != 0);
	
	if (outputStatus[port] != status)
	{
		putByte(port, status);
		outputStatus[port] = status;
	}
	
	len = messageSize(status);
	for (i = 0; i < len; i++)
	{
		b = message[i+1];
		if (b & TOP_BIT)	/*	Status byte? */
		{
			assert("transmitMidi: unexpected status byte",
				   (status == SOX) && (b == EOX)
				  );
			putByte(port, EOX);
			outputStatus[port] = EOX;
			return;
		}
		else
			putByte(port, b);
	}
}

void startMidi(port)
PORT port;
{
	switch (port)
	{
		case MODEM:		InitSCCA();	break;
		case PRINTER:	InitSCCB();
	}
}

void stopMidi(port)
PORT port;
{
	switch (port)
	{
		case MODEM:		ResetSCCA();	break;
		case PRINTER:	ResetSCCB();
	}
}

/*-------------FlushMIDI-----------------*/
/*clears the queue for a given port, by RxMIDI.  If no data is
in the queue after 1000 loops, it is assumed that the queue is empty*/
/*eventually write a routine to reset the queue pointers*/
FlushMIDI(port)
PORT	port;
{
long	input;
int		i=0;
extern	int	RxQEmptyA;

	/*DBG"\tFlushing MIDI data\n");*/
	/*DBG"RxQEmptyA=0x%x\n",RxQEmptyA);*/
	while(TRUE)
	{
		input = ((port == MODEM) ? RxMIDIA() : RxMIDIB());
		if(input==0L){
			++i;
			/*DBG"empty queue i=%d\n",i);*/
		}
		else{
			/*DBG"i=%d	input=0x%lx\n",i,input);*/
			i=0;
		}
	if(i>20)	return;
	}
	/*CR*/
}
AllNotesOff()
{
int	note_num,NoteOff;

/*TxMIDIA(0xb0);
TxMIDIA(0x7b);
TxMIDIA(0x00);
*/
	for(NoteOff=0x80;NoteOff<=0x8F;NoteOff++){
		for(note_num=36;note_num<=128;note_num++){
			TxMIDIA (NoteOff);
			TxMIDIA (note_num);
			TxMIDIA (64);
			/*MIDIDelay(1);*/
		}
	}
	
}

SetOscPair(WhichPair)
int	WhichPair;
{
	WriteParameter(60,WhichPair);/*set osc pair*/
}

