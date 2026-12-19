#include"SP.h"
#define	HEXDISP			1			
#define	MIDINOTE		2			

extern	FILE		*fp,*fopen();
extern	int			DebugOn;
		int			UsingBigScreen=FALSE;
		int			OldMac;
		SysEnvRec 	env;
		WindowPtr	AlgSelectWind[2],ArchWind,KeysWind,MouseWind;
		DialogPtr	LoadDlg[3];
extern	DialogPtr	EnvDlg[3],FiltersDlg,HarmonicsDlg,LFOWaveDlg;
extern	DialogPtr	LFODlg[4],MidiProgDlg;
extern	WindowPtr	PaletteWind;
extern	DialogPtr	SplitDlg,SplitDlg;
extern	DialogPtr	TunerDlg[4],TransposeDlg[2],VolDlg[7];
extern	WindowPtr	WaveEdWind[4],WaveDlg[4];

extern	Boolean		PaletteWindIsVisible;

extern	int		SourceNum[3],DestinationNum[3];
extern	char	MIDIString[256];
extern	char	PatchName[10];
extern	int		PolyCh,OmniMode,MasterTune,OverFlow;
extern	int		PitchBend,MultiMode,LocalMode;

/*array elements are [WhichEnv][WhichSplit]*/
extern	int			Q,CF;/*Filter Resonance, Center Frequency*/
extern	int			FiltKbdTrack,MaxFiltFreq;
extern	int			HarmonicLevel[10];
extern	int		Switch[4];
extern	int		Attack[3][6],Peak[3][6],Decay[3][6],Sustain[3][6];
extern	int		Release[3][6],Decay_kbd[3][6],Peak_vs[3][6],Sustain_vs[3][6];
extern	int		OrigAttack[3][6],OrigPeak[3][6],OrigDecay[3][6];
extern	int		OrigSustain[3][6],OrigRelease[3][6],OrigDecay_kbd[3][6];
extern	int		OrigPeak_vs[3][6],OrigSustain_vs[3][6];
extern	int		TopKey[6];
extern	int		Patch[6];
extern	int		Program;
extern	int		WhichSplit;
extern	int		OscWave[4];
extern	int		OscAlg[2];
extern	int		Volume[7];
extern	int		Coarse[4],Fine[4];/*tuning parameters*/
extern	int		MIDI_Prog[16];
extern	int		SendOnlyOnOK;
extern	int 	left,right,top,bottom;
extern	Rect	screen,aBigRect;
extern	Rect	CoordsRect,charRect;
extern	int		charwidth,charheight;
extern	ControlHandle	CoordsBut,localButton,globalButton;
extern	Boolean			IsDefiningRgn;
/*extern	SpeechHandle	theSpeech;
extern	SpeechErr		theErr;
extern	Handle			theText;*/
		int		ConnectStatus=ASSUMED_CONNECTED;
		Boolean	SerialPort=0;/*0 Modem, 1=Printer*/
extern	int		TopKeyDisp;
extern	int		DebugOn;

Quit_Program()
{
	if(DebugOn){
		fclose(fp);
	}
	ResetSCCA();
	ResetSCCB();
	QuitTimer();
	SetEventMask(everyEvent-keyUpMask);/*reset back to default*/
	/*ExitToShell();*/
	SkelWhoa();
}

GrafPort	DeskPort;
reStartProc()
{
	Quit_Program();
}

