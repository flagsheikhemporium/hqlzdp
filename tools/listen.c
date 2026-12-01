// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// Minimal offline browser renderer. No external imports, storage or microphone.
#include "engine.c"
void *memcpy(void *dst,const void *src,unsigned long n){
 unsigned char *p=dst;const unsigned char *q=src;for(unsigned long i=0;i<n;i++)p[i]=q[i];return dst;
}
void *memset(void *dst,int value,unsigned long n){
 unsigned char *p=dst;for(unsigned long i=0;i<n;i++)p[i]=value;return dst;
}
static short audio_pcm[2*1700000];
int audio_address(void){return (int)audio_pcm;}
int audition(int city,int cue,int lane,int variant,int bars,int riff){
 if(riff<0||riff>16||city<0||city>15||cue<0||cue>3||lane< -1||lane>7||variant<1||variant>256||bars<1||bars>8)return 0;
 pl_init(44100);pl_command(PL_NEW,city,0);pl_command(PL_CUT,cue,0);
 if(variant!=1)pl_command(PL_VARIANT,lane,variant-1);
 if(riff)pl_command(PL_PAD,cue*16+riff-1,0);else pl_command(PL_RUN,1,0);
 int n=(count()*15*44100*bars+bpm/2)/bpm;
 if(n+44100>1700000)return 0;
 float tmp[512];int k=0;
 for(int part=0;part<2;part++){
  if(part)pl_command(PL_RUN,0,0);
  for(int left=part?44100:n;left;){
   int m=left>256?256:left;pl_render(tmp,m);
   for(int j=0;j<2*m;j++)audio_pcm[k++]=(short)(tmp[j]*26028.f);
   left-=m;
  }
 }
 return k>>1;
}
