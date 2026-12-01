// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "../firmware/engine.c"
static const int expected[]={70,113,107,108,113,78,76,101,113,92,85,93,88,110,101,94};
static const int old[]={70,168,142,181,113,78,154,101,129,148,126,161,88,124,132,156};
static const int steps[]={12,16,14,16,16,12,16,16,16,16,14,16,12,16,14,16};
static float a[2*513];
static double earliest,latest;
static int measured=0,barlines=0;
static void measure(int city,int cut_id,int tempo,int swing,int measures){
 pl_init(44100);pl_command(PL_NEW,city,0);pl_command(PL_CUT,cut_id,0);
 assert(S[1]==PL_METER&&bpm==expected[city]&&count()==steps[city]);
 if(tempo)pl_command(PL_TEMPO,tempo,0);else tempo=expected[city];
 assert(bpm==tempo);
 if(swing)pl_command(PL_SET,SWING,swing);
 pl_command(PL_RUN,1,0);
 const int n=steps[city];
 const int block[]={64,127,513,93,256,31,128};
 int total=0,reps=0;
 double unit=44100.*15/tempo,energy=0;
 for(int i=0;i<=n*measures;i++){
  if(i){
   assert(clock_s>0);
   while(clock_s>0){
    int m=block[reps++%7],end=ceilf(clock_s);
    if(m>end)m=end;
    pl_render(a,m);assert(step==(i-1)%n);
    for(int j=0;j<2*m;j++){
     double x=fabs(a[j]);assert(isfinite(x)&&x<1);
     energy+=x*x;
    }
    total+=m;
   }
  }
  double want=unit*(i+(i%2?.003*swing:0));
  double error=total-want;
  if(error>latest)latest=error;
  if(error<earliest)earliest=error;
  assert(fabs(error)<1.20);
  if(i){measured++;if(!(i%n))barlines++;}
  pl_render(a,1);
  total++;
  assert(step==i%n&&bar==(i/n)%8&&lap==i/n);
 }
 assert(energy>0);
}
static void dial(int b,int g){
 pl_init(44100);pl_command(PL_NEW,b,0);pl_command(PL_CUT,g,0);
 pl_command(PL_RUN,1,0); // Keep the current bar when the dial changes.
 for(int p=-1;p<16;p++){
  int id=p<0?-1:16*g+p;
  pl_command(PL_TEMPO,125,0);
  int span=phrase_bars(id);assert(span==(old[b]>=126?2:1)*(p==11||p==15?2:1));
  for(int i=0;i<span*count();i++){
   bar=i/count();
   Line slow=plan(id,i,span);
   pl_command(PL_TEMPO,126,0);assert(phrase_bars(id)==span);
   Line fast=plan(id,i,span);assert(slow.note==fast.note);
   pl_command(PL_TEMPO,125,0);
  }
 }
 pl_command(PL_RUN,0,0);pl_command(PL_TEMPO,136,0);
 pl_command(PL_VARIANT,3,8);assert(pl_valid(S)&&S[1]==9);
 memcpy(import_pl,S,SIZE_PL);
 pl_command(PL_NEW,0,0);pl_command(PL_LOAD,0,0);assert(!memcmp(S,import_pl,SIZE_PL));
 assert(bpm==136&&pl_variant(3)==25);
 import_pl[1]=10;assert(!pl_valid(import_pl));
 import_pl[1]=8;import_pl[3]=old[b];assert(pl_valid(import_pl));
 pl_command(PL_LOAD,0,0);assert(S[1]==8&&pl_variant(3)==25&&bpm==old[b]);
 pl_command(PL_VARIANT,3,-8);assert(S[1]==7&&pl_valid(S)&&bpm==old[b]);
 assert(phrase_bars(-1)==(old[b]>=126?2:1));
}
int main(void){
 for(int b=0;b<16;b++)for(int g=0;g<4;g++){
  dial(b,g);measure(b,g,0,0,8);
 }
 for(int b=0;b<3;b++){
  int tempos[]={55,125,126,205};
  for(int i=0;i<4;i++)measure(b,(i+1)&3,tempos[i],i==3?100:37,8);
 }
 printf("PASS 64 cues x 8 bars + 12 swung runs, %d steps, %d bars, 44100 Hz, error %.6f .. %.6f frames. 1024 pads + 64 PLAY grids invariant at 125/126. v7/v8/v9 and dial recall OK.\n",measured,barlines,earliest,latest);
}