InitAll()
{
	int	s,n,MachineType;
	
	SkelGetEnvirons (&env);
	InitSCCA();
/*	InitTimer(782);
	StartCounter();*/
	if(DebugOn){
		fp=fopen("!debug_file","w");
	}

	left=screenBits.bounds.left;
	right=screenBits.bounds.right;
	top=screenBits.bounds.top;
	bottom=screenBits.bounds.bottom;
	
	if(right>512 )	UsingBigScreen=TRUE;/* larger then 9" screen*/
	else if(bottom>342 )	UsingBigScreen=TRUE;
	else	UsingBigScreen=FALSE;
	
 	SetRect(&screen,
      screenBits.bounds.left, 
      screenBits.bounds.top + 20, 
      screenBits.bounds.right, 
      screenBits.bounds.bottom);
	SetRect(&aBigRect,-1000,-1000,1000,1000);
	IsDefiningRgn=FALSE;
	CoordsBut=localButton;

	/*Get connect status*/
	ConnectStatus=Connected();
	SourceNum[0]=1;DestinationNum[0]=1;
	SourceNum[1]=1;DestinationNum[1]=1;
	SourceNum[2]=0;DestinationNum[2]=1;
	/*	initialize variables of the parameters dialogs*/
	TopKey[0]=0x36;TopKey[1]=0x6f;TopKey[2]=0x5f;
	TopKey[3]=0x4f;TopKey[4]=0x3f;TopKey[5]=0x2f;

	Patch[0]=6;Patch[1]=12;Patch[2]=18;
	Patch[3]=24;Patch[4]=36;Patch[5]=48;
	strcpy(PatchName,"PtchName");
	Program=1;
	OscWave[0]=1;OscWave[1]=1;OscWave[2]=1;OscWave[3]=1;
	OscAlg[0]=1;OscAlg[1]=1;
	Switch[1]=3;Switch[2]=3;Switch[3]=3;Switch[4]=3;
	HarmonicLevel[0]=63;HarmonicLevel[1]=45;HarmonicLevel[2]=37;
	HarmonicLevel[3]=21;HarmonicLevel[4]=10;HarmonicLevel[5]=15;
	HarmonicLevel[6]=8;HarmonicLevel[7]=10;HarmonicLevel[8]=6;
	HarmonicLevel[9]=3;
	/*------the following parameters range from 0-31*/
	for(s=0;s<6;++s){
		OrigAttack[0][s]=Attack[0][s]=15;		OrigAttack[1][s]=Attack[1][s]=15;		OrigAttack[2][s]=Attack[2][s]=15;
		OrigPeak[0][s]=Peak[0][s]=28;			OrigPeak[1][s]=Peak[1][s]=31;			OrigPeak[2][s]=Peak[2][s]=31;
		OrigDecay[0][s]=Decay[0][s]=10;			OrigDecay[1][s]=Decay[1][s]=10;			OrigDecay[2][s]=Decay[2][s]=10;
		OrigSustain[0][s]=Sustain[0][s]=10;		OrigSustain[1][s]=Sustain[1][s]=10;		OrigSustain[2][s]=Sustain[2][s]=10;	
		OrigRelease[0][s]=Release[0][s]=15;		OrigRelease[1][s]=Release[1][s]=15;		OrigRelease[2][s]=Release[2][s]=15;
		OrigDecay_kbd[0][s]=Decay_kbd[0][s]=10;	OrigDecay_kbd[1][s]=Decay_kbd[1][s]=10;	OrigDecay_kbd[2][s]=Decay_kbd[2][s]=10;
		OrigPeak_vs[0][s]=Peak_vs[0][s]=10;		OrigPeak_vs[1][s]=Peak_vs[1][s]=10;		OrigPeak_vs[2][s]=Peak_vs[2][s]=10;
		OrigSustain_vs[0][s]=Sustain_vs[0][s]=10;OrigSustain_vs[1][s]=Sustain_vs[1][s]=10;OrigSustain_vs[2][s]=Sustain_vs[2][s]=10;
	}
	for(n=0;n<7;n++)	Volume[n]=32;
	/*tuning parameters*/
	Coarse[0]=5;Coarse[1]=1;Coarse[2]=2;Coarse[3]=3;
	Fine[0]=0x3a;Fine[1]=0xfe;Fine[2]=0x68;Fine[3]=0xa5;
	/*configuration parameters*/
	MIDI_Prog[0]=1;/*Midi channel 1 plays program 1*/
	MIDI_Prog[1]=8;	MIDI_Prog[2]=3;	MIDI_Prog[3]=16;
	MIDI_Prog[4]=20;MIDI_Prog[5]=32;MIDI_Prog[6]=17;MIDI_Prog[7]=6;
	MIDI_Prog[8]=1;MIDI_Prog[9]=15;MIDI_Prog[10]=26;MIDI_Prog[11]=14;
	MIDI_Prog[12]=30;MIDI_Prog[13]=17;MIDI_Prog[14]=10;MIDI_Prog[15]=4;
	PolyCh=1;/*parm 47 Poly channel 01-16*/
	OmniMode=1;/*parm 48 OmniMode On-Off*/
	MasterTune=49;/*parm 49 MasterTune 00-99*/
	OverFlow=0;/*parm 50 OverFlow On-Off*/
	PitchBend=12;/*parm 51 PitchBend 00-12*/
	MultiMode=1;/*parm 52 MultiMode On-Of*/
	LocalMode=1;/*parm 53 LocalMode On-Of*/
	Q=31;CF=50;/*Filter Resonance, Center Frequency*/
	FiltKbdTrack=31;MaxFiltFreq=40;
	WhichSplit=0;
	
	HarmonicsDlg=nil;
	FiltersDlg=nil;
	MidiProgDlg=nil;
	SplitDlg=nil;
	MouseWind=nil;
	KeysWind=nil;
	SplitDlg=nil;
	ArchWind=nil;
	LFOWaveDlg=nil;
	for(n=0;n<=2;++n) LoadDlg[n]=nil;;
	for(n=0;n<=1;++n) AlgSelectWind[n]=nil;
	for(n=0;n<=2;++n) EnvDlg[n]=nil;
	for(n=0;n<=1;++n) AlgSelectWind[n]=nil;
	for(n=0;n<=3;++n) WaveEdWind[n]=nil;
	for(n=0;n<=3;++n) WaveDlg[n]=nil;
	for(n=0;n<=3;++n) TunerDlg[n]=nil;
	for(n=0;n<=6;++n) VolDlg[n]=nil;
	for(n=0;n<=3;++n) LFODlg[n]=nil;
	for(n=0;n<=2;++n) TransposeDlg[n]=nil;
	PaletteWind=nil;
	PaletteWindIsVisible=FALSE;

	strcpy(MIDIString,"90 36 64");
	SendOnlyOnOK=FALSE;/*Send Parameters to Mirage on every change*/
	TopKeyDisp=HEXDISP;
	Define_AlgRect();/*define alg rects and all of mickey's arms etc*/
	MachineType=env.machineType;
	if((MachineType==envMac)||(MachineType==envXL)||
		(MachineType==envMachUnknown)||(MachineType==env512KE)){
		OldMac=TRUE;
	}
	else{
		OldMac=FALSE;
	}
}


