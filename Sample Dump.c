/*Mirage Sample Dump Program*/
/*Barry Kirsch 8/12/88*/

#include "SP.h"


extern	FILE	*fp,*fopen();
extern	int		DebugOn;
FILE	*fs;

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

	int		sine_val[500];
	int		StartAddress,EndAddress;

DumpDelay(time)
int time;/*number of milli seconds*/
{
long count;
	for(count=0;count<=time;count++) ;
	/*DBG"count= %d \n",count);*/
}

Sample_Dump(dump_type)
int	dump_type;
{
	long 	lo_midi_word[2000],hi_midi_word[2000];
	int		sample[2000];
	long	sample_num;
	Point	sample_pt;
	int		x,y,n;
	int		hor;
	int		LSB[2000],MSB[2000];
	long	temp_long;
	int		max_samples;
	
	/*clear_screen();*/
		ClearBuffer();
	TxMIDIA (SYS_EX);
	TxMIDIA (ENSONIQ);
	TxMIDIA (MIRAGE);
	switch(dump_type){
		case DUMP_CURRENT:
			TxMIDIA (WAVE_DUMP_REQ);
				/*extract non sample data*/
			/*for(n=1;n<=16;++n){
			 DBG"%lx\n",RxMIDIA());
			 }*/
		break;
		case DUMP_ABS:
			max_samples=EndAddress-StartAddress;
			/*DBG"start=%x,end=%x ",StartAddress,EndAddress);
			DBG"max_samples=%x\n",max_samples);*/
			TxMIDIA (WAVE_DUMP_ABS_REQ);
			TxMIDIA (StartAddress & 0xf);/*low nybble byte*/
			TxMIDIA ((StartAddress & 0xff)>>4);/*hi nybble low byte*/
			TxMIDIA ((StartAddress >> 8) & 0xf);/*low nybble high byte*/
			TxMIDIA (StartAddress >> 12);/*hi nybble high byte*/
			
			TxMIDIA (EndAddress & 0xf);/*low nybble byte*/
			TxMIDIA ((EndAddress & 0xff)>>4);/*hi nybble low byte*/
			TxMIDIA ((EndAddress >> 8) & 0xf);/*low nybble high byte*/
			TxMIDIA (EndAddress >> 12);/*hi nybble high byte*/
			/*extract non sample data*/
			for(n=1;n<=14;++n){
				while((temp_long=RxMIDIA())==0L);
				/*DBG"%lx\n",temp_long);*/
			 	}
			/*DBG"Sent SYS_EX=%x,ENSONIQ=%x,MIRAGE=%x,WAVE_DUMP_ABS_REQ=%x\n",SYS_EX,ENSONIQ,MIRAGE,WAVE_DUMP_ABS_REQ);
			DBG"Sent histart=%x,lostart=%x,hiend=%x,loend=%x\n",StartAddress >> 8,StartAddress & 0xff,EndAddress >> 8,EndAddress & 0xff);
			*/
		break;
		default:break;
	}/*end sw dump_type*/
	
	MoveTo(0,screenBits.bounds.bottom/2);
	LineTo(screenBits.bounds.right,screenBits.bounds.bottom/2);
	/*get first word f0 (Start of exclusive)*/

	sample_num=0;
	lo_midi_word[0]=0L;
	hi_midi_word[0]=0L;
	while((sample_num<max_samples) && ((lo_midi_word[sample_num] & 0xff)!=0xf7) && ((hi_midi_word[sample_num] & 0xff)!=0xf7)){
		++sample_num;
		while((lo_midi_word[sample_num]=RxMIDIA())==0L);
		while((hi_midi_word[sample_num]=RxMIDIA())==0L);
	}
	max_samples=sample_num;
	ClearBuffer();
	MoveTo(0,screenBits.bounds.bottom/2);
	sample_num=1;
	x=0;
	while((sample_num<max_samples)){
		LSB[sample_num]=lo_midi_word[sample_num] & 0xff;
		MSB[sample_num]=hi_midi_word[sample_num] & 0xff;
		/*DBGDBG"LSB=%x MSB=%x ",LSB[sample_num],MSB[sample_num]);*/
		sample[sample_num]=LSB[sample_num]+(MSB[sample_num]<<4);
		/*DBG"sample[%ld]=%x\n",sample_num,sample[sample_num]);*/
		LineTo(x,screenBits.bounds.bottom/2 - (sample[sample_num]-0x80));
		
		/*MoveTo(x,screenBits.bounds.bottom);
		Line(0,-sample[sample_num]);*/
		x+=1;
		++sample_num;
	}/*end while<500*/

}/*end sample dump*/

