// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include "../firmware/engine.c"
static unsigned events[8][8*16];
static void check_phrase(int x,int g,int which,int delta){
 pl_init(44100);pl_command(PL_NEW,x,0);pl_command(PL_CUT,g,0);
 for(int i=4;i<8;i++){pl_command(PL_LEVEL,i,49);pl_command(PL_SET,LEVEL+8+i,49);}
 if(delta)pl_command(PL_VARIANT,which,delta);
 assert(pl_valid(S)&&x==bank&&S[GROUP]==g);
 for(int c=0;c<8;c++)assert(pl_variant(c)==((17+(c==which||which==-1?delta:0))&255));
 pl_command(PL_RUN,1,0);
 memset(events,0,sizeof events);
 for(int j=0;j<count()*8;j++){
  // Advance physical time at original tempo and observe scheduled attacks
  // without rendering any samples or keeping stale synthetic voices.
  memset(v,0,sizeof v);int old[8];memcpy(old,attacks,sizeof old);
  tick();cursor+=rate*15/bpm;
  for(int ch=0;ch<8;ch++)if(attacks[ch]!=old[ch])
    events[ch][j]=(attacks[ch]-old[ch])*256+last[ch];
 }
}
int main(void){
 unsigned char orig[SIZE_PL];int diff[8]={0},diffb[8]={0},collide[8]={0};
 for(int b=0;b<16;b++)for(int g=0;g<4;g++){
  unsigned def[8][128],prev[8][128];
  check_phrase(b,g,-1,0);memcpy(def,events,sizeof def);memcpy(prev,def,sizeof def);
  for(int c=0;c<8;c++){
   check_phrase(b,g,c,1);
   diff[c]+=!!memcmp(def[c],events[c],sizeof def[c]);
   for(int j=0;j<8;j++)if(j!=c)assert(!memcmp(def[j],events[j],sizeof def[j]));
  }
  for(int j=1;j<=16;j++){
   check_phrase(b,g,-1,j);
   for(int c=0;c<8;c++){
    if(j==1)diffb[c]+=!!memcmp(def[c],events[c],sizeof def[c]);
    collide[c]+=!memcmp(prev[c],events[c],sizeof def[c]);
   }
   memcpy(prev,events,sizeof prev);
  }
  pl_command(PL_VARIANT,-1,-16);assert(S[1]==PL_METER&&pl_valid(S));
  for(int k=0;k<16;k++)S[ORIGIN+k]=k&7;
  memcpy(orig,S,SIZE_PL);
  for(int c=0;c<8;c++)pl_command(PL_VARIANT,c,c*39+11);
  assert(pl_valid(S));memcpy(import_pl,S,SIZE_PL);
  pl_command(PL_UNDO,-1,0);assert(pl_variant(7)==17);pl_command(PL_UNDO,1,0);
  assert(!memcmp(import_pl,S,SIZE_PL));
  pl_command(PL_NEW,0,0);pl_command(PL_LOAD,0,0);assert(!memcmp(import_pl,S,SIZE_PL));
  pl_command(PL_COPY,0,4);pl_command(PL_CLEAR,12,0);
  for(int c=0;c<8;c++)assert(pl_variant(c)==((17+c*39+11)&255));
  pl_command(PL_LOAD,0,0);pl_command(PL_SET,SEED,17);
  assert(!memcmp(orig,S,SIZE_PL));
 }
 for(int c=0;c<8;c++){
  printf("ch %d first local %d/64 band %d/64, identical adjacent %d/1024\n",c+1,diff[c],diffb[c],collide[c]);
  assert(diff[c]==64);
 }
 pl_init(44100);pl_command(PL_CUT,1,0);assert(lev[4]==45);
 pl_command(PL_LEVEL,4,35);pl_command(PL_CUT,1,0);assert(lev[4]==35&&S[LEVEL+12]==0);
 pl_command(PL_NEW,3,0);pl_command(PL_CUT,3,0);assert(lev[4]==48);
 pl_command(PL_BANK,12,0);assert(!lev[4]);
 for(int b=0;b<16;b++){
  pl_command(PL_NEW,b,0);pl_command(PL_VARIANT,-1,1);pl_command(PL_VARIANT,4,-2);
  for(int c=4;c<8;c++)pl_command(PL_LEVEL,c,65);
  pl_command(PL_RUN,1,0);
  for(int i=0;i<500;i++){
   if(!(i%83))pl_command(PL_VARIANT,(i/83)%8,11+i);
   float out[512];pl_render(out,256);
   for(int j=0;j<512;j++)assert(isfinite(out[j])&&fabsf(out[j])<1);
  }
  pl_command(PL_RUN,0,0);
 }
 puts("PASS per-track patterns, 8 bars x 64 cues, undo/redo, v9 roundtrip, level changes and finite output");
}
