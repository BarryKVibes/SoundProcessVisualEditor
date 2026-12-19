#include	<stdio.h>
#define	DBG	fprintf(fp,

extern	int		CF,Q,FiltKbdTrack,MaxFiltFreq;
extern	int		Transpose;
extern	FILE	*fp,*fopen();
extern	int		DebugOn;
extern	int		*ReadPatchParms();
extern	int		Attack[3][6],Peak[3][6],Decay[3][6],Sustain[3][6];
extern	int		Release[3][6],Decay_kbd[3][6],Peak_vs[3][6],Sustain_vs[3][6];
extern	int		Coarse[4],Fine[4];/*tuning parameters*/
extern	int		OscWave[4];
extern	int		OscAlg[2];
extern	int		WhichSplit;
extern	int		LFO[4],LFO_Depth[2],Switch[4];
extern	int		Volume[7];
extern	int		ReTrigTime[2],RepeatCntr[2];
extern	char	PatchName[10];

/*Patch Parms Module*/
/*char	*GetPatchParms(thePatch)*/
GetPatchParms(thePatch,Name)
int	thePatch;
	char	Name[];
{
	int		n;
	int		dummy;
	int		*Data;
	
	/*DBG"in GetPatchParms\n");*/
	if((Data=ReadPatchParms(thePatch))!=NULL){/*if Data OK*/
		Name[0]='\0';
		/*parameter 61-84 of Osc Pair1*/
		/*parameter 61-84 of Osc Pair2*/
		/*parameter 85-98*/
		Attack[0][WhichSplit]=Data[0];
		Peak[0][WhichSplit]=Data[1];
		Decay[0][WhichSplit]=Data[2];
		Sustain[0][WhichSplit]=Data[3];
		Release[0][WhichSplit]=Data[4];
		Decay_kbd[0][WhichSplit]=Data[5];
		Peak_vs[0][WhichSplit]=Data[6];
		Sustain_vs[0][WhichSplit]=Data[7];
		Coarse[0]=Data[8];
		Fine[0]=Data[9];
		Coarse[1]=Data[10];
		Fine[1]=Data[11];
		OscWave[0]=Data[12];
		OscWave[1]=Data[13];
		OscAlg[0]=Data[14];
		LFO[0]=Data[15];
		LFO[1]=Data[16];
		Switch[1]=Data[17];
		Switch[0]=Data[18];
		Volume[0]=Data[19];
		Volume[1]=Data[20];
		Volume[4]=Data[21];
		ReTrigTime[0]=Data[22];
		RepeatCntr[0]=Data[23];

		Attack[1][WhichSplit]=Data[24];
		Peak[1][WhichSplit]=Data[25];
		Decay[1][WhichSplit]=Data[26];
		Sustain[1][WhichSplit]=Data[27];
		Release[1][WhichSplit]=Data[28];
		Decay_kbd[1][WhichSplit]=Data[29];
		Peak_vs[1][WhichSplit]=Data[30];
		Sustain_vs[1][WhichSplit]=Data[31];
		Coarse[2]=Data[32];
		Fine[2]=Data[33];
		Coarse[3]=Data[34];
		Fine[3]=Data[35];
		OscWave[2]=Data[36];
		OscWave[3]=Data[37];
		OscAlg[0]=Data[38];
		LFO[2]=Data[39];
		LFO[3]=Data[40];
		Switch[3]=Data[41];
		Switch[2]=Data[42];
		Volume[2]=Data[43];
		Volume[3]=Data[44];
		Volume[5]=Data[45];
		ReTrigTime[1]=Data[46];
		RepeatCntr[1]=Data[47];

		Attack[2][WhichSplit]=Data[48];
		Peak[2][WhichSplit]=Data[49];
		Decay[2][WhichSplit]=Data[50];
		Sustain[2][WhichSplit]=Data[51];
		Release[2][WhichSplit]=Data[52];
		Decay_kbd[2][WhichSplit]=Data[53];
		Peak_vs[2][WhichSplit]=Data[54];
		Sustain_vs[2][WhichSplit]=Data[55];
		CF=Data[56];
		Q=Data[57];
		FiltKbdTrack=Data[58];
		MaxFiltFreq=Data[59];
		Transpose=Data[60];
		Volume[6]=Data[61];

		for(n=62;n<=69;++n){
			Name[n-62]=Data[n];
		}
		Name[8]='\0';
		/*DBG"Received Name=%s\n",Name);*/
	}
	else{
		strcpy(Name,PatchName);
	}
}