Get_Raw_Data()
{
	long 	raw_word;

		/*DBG"raw_word:\n");*/
	while((raw_word=RxMIDIA())!=0L);/*get rest*/
		{
		/*DBG"raw_word=%lx\n",raw_word);*/
		}
}/*end get raw*/


Draw_Sine(){
	int	x,y,z,hor;
	int	temp_val[16][16];
	
	if((fs=fopen("sine.hex","r"))==NULL){
		DoError("Can't open \"sine.hex\" file");
		SysBeep(1);
		SysBeep(1);
		return(0);
		}
	else DoError("File \"sine.hex\" opened OK");
	for(z=0;z<255;++z){
		sine_val[z]=0;
		}
	z=0;
	for(y=0;y<14;++y){
		for(x=0;x<16;++x){
			fscanf(fs,"%x",&temp_val[x][y]);
			sine_val[z]=temp_val[x][y];
			++z;
		}
		fscanf(fs,"\n");
	}
	/*DBG"z=%d\n",z);*/
	fclose(fs);
	MoveTo(0,screenBits.bounds.bottom/2);
	hor=0;
	for(z=0;z<255;++z){
		/*DBG"%x ",sine_val[z]);*/
		LineTo(hor,(screenBits.bounds.bottom)-sine_val[z]);
		++hor;
		}
	return(0);
}/*end draw sine*/

Send_Sine(){
	int	z;

	TxMIDIA (SYS_EX);
	TxMIDIA (ENSONIQ);
	TxMIDIA (MIRAGE);
	TxMIDIA (6);
	
	TxMIDIA (0x01);/*Page count LS nybble*/
	TxMIDIA (0x00);/*Page count MS nybble*/
/*DBG"sending sine to Mirage:\n");*/
	for(z=0;z<255;++z){
		TxMIDIA(sine_val[z]&0x0f);/*lo nyb*/
		TxMIDIA(sine_val[z]>>4);/*hi nyb*/
	/*MIDIDelay(1);*/
		}
		TxMIDIA(((z*2)+2) & 0x7f);/*checksum*/
}/*end send sine*/

KEY_PAD()	
{
	DialogPtr	whichDialog;		/*/ Dialog pointer for "Keypad Dialog"/*/
	unsigned short item_hit;	/*/ Dialog item that was hit/*/
	short	type;
	Rect	box;
	Handle	item;
	CursHandle	theCursor;
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	ControlHandle	checkHand1,checkHand2;
	/* external functions */
/*	extern	Str255		*CtoPstr();
	extern	char		*PtoCstr();*/

	int	initA,resetA,initB,resetB;
	char empty[1];			/* PStr */
	*empty = 0;

	whichDialog = GetNewDialog(KEYPAD_DIA_ID, 0, (WindowPtr)-1); /* Bring in dialog to front/*/
	
	/****************unhilite buttons**************************/
/*	HiliteDItem (whichDialog,INITSCCB_RADIO,255);	
	HiliteDItem (whichDialog,RESETSCCB_RADIO,255);*/

	item_hit = 0;
	/******************Event Loop While in Calculator Dialog Box***********************/
	while((item_hit !=QUIT_BUT)) {
		ModalDialog(0, &item_hit);	/*/ Do the dialog return item # hit/*/
		
		switch(item_hit){
			case BUT0:	Mirage_Keypad(0);	break;
 			case BUT1: 	Mirage_Keypad(1); 	break;
			case BUT2: 	Mirage_Keypad(2); 	break;
			case BUT3:	Mirage_Keypad(3);	break;
			case BUT4:	Mirage_Keypad(4);	break;
			case BUT5:	Mirage_Keypad(5);	break;
			case BUT6:	Mirage_Keypad(6);	break;
			case BUT7:	Mirage_Keypad(7);	break;
			case BUT8:	Mirage_Keypad(8);	break;
			case BUT9:	Mirage_Keypad(9);	break;

			case	ENT_BUT:	Mirage_Keypad(10); break;
			case 	CANCEL_BUT:	Mirage_Keypad(11);	break;

			case 	RECORD_BUT:	Mirage_Keypad(20);	break;
			case	PLAY_BUT:	Mirage_Keypad(21);	break;
			case	LOAD_SEQ_BUT:	Mirage_Keypad(22);	break;
			case	SAVE_SEQ_BUT:	Mirage_Keypad(23);	break;

			case	LOAD_UP_BUT:	Mirage_Keypad(16);	break;
			case	LOAD_LO_BUT:	Mirage_Keypad(17);	break;
			case	LOAD_ALL_BUT:	Mirage_Keypad(99);	break;
			case	SAMP_UP_BUT:	Mirage_Keypad(18);	break;
			case	SAMP_LO_BUT:	Mirage_Keypad(19);	break;

			case	PARM_BUT:	Mirage_Keypad(12);	break;
			case	VALU_BUT:	Mirage_Keypad(13);	break;
			case	CTL_UP_BUT:	Mirage_Keypad(14);	break;
			case	CTL_DN_BUT:	Mirage_Keypad(15);	break;
			
			case	NON_BUT:
				TxMIDIA(0x90);	
				TxMIDIA(48);	
				TxMIDIA(64);	
				break;

			case	NOF_BUT:
				TxMIDIA(0x80);	
				TxMIDIA(48);	
				TxMIDIA(64);	
				break;

		
			default:
			break;
		}/*End switch itemhit*/
		}/*end while hit*/
		DisposDialog(whichDialog);	
		/*clear_screen();*/
}/*END keypad*/

