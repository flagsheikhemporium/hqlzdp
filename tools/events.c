// free signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "engine.c"
int main(void){
 puts("preset,bank,mode,bpm,steps,seconds,gtr1_strokes,gtr2_strokes,bass,kit_steps,gtr1_notes,gtr2_notes,kick,snare,hat,short_g1,short_g2,short_bass,same_gtr,bass_and_gtr2,verse_snare,chorus_snare");
 for(int b=0;b<16;b++)for(int g=0;g<4;g++)for(int m=-1;m<16;m++){
  pl_init(44100);pl_command(PL_NEW,b,0);pl_command(PL_CUT,g,0);
  if(m<0)pl_command(PL_RUN,1,0);else pl_command(PL_PAD,g*16+m,0);
  int total[4]={0},prev[4]={0},tiny[4]={0},both=0,low=0,mid=0,hammer=0;
  double when=0;
  for(int j=0;j<count()*8;j++){
   memset(v,0,sizeof v);int lastcounts[8],on[4];memcpy(lastcounts,attacks,sizeof lastcounts);
   tick();
   for(int i=0;i<4;i++){
    on[i]=attacks[i]!=lastcounts[i];
    if(on[i]){
     if(total[i]&&(j-prev[i])*15./bpm<.14)tiny[i]++;
     prev[i]=j;total[i]++;
    }
   }
   if(j==4*count()-1)mid=cycles[1]+cycles[6]+cycles[11];
   both+=on[0]&&on[1];low+=on[1]&&on[2];
   when+=duration(step);cursor=(unsigned)(when+.99999);
  }
  printf("%d,%c,%d,%d,%d,%.5f",b+1,'A'+g,m+1,bpm,count(),count()*120./bpm);
  for(int i=0;i<4;i++)printf(",%d",total[i]);
  int sn=cycles[1]+cycles[6]+cycles[11];
  printf(",%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",attacks[0],attacks[1],cycles[0],sn,cycles[2]+cycles[3]+cycles[4],tiny[0],tiny[1],tiny[2],both,low,mid,sn-mid);
 }
}
