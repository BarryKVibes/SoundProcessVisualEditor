/*Save.c	Barry Kirsch	4/7/90*/
#include"SP.h"
#define	SAVE_PARMS		fprintf(fParms,
#define	SAVE_PREFS		fprintf(fPrefs,

extern	FILE		*fp,*fopen();
extern	int				DebugOn;
		Boolean			GetFileName();
extern	FILE			*fPrefs,*fParms,*fopen();
extern	int			DebugOn;

extern	int		PolyCh,OmniMode,MasterTune,OverFlow;
extern	int		PitchBend,MultiMode,LocalMode;
extern	int		HarmonicLevel[10];
extern	int		Q,CF;/*Filter Resonance, Center Frequency*/
extern	int		FiltKbdTrack,MaxFiltFreq;
extern	int		Switch[4];
extern	int		Attack[3][6],Peak[3][6],Decay[3][6],Sustain[3][6];
extern	int		Release[3][6],Decay_kbd[3][6],Peak_vs[3][6],Sustain_vs[3][6];
extern	int		TopKey[6];
extern	int		Patch[6];
extern	int		Program;
extern	int		WhichSplit;
extern	int		OscWave[4];
extern	int		Volume[7];
extern	int		Coarse[4],Fine[4];/*tuning parameters*/
extern	int		MIDI_Prog[16];

extern	int		Transpose[2];
extern	int		ReTrigTime[2],RepeatCntr[2];
extern	int		OscAlg[2];
extern	int		Switch[4];
extern	char	PatchName[10];/*need array for each split*/
extern	int		LFO[4];
extern	int		OscWave[4];

/*Preferences Global Variables*/
extern	int				SendOnlyOnOK;
extern	int 			left,right,top,bottom;
extern	Rect			screen,aBigRect;
extern	Rect			CoordsRect,charRect;
extern	int				charwidth,charheight;
extern	ControlHandle	CoordsBut,localButton,globalButton;
extern	Boolean			IsDefiningRgn;
extern	int				ConnectStatus;
extern	Boolean			SerialPort;
extern	int				TopKeyDisp;
extern	Boolean			PaletteWindIsVisible;

