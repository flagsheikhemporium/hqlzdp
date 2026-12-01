// SPDX-License-Identifier: MIT
// Host instrumentation of the firmware source. No simulation of the speaker.
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../firmware/engine.c"

static float scratch[88200],first[88200];
static void render(int frames){
 assert(frames>0 && frames<=44100);
 pl_render(scratch,frames);
 for(int i=0;i<2*frames;i++)assert(isfinite(scratch[i])&&fabsf(scratch[i])<1);
}
static double tail(int channel,int note,int kind,int palm,int mute){
 pl_init(44100);
 S[PALM]=palm;S[DAMP_PL+channel]=mute;
 emit(channel,note,.78f,0,kind);
 Voice *w=v;
 assert(w->period);
 double late=0;
 for(int i=0;i<44100;i++){
  float s=channel_sample(w);assert(isfinite(s));
  if(i>=30870)late+=s*s;
 }
 if(!palm&&!mute){
  assert(w->pos>w->limit&&w->decoded<w->limit&&w->decoded>0);
  assert(late>.00001);
  printf("GTR%d note %d kind %d / RMS at 700..1000 ms %.6f, ADPCM frames %u of %u\n",
    channel+1,note,kind,sqrt(late/13230.),w->decoded,w->limit);
 }
 for(int i=0;i<3*44100;i++)assert(isfinite(channel_sample(w)));
 assert(!w->gain);
 return late;
}
static void pair(int a,int b,int reset,int linked){
 pl_init(44100);emit(0,a,.82f,0,1);render(5500);
 if(reset)perform_reset();
 emit(0,b,.71f,0,8);render(380);
 assert(v[1].age);
 if(linked){
  assert(v[1].link==v&&v[1].line==v[0].line);
  assert(v[1].origin==v[0].serial&&v[1].share>0);
  assert(v[1].speed==v[1].goal&&!v[1].bend&&!v[1].vib);
 }else assert(!v[1].link);
}
int main(void){
 double ref=tail(0,55,3,0,0);
 assert(tail(0,55,3,90,0)<ref*.02);
 assert(tail(0,55,3,0,50)<ref*.01);
 tail(0,66,1,0,0);tail(1,62,0,0,0);
 pair(66,61,0,1);pair(61,66,0,1);pair(55,66,0,0);pair(66,61,1,0);
 puts("Ringing after sample end, palm, damping, linked fret changes, independent leaps, phrase reset OK");
 pl_init(44100);pl_command(PL_PAD,0,0);render(44100);memcpy(first,scratch,sizeof first);
 for(int i=0;i<VOICES;i++)for(int j=0;j<STR_LEN;j++)string_delay[i][j]=NAN;
 pl_init(44100);pl_command(PL_PAD,0,0);render(44100);assert(!memcmp(first,scratch,sizeof first));
 puts("Fresh start with poisoned delay lines is bit identical OK");
 pl_init(44100);emit(0,66,.8f,0,1);render(5500);
 emit(0,61,.72f,0,8);
 v[1].delay=0;render(1);assert(v[1].link==v);
 v[0].gain=0;emit(2,47,.8f,0,0);render(1);assert(!v[1].link);
 puts("No cycle read from a reused parent slot OK");
 for(int i=0;i<70;i++){
  for(int j=0;j<12;j++)emit((i+j)%2,38+(j*3+i)%41,.9f,0,i%9);
  render(349);
 }
 for(int i=0;i<5;i++)render(44100);
 for(int j=0;j<VOICES;j++)assert(v[j].gain<=.0008f);
 puts("Voice stealing, effects, silence after release OK");
 // Simulated protection triggered by CPU meter or high-priority callback.
 pl_init(44100);pl_relief(0);
 for(int i=0;i<10;i++)emit(0,50+i,.7f,0,3);
 for(int i=0;i<10;i++)assert((v[i].period!=0)==(i<8));
 render(6100);pl_relief(1);int shed=0;
 for(int i=0;i<10;i++)if(v[i].damp<.99f)shed++;
 assert(shed==1);
 emit(0,65,.7f,0,3);assert(v[10].gain>0&&!v[10].period);
 render(650);render(22500);
 assert(relief<=0&&urgent_pl<=0);
 emit(0,72,.7f,0,3);
 int found=0;
 for(int i=0;i<VOICES;i++)if(v[i].gain>.01f&&v[i].note==72&&v[i].period>0)found++;
 assert(found==1);
 puts("Model limit at 70%, emergency damping of one old voice, recorded fallback and automatic recovery OK");
}
