#include"SP.h"
extern	FILE			*fp,*fopen();
/*#include<stdio.h>
#define	DBG	fprintf(fp,
#define	CR	fprintf(fp,"\n");*/

/*Allocate memory for recieve and transmit queues*/
long	RxQueueSize;
QueueAlloc()
{
	
}
xFlushMIDI(port)
PORT	port;
{
extern	int	RxQEmptyA;
extern	int	RxByteInA;
extern	int	RxByteOutA;
extern	int	RxQEmptyB;
extern	int	TxQEmptyA;
extern	int	TxByteInA;
extern	int	TxByteOutA;
extern	int	TxQEmptyB;
	DBG"in RxQEmptyA=$%x\n",RxQEmptyA);
	DBG"in RxByteInA=$%x\n",RxByteInA);
	DBG"in RxByteOutA=$%x\n",RxByteOutA);
#ifdef	DONTCOMPILE
	/*Set empty flag*/
	/*(port == MODEM) ? RxQEmptyA=0xFFFF : RxQEmptyB=0xFFFF;*/
	if(port == MODEM){
		RxQEmptyA=0xFFFF;
	}
	else{
		RxQEmptyB=0xFFFF;
	}
	DBG"out RxQEmptyA=0x%x\n",RxQEmptyA);
#endif

asm{
	/*; initialize the flags & pointers*/
	LEA		RxByteInA,A2		/* get the address*/
	CLR		(A2)
	LEA		RxByteOutA,A2		/* get the address*/
	CLR		(A2)
	LEA		RxQEmptyA,A2		/* get the address*/
	MOVE	#0xFFFF,(A2)
	LEA		TxByteInA,A2		/* get the address*/
	CLR		(A2)
	LEA		TxByteOutA,A2		/* get the address*/
	CLR		(A2)
	LEA		TxQEmptyA,A2		/* get the address*/
	MOVE	#0xFFFF,(A2)
	}/*end asm*/
	DBG"out RxQEmptyA=0x%x\n",RxQEmptyA);
}/*end flush*/