SaveParameters()
{
	int	n,m;
	
	char	theName[256],defaultName[256];
	int		good;
	char	theStr[255];

/*Need to make HFS compatible!*/
	sprintf(defaultName,"Patch %d Parameters",Patch[WhichSplit]);
	if(good=GetFileName(defaultName,theName)){
		CreateFile(theName,'TEXT','SPVE');/*Sound Process Parm List ID129*/
		fParms=fopen(theName,"a");
		if(fParms==NULL){
			sprintf(theStr,"Couldn't Open %s\n",theName);
			DoError(theStr);
		}
	}
	if(good && (fParms!=NULL)){
/*All of these should be read in from Mirage again!*/
		SAVE_PARMS"Program			%d\n",Program);
		SAVE_PARMS"Split			%d\n",WhichSplit+1);
		SAVE_PARMS"[%d]	TopKey		%d\n",2*WhichSplit,TopKey[WhichSplit]);
		SAVE_PARMS"[%d] Patch		%d\n",2*WhichSplit+1,Patch[WhichSplit]);
		SAVE_PARMS"\tPatchName		%s\n",PatchName);
		SAVE_PARMS"Parameter	Pair:		1	2\n\n");
		
		SAVE_PARMS"Volume Envelope\n");
		SAVE_PARMS"\t[61] Attack		\t%d	%d\n",Attack[0][WhichSplit],
													Attack[1][WhichSplit]);
		SAVE_PARMS"\t[62] Peak			%d	%d\n",Peak[0][WhichSplit],
													Peak[1][WhichSplit]);
		SAVE_PARMS"\t[63] Decay			%d	%d\n",Decay[0][WhichSplit],
													Decay[1][WhichSplit]);
		SAVE_PARMS"\t[64] Sustain		%d	%d\n",Sustain[0][WhichSplit],
													Sustain[1][WhichSplit]);
		SAVE_PARMS"\t[65] Release		%d	%d\n",Release[0][WhichSplit],
													Release[1][WhichSplit]);
		SAVE_PARMS"\t[66] Decay kbd		%d	%d\n",Decay_kbd[0][WhichSplit],
													Decay_kbd[1][WhichSplit]);
		SAVE_PARMS"\t[67] Peak vs		%d	%d\n",Peak_vs[0][WhichSplit],
													Peak_vs[1][WhichSplit]);
		SAVE_PARMS"\t[68] Sustain vs	\t%d	%d\n\n",Sustain_vs[0][WhichSplit],
													Sustain_vs[1][WhichSplit]);

		SAVE_PARMS"Osc A\n");
		SAVE_PARMS"\t[69] Octave		\t%d	%d\n",Coarse[0],Coarse[2]);
		SAVE_PARMS"\t[70] Fine			%d	%d\n",Fine[0],Fine[2]);
		SAVE_PARMS"\t[73] Waveform		%d	%d\n",OscWave[0],OscWave[2]);
		SAVE_PARMS"\t[80] Volume		\t%d	%d\n\n",Volume[0],Volume[3]);

		SAVE_PARMS"Osc B\n");
		SAVE_PARMS"\t[71] Octave		\t%d	%d\n",Coarse[1],Coarse[3]);
		SAVE_PARMS"\t[72] Fine			%d	%d\n",Fine[1],Fine[3]);
		SAVE_PARMS"\t[74] Osc			%d	%d\n",OscWave[1],OscWave[3]);
		SAVE_PARMS"\t[81] Volume		\t%d	%d\n\n",Volume[1],Volume[4]);

		SAVE_PARMS"LFO\n");
		SAVE_PARMS"\t[76] Freq			%d	%d\n",LFO[0],LFO[2]);
		SAVE_PARMS"\t[77] Depth			%d	%d\n",LFO[1],LFO[3]);
		SAVE_PARMS"\t[78] Switch		\t%d	%d\n",Switch[1],Switch[3]);

		SAVE_PARMS"Misc\n");
		SAVE_PARMS"\t[75] Algorithm		%d	%d\n",OscAlg[0],OscAlg[1]);
		SAVE_PARMS"\t[79] KBD Switch	\t%d	%d\n",Switch[0],Switch[2]);
		SAVE_PARMS"\t[82] Vol Track		%d	%d\n",Volume[2],Volume[5]);
		SAVE_PARMS"\t[83] Trig Time		%d	%d\n",ReTrigTime[0],ReTrigTime[1]);
		SAVE_PARMS"\t[84] Trig Cntr		%d	%d\n\n",RepeatCntr[0],RepeatCntr[1]);

		SAVE_PARMS"Filter\n");
		SAVE_PARMS"\t[89] Attack Rate		%d\n",Attack[2][WhichSplit]);
		SAVE_PARMS"\t[90] Peak				%d\n",Peak[2][WhichSplit]);
		SAVE_PARMS"\t[91] Decay Rate		\t%d\n",Decay[2][WhichSplit]);
		SAVE_PARMS"\t[92] Sustain			%d\n",Sustain[2][WhichSplit]);
		SAVE_PARMS"\t[93] Release Rate		%d\n",Release[2][WhichSplit]);
		SAVE_PARMS"\t[94] Decay kbd			%d\n",Decay_kbd[2][WhichSplit]);
		SAVE_PARMS"\t[95] Peak vs			%d\n",Peak_vs[2][WhichSplit]);
		SAVE_PARMS"\t[96] Sustain vs		\t%d\n",Sustain_vs[2][WhichSplit]);

		SAVE_PARMS"\t[85] Center Frequency	%d\n",CF);
		SAVE_PARMS"\t[86] Resonance			%d\n",Q);
		SAVE_PARMS"\t[87] Kbd Track			%d\n",FiltKbdTrack);
		SAVE_PARMS"\t[88] Max Frequency		%d\n\n",MaxFiltFreq);

		SAVE_PARMS"Patch\n");
		SAVE_PARMS"\t[97] Transpose			%d\n",Transpose[0]);
		SAVE_PARMS"\t[98] Volume				%d\n\n",Volume[6]);
		
		
		SAVE_PARMS"Wave\n");
		for(n=0;n<10;++n){
			SAVE_PARMS"\t[%d] Harmonic #%d Level	%d\n",21+n,n+1,HarmonicLevel[n]);
		}

		SAVE_PARMS"\nMIDI Configuratation\n");
		for(n=0;n<16;++n){/*we need to remember all 6 splits*/
			SAVE_PARMS"\t[%d] Ch #%d Program	%d\n",31+n,n+1,MIDI_Prog[n]);
		}
		SAVE_PARMS"\t[47] Poly Channel		%d\n",PolyCh);
		SAVE_PARMS"\t[48] Omni Mode			%d\n",OmniMode);
		SAVE_PARMS"\t[49] Master Tune		%d\n",MasterTune);
		SAVE_PARMS"\t[50] OverFlow			%d\n",OverFlow);
		SAVE_PARMS"\t[51] Pitch Bend		%d\n",PitchBend);
		SAVE_PARMS"\t[52] Multi Mode		%d\n",MultiMode);
		SAVE_PARMS"\t[53] Local Mode		%d\n\n",LocalMode);

		fclose(fParms);
	}/*end else good*/
}

