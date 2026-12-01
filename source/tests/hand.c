// 📡 free trading signals — daily picks: https://194-242-56-10.sslip.io/m/gh
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include "../firmware/engine.c"
static float block[512];
static void advance(int blocks){
 while(blocks--){
  pl_render(block,256);for(int i=0;i<512;i++)assert(isfinite(block[i])&&fabsf(block[i])<1.f);
 }
}
static int choose(int n,int k){
 int d=0,r=0;int id=contact(n,0,k,recording_pl(0,n,k,.9f,1),&d,&r);
 assert((k==3&&id>=0&&id<24)||(k==1&&id>=44&&id<66));
 return id;
}
int main(){
 for(int p=0;p<2;p++){
  pl_init(44100);
  for(int n=p?46:24;n<=(p?82:100);n++){
   perform_reset();cursor=0xffffff00;int prev=-1;
   for(int j=0;j<24;j++){
    int id=choose(n,p?1:3);assert(id!=prev);
    cursor+=16200;prev=id;
   }
  }
 }
 puts("24 repeats each at 77 pick and 37 hammer pitches incl. sample clock rollover. No immediate duplicate.");
 for(int j=0;j<2;j++){
  int n=j?62:55;
  pl_init(44100);int mask=0;
  for(int k=0;k<4;k++){
   pl_command(PL_NOTE,n,108);advance(51);mask|=1<<hands[0].take;
   printf("%d %d take %d\n",n,k+1,hands[0].take);
   pl_command(PL_RELEASE,n,0);advance(12);
  }
  int count=0;for(unsigned m=mask;m;m>>=1)count+=m&1;assert(count>=3);
 }
 pl_init(44100);auto_line=1;choose(60,3);cursor+=11025;int up=choose(62,3);auto_line=0;
 assert(hands[0].note==-1);
 perform_reset();auto_line=1;choose(64,3);cursor+=11025;int down=choose(62,3);auto_line=0;
 assert(up!=down);
 printf("Same target 62 after 60 vs 64 uses take %d vs %d. Manual history isolated.\n",up,down);
 pl_init(44100);pl_command(PL_NOTE,55,108);
 advance(55);float g=v[0].gain;
 pl_command(PL_RELEASE,55,0);assert(v[0].gain==g);
 advance(6);assert(v[0].gain>.25f*g&&v[0].gain<.6f*g);
 printf("Release after 1536 frames %.2f dB relative to held amplitude. No gain step on release.\n",20*log10(v[0].gain/g));
}
