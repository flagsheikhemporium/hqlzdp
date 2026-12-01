// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <string.h>
#include "../firmware/engine.c"
static void render16(int n){
 float buf[512];
 while(n){
  int m=n>256?256:n;
  pl_render(buf,m);
  for(int i=0;i<m*2;i++)assert(isfinite(buf[i])&&fabsf(buf[i])<1);
  n-=m;
 }
}
static void down(void){
 int prev=lap;
 for(int i=0;i<900&&prev==lap;i++)render16(256);
 assert(lap!=prev&&!step);
}
int main(void){
 unsigned char tmp[SIZE_PL];int cases=0;
 for(int b=0;b<PL_STYLES;b++)for(int g=0;g<4;g++){
  pl_init(44100);pl_command(PL_NEW,b,0);pl_command(PL_CUT,g,0);
  assert(S[GROUP]==g&&bank==b&&S[1]==PL_METER&&pl_valid(S));
  for(int k=-5;k<=6;k++){
   pl_command(PL_SHIFT,k,0);
   for(bar=0;bar<8;bar++){
    int played=0;
    for(int i=0;i<count();i++){
     Line e=plan(-1,bar*count()+i,phrase_bars(-1));
     if(e.note==-1)continue;
     assert(e.note>=40&&e.note<=87);played++;
     if(b==12){Fingering f=berwyn_fret(e.note);static const int opens[]={0,62,57,55,50};assert(f.string_no>=1&&f.string_no<=4&&f.fret<=9);assert(opens[f.string_no]+f.fret+shift==e.note);}
    }
    assert(played>0);
   }
  }
  bar=0;pl_command(PL_SHIFT,0,0);pl_command(PL_STEP,0,62+96*256);
  pl_command(PL_STEP,16,1);pl_command(PL_RUN,1,0);render16(300);
  assert(last[0]==62&&!attacks[1]);
  memcpy(tmp,S,SIZE_PL);
  pl_command(PL_CUT,1,0);assert(S[GROUP]==g&&next_cut==((g+1)&3));
  down();assert(next_cut==-1&&S[GROUP]==((g+1)&3));
  pl_command(PL_UNDO,-1,0);assert(!memcmp(tmp,S,SIZE_PL));
  pl_command(PL_RUN,0,0);memcpy(import_pl,S,SIZE_PL);
  pl_command(PL_NEW,(b+1)%16,0);pl_command(PL_LOAD,0,0);
  assert(pl_valid(S)&&!memcmp(import_pl,S,SIZE_PL)&&bank==b);
  pl_command(PL_REC,1,0);pl_command(PL_NOTE,64,100);
  pl_command(PL_CUT,1,0);assert(next_cut<0&&S[GROUP]==g);
  pl_command(PL_REC,0,0);assert(S[pos(0,0,0)]>=24);
  pl_command(PL_CLEAR,0,0);pl_command(PL_TEMPO,205,0);
  for(int j=0;j<16;j++){
   pl_command(PL_PAD,16*g+j,0);
   render16(3600);assert(pad==16*g+j);
   for(int t=0;t<4*count();t++){
    Line q=plan(16*g+j,t,phrase_bars(16*g+j));
    assert(q.note==-1||(q.note>=23&&q.note<=109));
   }
   cases++;
  }
  pl_command(PL_BANK,1,1);assert(next_style==(b+1)%16);down();
  assert(bank==(b+1)%16&&!S[GROUP]&&pl_valid(S));
 }
 for(int a=3;a<=6;a++){
  pl_init(44100);memcpy(import_pl,S,SIZE_PL);import_pl[1]=a;import_pl[GROUP]=2;
  pl_command(PL_LOAD,0,0);assert(count()==(a==6?12:16)&&!cut_active());
  assert(S[1]==(a==6?6:5));pl_command(PL_RUN,1,0);render16(45000);
  import_pl[2]=12;assert(!pl_valid(import_pl));
 }
 import_pl[1]=PL_SCORED;import_pl[2]=16;assert(!pl_valid(import_pl));
 import_pl[1]=8;import_pl[2]=0;assert(!pl_valid(import_pl));
 printf("PASS 16 x 4 cuts, 12 shifts, 8 bars, %d pad routes, recording, undo, queue, legacy and new slots, invalid tags\n",cases);
}