SaveSPVEPreferences()
{
	fPrefs=fopen("SPVE Preferences","w");
	fclose(fPrefs);
}

Boolean	GetFileName(defaultName,name)
char	name[];
char	defaultName[];
{

	SFReply	myReply;
	Point	where;
	
	where.h=50;where.v=50;
	strcpy(name,"\0");
	CtoPstr(defaultName);
	SFPutFile(where,"\pSave Patch Parms as:",
		defaultName,NIL,&myReply);
	PtoCstr(defaultName);
	PtoCstr((char *)myReply.fName);
	strcat(name,myReply.fName);
	CtoPstr((char *)myReply.fName);
	return(myReply.good);
}

SaveLOCs(theWindow,WorB_LOC)
WindowPtr	theWindow;
int			WorB_LOC;/*1 if LOC;2 if LOC*/
{
	int	LOC_ID,x,y;
	Point	topLeft,bottomRight;
	WindowPtr	TempWindow,TempPort;

	GetPort(&TempPort);
	SetPort(theWindow);
	topLeft.h=theWindow->portRect.left;
	topLeft.v=theWindow->portRect.top;
	LocalToGlobal(&topLeft);
	if(theWindow!=nil){
		if((LOC_ID=GetLOC_ID(theWindow))!=0){
			WriteLOC(LOC_ID,topLeft.h,topLeft.v);
		}
	}
	else{
		DoError("Window DNE");
	}
	SetPort(TempPort);
}

GetLOC_ID(theWindow)
WindowPtr	theWindow;
{
#define	IF_THIS_IS_WINDOW(x)	if(((x)!=nil)&&(theWindow==(x)))
	extern	WindowPtr	AlgSelectWind[2],ArchWind,KeysWind,MouseWind;
	extern	DialogPtr	EnvDlg[3],FiltersDlg,HarmonicsDlg,LFOWaveDlg;
	extern	WindowPtr	MidiProgDlg,PaletteWind;
	extern	DialogPtr	SplitDlg,TunerDlg[4];
	extern	WindowPtr	WaveEdWind[4],WaveDlg[4];

	IF_THIS_IS_WINDOW(PaletteWind)				return	1001;
	else	IF_THIS_IS_WINDOW(WaveDlg[0])		return	1002;
	else	IF_THIS_IS_WINDOW(WaveDlg[1])		return	1003;
	else	IF_THIS_IS_WINDOW(WaveDlg[2])		return	1004;
	else	IF_THIS_IS_WINDOW(WaveDlg[3])		return	1005;
	else	IF_THIS_IS_WINDOW(LFOWaveDlg)		return	1006;
	else	IF_THIS_IS_WINDOW(AlgSelectWind[0])	return	1007;
	else	IF_THIS_IS_WINDOW(AlgSelectWind[1])	return	1008;
	else	IF_THIS_IS_WINDOW(HarmonicsDlg)		return	1009;
	else	IF_THIS_IS_WINDOW(SplitDlg)			return	1010;
	else	IF_THIS_IS_WINDOW(MidiProgDlg)		return	1011;
	else	IF_THIS_IS_WINDOW(TunerDlg[0])		return	1012;
	else	IF_THIS_IS_WINDOW(TunerDlg[1])		return	1013;
	else	IF_THIS_IS_WINDOW(TunerDlg[2])		return	1014;
	else	IF_THIS_IS_WINDOW(TunerDlg[3])		return	1015;
	else	IF_THIS_IS_WINDOW(ArchWind)			return	1016;
	else	IF_THIS_IS_WINDOW(EnvDlg[0])		return	1017;
	else	IF_THIS_IS_WINDOW(EnvDlg[1])		return	1018;
	else	IF_THIS_IS_WINDOW(EnvDlg[2])		return	1019;
	else	IF_THIS_IS_WINDOW(FiltersDlg)		return	1020;
	else	IF_THIS_IS_WINDOW(WaveEdWind[0])	return	1021;
	else	IF_THIS_IS_WINDOW(WaveEdWind[1])	return	1022;
	else	IF_THIS_IS_WINDOW(WaveEdWind[2])	return	1023;
	else	IF_THIS_IS_WINDOW(WaveEdWind[3])	return	1024;
	else	return	0;
}	