SendPatchParms(thePatch,Name)
int	thePatch;
char	Name[];
{
	int	n,Data[70];
		/*parameter 61-84 of Osc Pair1*/
		/*parameter 61-84 of Osc Pair2*/
		/*parameter 85-98*/
/*array elements are [WhichEnv][WhichSplit]*/
		Data[0]=Attack[0][WhichSplit];
		Data[1]=Peak[0][WhichSplit];
		Data[2]=Decay[0][WhichSplit];
		Data[3]=Sustain[0][WhichSplit];
		Data[4]=Release[0][WhichSplit];
		Data[5]=Decay_kbd[0][WhichSplit];
		Data[6]=Peak_vs[0][WhichSplit];
		Data[7]=Sustain_vs[0][WhichSplit];
		Data[8]=Coarse[0];
		Data[9]=Fine[0];
		Data[10]=Coarse[1];
		Data[11]=Fine[1];
		Data[12]=OscWave[0];
		Data[13]=OscWave[1];
		Data[14]=OscAlg[0];
		Data[15]=LFO[0];
		Data[16]=LFO[1];
		Data[17]=Switch[1];
		Data[18]=Switch[0];
		Data[19]=Volume[0];
		Data[20]=Volume[1];
		Data[21]=Volume[4];
		Data[22]=ReTrigTime[0];
		Data[23]=RepeatCntr[0];

		Data[24]=Attack[1][WhichSplit];
		Data[25]=Peak[1][WhichSplit];
		Data[26]=Decay[1][WhichSplit];
		Data[27]=Sustain[1][WhichSplit];
		Data[28]=Release[1][WhichSplit];
		Data[29]=Decay_kbd[1][WhichSplit];
		Data[30]=Peak_vs[1][WhichSplit];
		Data[31]=Sustain_vs[1][WhichSplit];
		Data[32]=Coarse[2];
		Data[33]=Fine[2];
		Data[34]=Coarse[3];
		Data[35]=Fine[3];
		Data[36]=OscWave[2];
		Data[37]=OscWave[3];
		Data[38]=OscAlg[0];
		Data[39]=LFO[2];
		Data[40]=LFO[3];
		Data[41]=Switch[3];
		Data[42]=Switch[2];
		Data[43]=Volume[2];
		Data[44]=Volume[3];
		Data[45]=Volume[5];
		Data[46]=ReTrigTime[1];
		Data[47]=RepeatCntr[1];

		Data[48]=Attack[2][WhichSplit];
		Data[49]=Peak[2][WhichSplit];
		Data[50]=Decay[2][WhichSplit];
		Data[51]=Sustain[2][WhichSplit];
		Data[52]=Release[2][WhichSplit];
		Data[53]=Decay_kbd[2][WhichSplit];
		Data[54]=Peak_vs[2][WhichSplit];
		Data[55]=Sustain_vs[2][WhichSplit];
		Data[56]=CF;
		Data[57]=Q;
		Data[58]=FiltKbdTrack;
		Data[59]=MaxFiltFreq;
		Data[60]=Transpose;
		Data[61]=Volume[6];
		/*DBG"In send patch Parms Name=%s\n",Name);
		DBG"thePatch=%d\n",thePatch);*/
		for(n=62;n<=69;++n){
			Data[n]=Name[n-62];
			/*DBG"%c",Data[n]);*/
		}
		/*DBG"\n");*/
	WritePatchParms(thePatch,Data);
}
