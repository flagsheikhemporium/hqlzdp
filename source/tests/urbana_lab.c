// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "../firmware/engine.c"
static void run(int left){
 float buf[512];
 while(left>0){
  int n=left>256?256:left;pl_render(buf,n);
  for(int i=0;i<2*n;i++)assert(isfinite(buf[i])&&fabsf(buf[i])<1.f);
  left-=n;
 }
}
int main(void){
 pl_init(44100);
 assert(count()==12&&pitch(0)==48&&shift==0&&bpm==70&&pl_valid(S)&&SIZE_PL==2224);
 assert(S[SPAN]&&!S[VAR]&&S[1]==PL_METER&&VOICES==18);
 static const int expected[]={53,64,62,60,-1,55,-1,57,-1,60,-1,-1};
 int events=0,open=0,answers=0;
 for(int k=-5;k<=6;k++){
  pl_command(PL_SHIFT,k,0);
  for(int b=0;b<8;b++){
   bar=b;int row=urbana_shape();assert(row>=0);
   for(int p=-1;p<=0;p++)for(int t=0;t<12;t++){
    Line e=plan(p,t,1);
    if(!b&&p<0)assert(e.note==(expected[t]<0?-1:expected[t]+k));
    if(e.note>=0){
     Fingering f=urbana_fret(e.note);assert(f.fret<=7&&f.string_no>=1&&f.string_no<=4);
     assert(urbana_pitch(0,f)==e.note);events++;open+=!f.fret;
    }
    Fingering g=urbana_answer(row,t,e.note>=0,p);
    if(g.string_no){
     assert(t==0||e.note<0);assert(g.string_no<=6&&g.fret<=2);
     assert(g.fret==urbana_grip[row][6-g.string_no]);answers++;open+=!g.fret;
    }
   }
  }
 }
 printf("12 shifts x 8 bars, PLAY and riff 1: %d lead, %d replies, %d open contacts.\n",events,answers,open);
 pl_init(44100);
 pl_command(PL_STEP,0,64+(96<<8));pl_command(PL_STEP,16,1);pl_command(PL_RUN,1,0);run(400);
 assert(attacks[0]==1&&last[0]==64&&!attacks[1]);pl_command(PL_RUN,0,0);
 pl_init(44100);pl_command(PL_SECTION,1,0);pl_command(PL_REC,1,0);
 for(int i=0;i<48;i++){
  int n=expected[i%12];if(n>0)pl_command(PL_NOTE,n,108);
  run(7000);if(n>0)pl_command(PL_RELEASE,n,0);run(2450);
 }
 pl_command(PL_REC,0,0);assert(active&&!recording);
 for(int i=0;i<48;i++){
  int n=expected[i%12];assert(S[pos(i/12,0,i%12)]==(n<0?1:n));
  run(9450);if(n>0)assert(last[0]==n);
 }
 pl_command(PL_RUN,0,0);memcpy(import_pl,S,SIZE_PL);pl_command(PL_NEW,2,0);pl_command(PL_LOAD,0,0);
 assert(!memcmp(import_pl,S,SIZE_PL)&&count()==12&&pitch(0)==48);
 pl_command(PL_BANK,8,0);assert(count()==16&&S[1]==PL_METER);
 pl_command(PL_UNDO,-1,0);assert(new_urbana()&&!memcmp(import_pl,S,SIZE_PL));
 for(int j=3;j<=5;j++){
  import_pl[1]=j;import_pl[pos(0,0,15)]=64;import_pl[pos(0,0,15)+1]=96;
  assert(pl_valid(import_pl));pl_command(PL_LOAD,0,0);assert(count()==16&&pitch(0)==50);
  assert(S[pos(0,0,15)]==64&&S[1]==5);pl_command(PL_RUN,1,0);run(16*9450);assert(last[0]==64);
 }
 pl_init(44100);pl_command(PL_BANK,1,0);assert(!S[SPAN]&&!S[LEVEL+4]);
 pl_command(PL_BANK,0,0);assert(S[SPAN]&&new_urbana()&&!S[LEVEL+4]);
 pl_command(PL_BANK,1,0);pl_command(PL_STEP,15,67+(96<<8));pl_command(PL_BANK,0,0);
 assert(!new_urbana()&&count()==16&&S[pos(0,0,15)]==67&&pl_valid(S));
 pl_init(44100);pl_command(PL_RUN,1,0);run(9450*11);pl_command(PL_BANK,1,0);run(9450+5);assert(bank==1&&count()==16&&step==0);
 pl_command(PL_BANK,0,0);assert(bpm==113);run((16*15*44100+112)/113+2);assert(new_urbana()&&step==0);
 for(int p=0;p<64;p++){
  pl_command(PL_PAD,p,0);pl_command(PL_TEMPO,p&1?205:55,0);run(22000);assert(pad==p&&pl_valid(S));
 }
 puts("PASS recording, playback, overrides, save/load, legacy 16th step, undo, live preset switches, 64 pads");
}
