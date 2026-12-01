// free signals: https://194-242-56-10.sslip.io/m/gh
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdlib.h>
#include "engine.c"
static void run(int n){
 float lr[512];
 while(n>0){int m=n>256?256:n;pl_render(lr,m);for(int j=0;j<2*m;j++)assert(isfinite(lr[j])&&fabsf(lr[j])<1);fwrite(lr,8,m,stdout);n-=m;}
}
int main(int argc,char**argv){
 pl_init(44100);int bank_id=atoi(argv[1]),mode=atoi(argv[2]),solo_mask=atoi(argv[3]),bars=atoi(argv[4]);
 if(bank_id>=0)pl_command(PL_NEW,bank_id,0);
 if(argc>5)pl_command(PL_CUT,atoi(argv[5]),0);
 for(int i=6;i+1<argc;i+=2)pl_command(PL_VARIANT,atoi(argv[i]),atoi(argv[i+1]));
 if(solo_mask)pl_command(PL_SOLO,solo_mask,0);
 if(mode<0)pl_command(PL_RUN,1,0);else pl_command(PL_PAD,mode,0);
 fprintf(stderr,"%s bank=%d bpm=%d steps=%d shift=%d seq=%d\n",argv[0],bank,bpm,count(),shift,mode);
 int frames=lround((double)count()*15*44100/bpm*bars);
 run(frames);pl_command(PL_RUN,0,0);run(44100);
 fprintf(stderr,"attacks "); for(int j=0;j<8;j++)fprintf(stderr,"%d ",attacks[j]);fprintf(stderr,"\n");return 0;
}
