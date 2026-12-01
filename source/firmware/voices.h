// One stream per voice, including delayed strokes and notes still ringing.
// Clips are ordered by scripts/compact.py, see reports/bank.log.
static void fade(Voice *w,float d){if(w->damp>d)w->damp=d;}
#include "strings.h"
static int recording_pl(int ch,int note,int kind,float level,int seq){
 if(ch<2){
  if(kind==7)return PL_CLIP_REL;
  if(kind==2)return PL_CLIP_MUTE+lim((note-38)/5,0,7);
  if(!ch&&(kind==1||kind==8)&&note>=46&&note<=82){
   int i=lim((note-46)/3,0,11);
   if(i==6)i=note<=65?5:7;
   return PL_CLIP_HAMMER+2*(i-(i>6))+(takes_pl[i]++&1);
  }
  int i=lim((note-38)/4,0,ch?9:11);
  int alt=pluck_pl[ch][i]++&1;
  return (ch?PL_CLIP_RHYTHM:PL_CLIP_PICK)+2*i+alt;
 }
 if(ch==2){
  int i=PL_CLIP_BASS;
  while(i+1<PL_CLIP_KICK&&note*2>clips[i].root+clips[i+1].root)i++;
  return i;
 }
 if(ch==3){
  static const unsigned char ids[]={PL_CLIP_KICK,PL_CLIP_SNARE,PL_CLIP_HAT,PL_CLIP_OPEN,
    PL_CLIP_RIDE,PL_CLIP_CRASH,PL_CLIP_STICK,PL_CLIP_TOM_H,PL_CLIP_TOM_L,
    PL_CLIP_PEDAL,PL_CLIP_HALF,PL_CLIP_RIM};
  int m=lim(note,0,11),id=ids[m];
  if(!m||m==6)return id+(seq&1);
  if(m==1)return id+(level<.47f?0:level>.94f?3:1+(seq&1));
  if(m==2)return id+(level>.37f?2:(seq+(seq>>1))&1);
  return id;
 }
 return PL_CLIP_AUX+(ch==4?(note>=64):ch-3);
}
// The accompaniment can switch between picking and chords mid-bar.
// Decide once per stroke, never split a chord or affect manual events.
static int stroke(int note,int wait){
 if(auto_strum==1){
  unsigned now=cursor+(unsigned)wait*rate/1000u;
  auto_strum=2;brush_lag=0;
  if(brush_count){
   unsigned gap=now-brush_time[0];
   if((brush_count==2&&now-brush_time[1]<255u*rate/1000u)||
      (note==brush_note&&gap<175u*rate/1000u)){
    auto_strum=-1;return -1;
   }
   if(gap<95u*rate/1000u){
    brush_lag=96-(int)(gap*1000u/rate);
    if(brush_lag>35){auto_strum=-1;return -1;}
    now+=brush_lag*rate/1000u;
   }
  }
  brush_time[1]=brush_time[0];brush_time[0]=now;
  brush_note=note;if(brush_count<2)brush_count++;
 }
 return auto_strum<0?-1:wait+brush_lag;
}
// Use only attacks that exist in the bank. No additional random draws,
// onset changes, detuning or crossfades to an unrelated phrase.
static int contact(int note,int wait,int kind,int id,int *motion,int *repeat){
 Hand *h=&hands[auto_line!=0];
 unsigned now=cursor+(unsigned)wait*rate/1000u,gap=now-h->when;
 int connected=h->note>=0&&gap>(unsigned)rate/20&&gap<(unsigned)(rate*53/100);
 int delta=connected?note-h->note:0;
 int dir=delta>0?1:delta<0?-1:0;
 int run=connected&&!dir?(h->run+1)&7:0;
 int pick=id<PL_CLIP_RHYTHM;
 if(connected&&!dir){
  // Re-articulate the same fret. For strokes 2/3 use the other close
  // recording if its root is at most three semitones away.
  if(pick&&((run&3)==1||(run&3)==2)){
   int alt=id+(clips[id].root>note?-2:2);
   if(alt>=0&&alt<PL_CLIP_RHYTHM){
    int off=note-clips[alt].root;if(off<0)off=-off;
    if(off<=2||(off==3&&(run&3)==1))id=alt^1;
   }
  }
  if(h->take==id)id^=1;
  *repeat=1+(run&3);
 }else if(dir&&delta>=-6&&delta<=6){
  // A return across a string differs from continuing along the neck.
  int side=(dir<0)^(h->dir==dir);
  if(!pick)side^=1;
  if((id&~1)==(h->take&~1))side=1-(h->take&1);
  id=(id&~1)|side;
  *motion=dir;
 }
 h->dir=dir;h->take=id;h->note=note;h->run=run;h->when=now;
 return id;
}
static void emit_finger(int ch,int note,float amp,int wait,int kind,Fingering finger){
 if(ch==1&&auto_strum&&kind!=7){
  wait=stroke(note,wait);if(wait<0)return;
 }
 if((muted&(1<<ch))||!lev[ch]||amp<=0)return;
 int idx=0;float lowest=999;
 int seq=ch==3?cycles[lim(note,0,11)]++:attacks[ch];
 attacks[ch]++;
 int id=recording_pl(ch,note,kind,amp,seq);
 int motion=0,repeat_fret=0;
 if(ch==0&&(kind==0||kind==3||kind==1||kind==8))
  id=contact(note,wait,kind,id,&motion,&repeat_fret);
 const Clip *clip=clips+id;
 int tap=id>=PL_CLIP_HAMMER&&id<PL_CLIP_MUTE;
 float velo=(ch==3?1.f:ch==5?note*.01f:ratio(note-clip->root))*(clip->hz/(float)rate);
 if(ch<3||ch==4)velo*=1.f-.0005776f*clip->cents;
 float tuning=1.f;
 if(ch==3){
  static const float drum_gain[]={1.08f,1.09f,.64f,.49f,.46f,.41f,.59f,.82f,.84f,.43f,.43f,.78f};
  amp*=drum_gain[lim(note,0,11)];velo*=.997f+.006f*feel(ch);
 }else if(ch<2){
  tuning=(ch?.9992f:1.0004f)+.0014f*(feel(ch)-.5f);velo*=tuning;
  if(kind==1||kind==8)amp*=tap?(kind==8?.91f:.99f):.86f;
  if(ch&&id<PL_CLIP_HAMMER&&((id-PL_CLIP_RHYTHM)&1))amp*=id==PL_CLIP_RHYTHM+13?1.77f:note>=58?1.26f:.97f;
  if(kind==7)amp*=.47f;
  if(kind==2)amp*=note>=50?1.32f:1.10f;
  if(note>72)amp*=.91f;
 }else if(ch==2)amp*=1.12f;
 else amp*=ch==7?.87f:ch==6?.79f:ch==4?.74f:1.02f;
 for(int i=0;i<VOICES;i++){
  Voice *w=v+i;
  if(w->ch==ch&&w->gain>0&&kind!=7){
   if(ch==4||ch==2)fade(w,ch==4?.99934f:.9974f);
   if(ch<2&&w->note==note&&(!finger.string_no||!w->manual))fade(w,.997f);
   if(!finger.string_no&&ch==0&&kind!=3&&!w->manual&&kind!=4&&w->age>500){
    // Neighbouring frets share a string. A wide reach lets the previous
    // note ring, with a shorter overlap at high tempos.
    int jump=note-w->note;
    float overlap=bpm>146?.99980f:.999945f;
    if(tap)overlap=bpm>146?.99976f:.999951f;
    fade(w,jump>-3&&jump<3?.9989f:overlap);
   }
   if(!finger.string_no&&ch==1&&kind!=3&&kind!=4&&!w->manual&&w->age>(unsigned)(rate/18)){
    if(styles[bank].power)fade(w,bpm>145?.99892f:.99945f);
    else if(auto_strum&&kind==0&&step%8==0)fade(w,.99918f);
    else if(bpm>135)fade(w,.99978f);
   }
   if(ch==3&&(note==2||note==9)&&(w->note==3||w->note==10))fade(w,.997f);
  }
  float score=w->gain/(1+w->pos*.00034f);
  if(w->gain<.0008f)score=0;else if(w->delay)score+=1;
  if(score<lowest){lowest=score;idx=i;}
 }
 Voice *w=v+idx;
 // Preserve continuity at the channel input if all 18 voices are occupied.
 if(w->gain>.0008f)residue[w->ch]+=w->recent_out;
 w->recent_out=0;w->arranged=auto_line;w->finger=finger;
 w->ch=ch;w->id=id;w->note=note;w->age=0;w->manual=kind==3;
 w->stream=data_pl+clip->start;w->a=w->b=w->decoded=0;w->limit=clip->frames;
 // Small human variations stay local to the player. Neither tempo nor
 // phrase selection consumes this stream. Preserve deliberate strum order.
 float touch=feel(ch);
 float late=ch==3?(note==1||note==6?3.7f:2.1f):ch==0?5.4f:ch==1?4.6f:3.6f;
 w->delay=(int)((wait+touch*late)*.001f*rate);
 float dyn=feel(ch)-.5f;
 w->gain=amp*(1.f+dyn*(ch==0?.22f:ch==1?.18f:.13f));w->speed=velo;w->lp=w->pos=0;
 w->damp=kind==2?(ch<2?.99994f:.99979f):ch==0?.999988f:ch==1?.999987f:ch==2?.999993f:1;
 w->attack=ch==7?.00022f:ch==4?.0014f:ch<3?.048f:.43f;w->env=0;
 w->tone=ch==0?.76f:ch==1?.68f:ch==2?.34f:.95f;
 w->goal=velo;w->bend=w->vib=0;
 if(ch==4){w->vib=.0016f;w->speed*=.997f;w->bend=.0018f;}
 if(ch<2){
  if(kind==5){w->speed*=.891f;w->bend=.00068f;}
  if(kind==6)w->vib=.0047f;
  if(tap){
   // Let gentler hammer-ons lose more high partials than accented ones.
   float pressure=amp>.88f?1.f:amp*1.13636f;
   w->attack=(kind==1?.018f:.012f)*(.78f+.30f*pressure);
   w->tone=note<61?.57f:note<65?.46f:note<70?.335f:.285f;
   w->tone*=.73f+.30f*pressure;
   w->damp=kind==8?.999965f:.999983f;
  }
  if(tap&&note>63&&amp<.72f)w->tone*=.91f;
  if(ch&&id<PL_CLIP_HAMMER&&(id&1)&&note>=50){
   w->attack=.008f;w->tone=note<58?.37f:.314f;
  }
  w->tone*=.48f+.0052f*S[TONE]+dyn*.13f;
  if(repeat_fret){
   static const float pressure[]={1.f,1.015f,.93f,1.f,.90f};
   w->gain*=pressure[repeat_fret];
   w->attack*=repeat_fret&1?.78f:.45f;
   w->tone*=repeat_fret&1?.91f:.75f;
  }else if(motion<0){
   w->attack*=.77f;w->tone*=.88f;
  }else if(motion>0&&tap){
   w->attack*=1.12f;
  }
  // The two original takes around E4/G#4 differ greatly in pick
  // brightness. Match the harder transient, without EQ on the entire bus.
  if(!ch&&id<PL_CLIP_RHYTHM){
   static const float edge[24]={
    1,1,1,1,1,1,.41f,1,.67f,1,.31f,1,.163f,1,.142f,1,.225f,1,1,1,1,.20f,1,1
   };
   if(edge[id]<1.f){
    w->tone*=edge[id];w->attack*=.80f;
    if(edge[id]<.25f)w->gain*=id==14?1.42f:id==16?1.205f:1.305f;
    else if(edge[id]<.5f)w->gain*=1.057f;
   }
  }
  if(S[PALM]&&kind!=2)w->damp*=1.f-.00000145f*S[PALM];
 }
 // Time to about 90% level, in steps of 2 ms. Native sample attack is
 // preserved at zero. Damping shortens even one-shot kit samples.
 if(S[RISE_PL+ch]){
  // Add to the instrument's native attack, including slow bowed strings.
  w->attack=1.f/(1.f/w->attack+S[RISE_PL+ch]*rate/1151.3f);
 }
 float trim=S[DAMP_PL+ch]*.01f;
 w->damp*=1.f-78.f*trim*trim/rate;
 arm_string(w,idx,kind,tuning);
 meters[ch]=100;last[ch]=note;
}
static void emit(int ch,int note,float amp,int wait,int kind){
 emit_finger(ch,note,amp,wait,kind,(Fingering){0,0});
}