Mirage_Keypad(Key_Num)
int	Key_Num;
{
	TxMIDIA (SYS_EX);
	TxMIDIA (ENSONIQ);
	TxMIDIA (MIRAGE);
	TxMIDIA (COMMAND_CODE);
	if(Key_Num==99){
		TxMIDIA (16);
		TxMIDIA (17);
		}
	else{
		TxMIDIA (Key_Num);
		}
	TxMIDIA (END_COMMAND);/*end of command message*/
}

wave_dump()	
{
	DialogPtr	whichDialog;		/*/ Dialog pointer for "Calculator Dialog"/*/
	unsigned short item_hit;	/*/ Dialog item that was hit/*/
	short	type;
	Rect	box;
	Handle	item;
	
	char	AddressText[255];
	CursHandle	theCursor;
	ControlHandle	radHand1,radHand2,radHand3,radHand4;
	ControlHandle	checkHand1,checkHand2;
	/* external functions */
	/*extern	Str255		*CtoPstr();
	extern	char		*PtoCstr();*/

	int	dump_type;
	char empty[1];			/* PStr */
	*empty = 0;

	whichDialog = GetNewDialog(DUMP_DIA_ID, 0, (WindowPtr)-1); /* Bring in dialog to front/*/
	
	item_hit = 0;

	GetDItem(whichDialog,DUMP_ABS_RAD,&type,&radHand1,&box);
	SetCtlValue(radHand1,1);
	SelIText(whichDialog,START_ED,0,100);
	dump_type=DUMP_ABS;
	/******************Event Loop While in Calculator Dialog Box***********************/
	while((item_hit !=OK_BUTTON)) {
		ModalDialog(0, &item_hit);	/*/ Do the dialog return item # hit/*/
		
		switch(item_hit){/*get handle to ctl that was hit*/
			case DUMP_BY_26_RAD:
			case DUMP_ABS_RAD:
				GetDItem(whichDialog,DUMP_BY_26_RAD,&type,&radHand1,&box);
				GetDItem(whichDialog,DUMP_ABS_RAD,&type,&radHand2,&box);
			break;
			default:
				break;
		}
		switch(item_hit){
			case CANC_BUT:
				return(0);
				break;
			case DUMP_BY_26_RAD:
				switch(dump_type){
					case DUMP_CURRENT:
						break;
					default:
						dump_type=DUMP_CURRENT;
						SetCtlValue(radHand1,1);
						SetCtlValue(radHand2,0);
						break;
					}
			break;
			case DUMP_ABS_RAD:
				switch(dump_type){
					case DUMP_ABS:
						break;
					default:
						dump_type=DUMP_ABS;
						SetCtlValue(radHand1,0);
						SetCtlValue(radHand2,1);
						break;
					}
			break;
			default:
			break;
		}/*End switch itemhit*/
		}/*end while hit*/
		
		switch(dump_type){
			case DUMP_CURRENT:
			break;
			case DUMP_ABS:
				GetDItem(whichDialog,START_ED,&type,&item,&box); 
				GetIText(item,AddressText);
				PtoCstr(AddressText);
				StartAddress=HexStrToNum(AddressText);
		
				GetDItem(whichDialog,END_ED,&type,&item,&box); 
				GetIText(item,AddressText);
				PtoCstr(AddressText);
				EndAddress=HexStrToNum(AddressText);
			break;
			default:
			break;
		}/*end switch*/

		DisposDialog(whichDialog);	
		/*clear_screen();*/
		Sample_Dump(dump_type);
}/*END WAVE_DUMP*/

ClearBuffer()
{
	long 	raw_word;
	int		num_zeros=0;
		/*DBG"In Clear:\n");*/
		/*recieve data until 100 consecutive zeros*/
		while(num_zeros<10){
			if((raw_word=RxMIDIA())==0L)	{
				/*DBG"raw_word=%lx num_zeros=%d\n",raw_word,num_zeros);*/
				++num_zeros;
				}
			else{
				/*DBG"EXTRA DATA\n");*/
				num_zeros=0;
				}
		}
}/*end ClearBuffer*/
