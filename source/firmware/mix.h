// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
static __attribute__((noinline)) float channel_sample(Voice *w){
 if(w->gain<.0008f){w->gain=0;return 0;}
 if(w->delay>0){w->delay--;return 0;}
 unsigned int n=(unsigned int)w->pos;
 float s=0;
 if(n+1>=w->limit||(w->period&&w->pos*w->ramp>=1.f)){
  if(!w->period){w->gain=0;return 0;}
 }else{
 // Closed-loop predictions exactly match the encoder. Advance only when
 // the playback cursor crosses another source sample. In a 32-frame block
 // the predictor/scale byte is followed by 16 low-nibble-first data bytes.
 if(w->decoded<n+2)do{
  unsigned i=w->decoded++;
  if(!(i&31))w->forecast=&table_pl[*w->stream++];
  int code=(*w->stream>>((i&1)*4)&15)-8;
  w->stream+=i&1;
  const Forecast *f=w->forecast;
  int next=((w->b*f->p+w->a*f->q+32)>>6)+f->step*code;
  w->a=w->b;w->b=next;
 }while(w->decoded<n+2);
 int a=w->a,b=w->b;
 s=(a+(b-a)*(w->pos-n))*(1.f/32768);
 }
 if(w->bend||w->vib){
 if(w->bend&&(!w->vib||w->age<(unsigned)rate/8))w->speed+=w->bend*(w->goal-w->speed);

 if(w->vib&&w->age>(unsigned)rate/8){
  w->speed+=w->goal*w->vib*.00046f;
  if(w->speed>w->goal*1.004f||w->speed<w->goal*.996f)w->vib=-w->vib;
 }
 }
 w->lp+=(s-w->lp)*w->tone;
 w->env+=w->attack*(1.f-w->env);
 float wave=w->lp*w->env;
 if(w->period){
  wave=string_sample(w,wave);
  if(w->age>(unsigned)rate*(w->manual?3u:2u))fade(w,.99945f);
 }
 w->age++;w->pos+=w->speed;
 float value=w->gain*wave;
 w->gain*=w->damp;
 w->recent_out=value;
 return value;
}
// Two preamps with different input filters, gain, and cabinet roll-off.
static float guitar(int i,float x,float drive,float tone){
 ampHigh[i]+=(i?.014f:.011f)*(x-ampHigh[i]);
 x-=ampHigh[i]*.92f;
 // Two-stage cabinet. Drive primarily on the rhythm side: the lead
 // can articulate hammer-ons over a crunch chord without clipping with it.
 float dirt=styles[bank].power?drive*(i?.148f:.033f):drive*.034f;
 if(dirt>1)dirt=1;
 x*=1.f+.23f*drive;
 float y=x/(1.f+drive*absf1(x)*.70f);
 if(dirt>0){
  float h=x*6.9f;
  float fuzz=.376f*h/(1.f+absf1(h));
  y+=dirt*(fuzz-y);
 }
 // The rhythm cabinet is darker. Reduce the lower-mid buildup from
 // stacked strings. A broad presence peak keeps the pick above it.
 ampLow[i]+=(i?.39f:.46f)*(tone*y-ampLow[i]);
 body[i]+=.133f*(ampLow[i]-body[i]);
 lowmid[i]+=.040f*(body[i]-lowmid[i]);
 float x0=ampLow[i]+(ampLow[i]-body[i])*(tone-.25f+.41f*dirt)-.28f*(body[i]-lowmid[i]);
 float band=.80f*cab1[i]+(i?.293f:.368f)*(x0-cab2[i]);
 cab1[i]=band;
 cab2[i]+=(i?.293f:.368f)*band;
 return x0+(i?.17f:.33f)*band;
}
// Three decorrelated allpass stages spread the tail over many quiet
// reflections. No vibrato on the dry path, and no pitch LFO on the room.
static inline __attribute__((always_inline)) float diffuse(int c,float in){
 static const unsigned short delay[2][3]={{127,233,401},{151,211,463}};
 #pragma clang loop unroll(full)
 for(int j=0;j<3;j++){
  float *d=allpass[c][j];
  float delayed=d[(cursor-delay[c][j])&511];
  float t=delayed-.62f*in;
  d[cursor&511]=in+.62f*t;
  in=t;
 }
 late_lp[c]+=.41f*(in-late_lp[c]);
 return late_lp[c];
}
static void faders(float *target){
 for(int c=0;c<8;c++){
  int bit=1<<c;
  target[c]=((muted&bit)||(solo&&!(solo&bit)))?0:lev[c]*.01f;
 }
}
static __attribute__((noinline)) float part_fx(int j,float sample){
 // The muted effect path is bit-transparent. It costs no division per
 // sample on the compact engine and cannot accumulate subnormal filter tails.
 if(!S[DEPTH_PL+j]&&!S[DIRT_PL+j]&&!S[DARK_PL+j]&&
    lfo_depth[j]+colour[j]+crunch[j]<.00001f){
  lfo_depth[j]=colour[j]=crunch[j]=0;fx_lp[j]=sample;
  return sample;
 }
 // Smooth knob changes. The amplitude LFO never modulates pitch.
 float phase=phase_pl[j]+(.2f+.08f*S[RATE_PL+j])/rate;
 phase_pl[j]=phase>=1.f?phase-1.f:phase;
 lfo_depth[j]+=.002f*(.01f*S[DEPTH_PL+j]-lfo_depth[j]);
 crunch[j]+=.002f*(.01f*S[DIRT_PL+j]-crunch[j]);
 colour[j]+=.002f*(.01f*S[DARK_PL+j]-colour[j]);
 float gr=crunch[j],tone=1.f-.85f*colour[j];
 if(gr>.00001f)sample+=gr*(.70f*sat(sample*6.f)-sample);
 fx_lp[j]+=tone*tone*(sample-fx_lp[j]);
 if(colour[j]>.00001f)sample=fx_lp[j];
 return sample*(1.f-lfo_depth[j]*(1.f-absf1(phase_pl[j]*2.f-1.f)));
}
void pl_render(float *lr,int frames){
 float target[8];faders(target);
 // Hold control-rate quantities for one uninterrupted run. Refresh on
 // every event boundary, including a bank/section change inside a block.
 Voice *playing[VOICES]; int nplay=0,fxmask=0,bleed=0;
 float drive=0,tone=0,wet=0,swell=0,pan[8],drum_gain=0,bright=0;
 int power=0;
 time_s=(time_s+frames)&0x3fffffff;
 for(int i=0;i<frames;i++){
  if(!i||(active&&clock_s<=0)){
   if(active&&clock_s<=0){tick();clock_s+=duration(step);faders(target);}
   nplay=fxmask=bleed=0;
   for(int j=0;j<VOICES;j++)if(v[j].gain>.00079f)playing[nplay++]=v+j;
   int base=PAN+section();
   for(int j=0;j<8;j++){
    pan[j]=S[base+j]-50;
    if(residue[j])bleed=1;
    if(S[DEPTH_PL+j]||S[DIRT_PL+j]||S[DARK_PL+j]||
       lfo_depth[j]+colour[j]+crunch[j]>=.00001f)fxmask|=1<<j;
    else lfo_depth[j]=colour[j]=crunch[j]=0;
   }
   drum_gain=bpm>140?1.065f:1.08f;power=styles[bank].power;bright=.45f+S[TONE]*.004f;
  static const float trims[]={1.047f,.768f,.88f,.692f,.799f,1.165f,.81f,.799f,.9f,.88f,.871f,.776f,1.25f,.965f,.99f,.797f};
  int movement=lap%32;
  swell=trims[bank]*(bank==5?.81f+.008f*(movement<28?movement:7*(32-movement))+.025f*(bar%4):1.f);
  drive=.11f+S[DRIVE]*.040f+(bank==5?(movement<28?movement:7*(32-movement))*.058f:bank==4&&bar>=4?2.f:0);
  tone=.86f+.0024f*S[TONE],wet=.0082f*S[SPACE];
  }
  if(active)clock_s-=1;
  float x[8]={0};
  if(bleed)for(int j=0;j<8;j++){
   x[j]=residue[j];
   residue[j]=absf1(x[j])>.000001f?x[j]*.977f:0;
  }
  for(int j=0;j<nplay;j++){Voice *w=playing[j];x[w->ch]+=channel_sample(w);}
  #pragma clang loop unroll(full)
  for(int j=0;j<8;j++){
   mix[j]+=.003f*(target[j]-mix[j]);
   if(fxmask&(1<<j))x[j]=part_fx(j,x[j]);
   else fx_lp[j]=x[j];
   x[j]*=mix[j];x[j]*=swell;
  }
  float l=guitar(0,x[0],drive*.69f,tone),r=guitar(1,x[1],drive*1.18f,tone);
  lowbass+=.055f*(x[2]-lowbass);
  // Keep bass transients, but leave the upper midrange to the fretted notes.
  float mid=1.22f*sat(.52f*x[2]+.63f*lowbass);
  float drum=x[3]*drum_gain,brush=x[5]*.81f;
  if(power){l*=1.14f;r*=.85f;}
  float g0=l*.80f+r*.625f+.72f*x[4]+.68f*x[6]+.67f*x[7];
  float side=.012f*(l*pan[0]+r*pan[1]+x[4]*pan[4]+x[6]*pan[6]+x[7]*pan[7]);
  float spread=.02f*(mid*pan[2]+drum*pan[3]+brush*pan[5]);
  float pair[2];
  #pragma clang loop unroll(full)
  for(int c=0;c<2;c++){
   float center=mid+drum+brush+(c?spread:-spread);
   float g=g0+(c?side:-side);
   cur[c]+=(g-cur[c])*bright;
   float first=early[c][(cursor-(c?989:671))&4095];
   float reflection=early[1-c][(cursor-(c?1789:2297))&4095];
   float tail=ring[c][(cursor-(c?3671:4903))&16383];
   float air=ring[1-c][(cursor-(c?6317:7481))&16383];
   early[c][cursor&4095]=cur[c]+.59f*drum+.19f*first-.14f*reflection;
   float room=diffuse(c,.68f*first+.38f*reflection+.47f*air+(c?.37f:-.37f)*tail);
   ring[c][cursor&16383]=room;
   float out=cur[c]+center+wet*(.39f*first+.32f*reflection+.94f*room+.32f*air);
   hip[c]+=.0021f*(out-hip[c]);out-=hip[c];
   bus[c]+=(out-bus[c])*.89f;
   pair[c]=bus[c];
  }
  // Linked envelope and a continuous soft knee. Leave space for transients.
  float peak=absf1(pair[0]);if(absf1(pair[1])>peak)peak=absf1(pair[1]);
  detector+=(peak-detector)*(peak>detector?.0052f:.00019f);
  float gain=1.18f/(1.f+1.28f*(detector>.215f?detector-.215f:0));
  #pragma clang loop unroll(full)
  for(int c=0;c<2;c++){
   float a=pair[c]*gain,ex=absf1(a)-.66f;
   if(ex>0)a=(a>0?1:-1)*(.66f+ex/(1.f+ex*3.4f));
   lr[2*i+c]=a;
  }
  cursor++;
 }
 if(relief>0)relief-=frames;
 if(urgent_pl>0)urgent_pl-=frames;
}
