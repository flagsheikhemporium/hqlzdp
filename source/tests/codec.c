// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
// Host-only checks. The firmware is built with a separate compiler.
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "../firmware/engine.c"
#define N(a) (sizeof(a)/sizeof((a)[0]))
static unsigned char reached[N(clips)];
int main(void){
 pl_init(44100);
 unsigned at=0,total=0;
 for(unsigned id=0;id<N(clips);id++){
  const Clip *c=clips+id;
  assert(c->start==at&&c->frames%32==0&&c->frames>32);
  at+=c->frames/32*17;total+=c->frames;
  assert(at<=sizeof(data_pl));
  Voice w={.id=id,.stream=data_pl+c->start,.limit=c->frames,.speed=1,.gain=1,.tone=1,.attack=1,.damp=1};
  for(int k=0;k<c->frames-1;k++){
   float y=channel_sample(&w);
   assert(isfinite(y)&&fabsf(y)<=1.f&&w.b>=-32768&&w.b<=32767);
   assert(w.decoded==(unsigned)k+2);
  }
  assert(w.stream==data_pl+at);assert(channel_sample(&w)==0&&w.gain==0);
 }
 assert(at==sizeof(data_pl));
 printf("%zu clips, %u frames, %u compressed bytes, sample ranges and boundaries OK\n",N(clips),total,at);
 for(int ch=0;ch<8;ch++)for(int note=0;note<=122;note++)for(int kind=0;kind<=8;kind++)
 for(int seq=0;seq<6;seq++){
  int id=recording_pl(ch,note,kind,seq*.2f,seq);
  assert(id>=0&&(size_t)id<N(clips));reached[id]=1;
 }
 for(unsigned id=0;id<N(clips);id++)assert(reached[id]);
 printf("Selectors in bounds. All clips addressable.\n");
 float audio[512],max=0;
 for(int i=0;i<12;i++){
  pl_init(44100);pl_command(PL_NEW,i,0);pl_command(PL_PAD,i,0);
  for(int j=0;j<850;j++){
   if(j%97==0)pl_command(PL_TEMPO,j%2?205:96,0);
   if(j%113==0)pl_command(PL_BANK,1,1);
   if(j%53==0)pl_command(PL_SET,ART,(j/53)%6);
   if(j%31==0)pl_command(PL_NOTE,j%3==0?100:j%3==1?24:64,127|(((j/31)%8)<<8));
   if(j%13==0)pl_command(PL_SET,SPACE,j%101);
   if(j%29==0)pl_command(PL_LEVEL,j%8,100);
   if(j%71==0)pl_command(PL_COMBO,(j/71)%11,0);
   pl_render(audio,256);
   for(int k=0;k<512;k++){
    assert(isfinite(audio[k])&&fabsf(audio[k])<1);
    if(fabsf(audio[k])>max)max=fabsf(audio[k]);
   }
  }
  assert(pl_valid(song_pl));
 }
 printf("12 mixed-voice runs, automation, manual pitch limits, finite stereo output peak %.5f.\n",max);
}
