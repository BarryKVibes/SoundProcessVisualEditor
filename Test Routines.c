#include"SDNS.h"
extern	FILE			*fp,*fopen();

char	large[32][1000];
char	another[32][1000];

test()
{
short	refnum;
Point	loc;
SFReply	reply;
SFTypeList	typeList;
char	filename[64];

	typeList[0]='TEXT';
	loc.v=80;
	loc.h=100;
	SFGetFile(&loc,0,0,1,&typeList,0,&reply);
	if(reply.good==0) return;
}

/*test()
{
	int	an_int,i=34;
	float	a_float;
	char	i_num[255],f_num[255];
	
	a_float=19.89;
	sprintf(i_num,"%d",i);
	sprintf(f_num,"%f",a_float);
	DBG"%s\n",i_num);
	DBG"%s\n",f_num);
}
*/