// 📡 free trading signals — daily picks: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// Single-loop travelling-wave string for each active guitar voice.
// Every delay line has a validity horizon (voice age), so neither note-on
// nor stealing a voice needs a memset in the audio interrupt.
#define STR_LEN 1024u
#define STR_MASK (STR_LEN-1u)
static float string_delay[VOICES][STR_LEN];
static unsigned pl_serial;
static int wire_open(int i){
 static const unsigned char open[]={38,45,50,55,59,64};
 return open[i];
}
// Check the actual sounding string twice: when choosing the attack sample
// and at delayed contact. A manual voice, changed key or reused slot cannot
// supply a travelling cycle to the arranged melody.
static int urbana_link(const Voice *u,Fingering f,int note,unsigned epoch){
 if(u->ch||u->manual||!u->period||u->epoch!=epoch||u->delay||
    u->gain<.02f||u->damp<.9997f||u->age<(unsigned)(rate/16)||
    u->age>(unsigned)(rate*3/8)||u->age<=u->period+2)return 0;
 int delta=note-u->note;
 return u->finger.string_no==f.string_no&&delta&&delta>=-4&&delta<=4&&
        (!f.fret||!u->finger.fret||(delta>=-3&&delta<=3))&&
        delta==(int)f.fret-u->finger.fret;
}
static void arm_string(Voice *w,int idx,int kind,float tuning){
 w->period=0;w->serial=++pl_serial;w->epoch=neck_epoch;
 if(w->ch>1||kind==2||kind==7)return;
 // Transient pressure: extra attacks run as complete one-shot recordings.
 // Already ringing strings keep their delay lines and phase.
 if(relief>0){
  int slots=urgent_pl>0?4:8;
  for(int i=0;i<VOICES;i++)
   if(v[i].period&&v[i].gain>.0008f&&--slots==0)return;
 }
 float period=(float)rate/(440.f*ratio(w->note-69)*tuning);
 if(period<9.f||period>880.f)return;
 w->wave=string_delay[idx];w->period=period;
 w->tap_index=(unsigned)(period-.14f);
 w->frac_delay=period-.14f-w->tap_index;
 // Weak second polarization. The bridge and nut split the two modes
 // slightly. Fixed throughout the note, with no vibrato LFO.
 float angle=6.283185307f/period;
 w->split=angle*(1.f-angle*angle*(1.f/24.f))*(w->ch?.99825f:1.00175f);
 w->q1=w->q2=0;
 w->link=0;w->bridge=0;w->legato=kind==1||kind==8;
 w->loss=1.f-period*(w->manual?1.19f:w->ch?1.56f:w->legato?2.07f:1.77f)/rate;
 // A nut or capo holds an open string without fingertip damping.
 if(w->finger.string_no&&!w->finger.fret)w->loss=1.f-(1.f-w->loss)*.82f;
 w->excite=period*65.f/rate;if(w->excite>.78f)w->excite=.78f;
 w->ramp=1.65f/w->limit;
}
// Allocate a string at the actual contact time. A hammer can shorten a
// previously ringing string. A pull-off exposes a longer speaking length.
// Capture its last travelling cycle at the new period. Never slew the pitch.
static __attribute__((noinline)) void touch_string(Voice *w){
 int line=0;
 if(w->finger.string_no)line=6-w->finger.string_no;
 else while(line<5&&wire_open(line+1)+(w->ch?0:3)<=w->note)line++;
 Voice *prior=0;
 if(w->legato&&!w->ch){
  for(int i=0;i<VOICES;i++){
   Voice *u=v+i;
   if(w->finger.string_no){
    if(urbana_link(u,w->finger,w->note,w->epoch)&&(!prior||u->age<prior->age))prior=u;
    continue;
   }
   if(u->finger.string_no||u==w||u->ch||u->gain<.02f||!u->period||u->epoch!=w->epoch||u->delay||
      u->age<(unsigned)(rate/16)||u->age>(unsigned)(rate*3/8)||
      u->age<=u->period+2||w->note<wire_open(u->line))continue;
   int jump=w->note-u->note;
   if(jump&&jump>=-6&&jump<=6&&(!prior||u->age<prior->age))prior=u;
  }
 }
 if(prior){
  line=prior->line;w->link=prior;w->origin=prior->serial;
  w->head=(float)prior->age-prior->period-1.f;
  w->advance=prior->period/w->period;
  w->share=.54f*prior->gain/(.10f+w->gain);if(w->share>.63f)w->share=.63f;
  if(w->note<prior->note){w->tone*=.86f;w->attack*=.72f;}
 }
 w->line=line;
 for(int i=0;i<VOICES;i++){
  Voice *u=v+i;
  if(u==w||!u->period||u->epoch!=w->epoch||u->ch!=w->ch||u->manual||
     u->age<=(unsigned)rate/19||u->gain<=.0008f)continue;
  if(u->line==line)fade(u,prior==u?.9963f:.9982f);
  else if(w->finger.fret&&u->finger.fret){
   int reach=(int)w->finger.fret-u->finger.fret;
   if(reach>3||reach< -3)fade(u,.9991f);
  }
 }
}
static inline __attribute__((always_inline)) float string_sample(Voice *w,float source){
 unsigned t=w->age;
 if(!t)touch_string(w);
 // Compensate the two-tap damping filter's low-frequency group delay.
 unsigned n=w->tap_index;float frac=w->frac_delay;
 float split=w->split;
 if(w->bend||w->vib){
  float lag=w->period*(w->goal/w->speed)-.14f;
  split*=w->speed/w->goal;n=(unsigned)lag;frac=lag-n;
 }
 float *y=w->wave;
 float reflected=0;
 if(t>n){
  float x=y[(t-n)&STR_MASK];
  x+=frac*(y[(t-n-1)&STR_MASK]-x);
  reflected=(x+.14f*(w->bridge-x))*w->loss;
  w->bridge=x;
 }else if(w->link&&w->link->serial!=w->origin){
  w->link=0;
 }else if(w->link){
  unsigned k=(unsigned)w->head;
  if(k+1>=w->link->age)k=w->link->age-2;
  const float *z=w->link->wave;
  float a=z[k&STR_MASK];
  reflected=(a+(w->head-(unsigned)w->head)*(z[(k+1)&STR_MASK]-a))*w->share;
  w->head+=w->advance;
 }
 // The pickup drives a lossy string for the first part of the note.
 // The rest runs freely, independent of the length of the recording.
 float phase=w->pos*w->ramp;
 // In free decay, the sample is no longer injected. Preserve both
 // resonances and the complete tail, with the very same recurrence.
 if(phase>=1.f){
  y[t&STR_MASK]=reflected;
  w->q1+=(-.000095f*w->q1)-split*w->q2;
  w->q2+=split*w->q1;
  float ring=reflected+.28f*(w->q1-.38f*reflected);
  return source+(ring-source);
 }
 float out=reflected;
 float weight=(1.f-phase)*w->excite;
 if(t<=n)weight=w->link?.42f:1.f;
 out+=weight*(source-reflected);
 y[t&STR_MASK]=out;
 float wet=phase*2.3f;
 if(w->link)wet+=.50f*(t<90?t*(1.f/90.f):1.f);
 if(wet>1.f)wet=1.f;
 // Damped symplectic resonator. Acoustic input sets the initial phase
 // and strength of this mode. The rest decays on its own.
 float q=(1.f-phase)*.00118f;
 w->q1+=(q*source-(q+.000095f)*w->q1)-split*w->q2;
 w->q2+=split*w->q1;
 out+=.28f*(w->q1-.38f*out);
 return source+(out-source)*wet*(.54f+.46f*phase);
}
