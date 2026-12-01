// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
static int snap_degree(int z,int chord);
#include "score.h"
#include "meter.h"
// Cue A in Urbana is the exact Urbana Lab performance, including riff 1.
static int cut_active(void){return S[1]>=PL_SCORED&&(bank||S[GROUP]);}
static int paired(void){return S[1]>=PL_METER&&pair_id[bank];}
// Logan Square C stays on a one-bar pad grid. Let the guitar answer
// off the bass figure rather than reinforcing all six original hits.
static int logan_c(void){return S[1]>=PL_METER&&bank==13&&S[GROUP]==2;}
static int written_hits(void){return paired()||logan_c();}
static const Cut *measure_of(int second){
 static const Cut logan={"9.76..4.7..6..4.",0x1491,0x2149,0x0941,0x1010,3};
 if(logan_c())return &logan;
 if(paired())return &pairs[pair_id[bank]-1][S[GROUP]][second&1];
 return &score[bank][S[GROUP]];
}
static const Cut *cut(void){return measure_of(bar);}
static int downbeat(int t){
 return count()==14?(!t||t==6||t==10):t%(count()==12&&bank!=12?6:4)==0;
}
// D A D G A D. The fretting hand uses the top four strings for the tune.
static Fingering berwyn_fret(int note){
 int n=note-shift;
 int base=n>=62?62:n>=57?57:n>=55?55:50;
 return (Fingering){base==62?1:base==57?2:base==55?3:4,n-base};
}
// The first and second bars are separately scored. Lookahead must read
// the right half even across a barline. Rotation is local to the bar.
static Line cut_lead(int posn,int span){
 int t=posn%count();
 const Cut *q=measure_of((posn/count())%span);
 Line e={-1,0,0,0,0};
 int n=count(),a=(t+S[ROTATE])%n,b=bar&3,chorus=bar>=4;
 int c=q->line[a];
 if(c=='.'||(b==3&&t>=n-2))return e;
 int z=c<='9'?c-'0':10+c-'a';
 int strong=downbeat(t),chord=S[CHORD+bar];
 // Retain the opening contour. On the repeat, answer the end of the
 // sentence in the opposite direction. Lean up to the chorus.
 if(t>=n/2&&b)z+=b==1?-1:b==2?2:-2;
 if(chorus)z+=q->touch==5?4:q->touch==1?1:2;
 if(!strong&&(lead_seed()!=17||S[EVOLVE]||S[MORPH]>16)){
  unsigned turn=S[EVOLVE]?lap/S[EVOLVE]:0;
  unsigned r=weave(569u*lead_seed()+turn*283u+a*17+bar);
  if(r%100<S[MORPH])z+=r&256?2:-1;
 }
 if(strong||b==3)z=snap_degree(z,chord);
 while(z<0)z+=7;
 int note=pitch(z);
 if(note<48+shift)note+=12;
 if(note>76+shift)note-=12;
 e.note=note;
 e.kind=q->touch==5&&t&&!strong?2:!bank||bank==12?0:q->touch==2&&!strong&&t%3==0?1:0;
 e.wait=strong?2:q->touch==1?10:5;
 e.strength=(strong?.93f:t%2?.67f:.78f)*(chorus?1.04f:.96f);
 e.extra=chorus&&q->touch==4&&strong;
 return e;
}
// Low thumb, middle pair, high answer. Fret arrays are DADGAD, e.g.
// G = 5 5 0 0 0 0 and Bm = x 2 4 4 5 4. Do not double the melody.
static void berwyn_thumb(int d,int t,int here,int sec){
 static const signed char frets[7][6]={
  {0,0,0,2,0,4},{2,2,2,0,2,2},{4,4,4,2,0,4},
  {5,5,0,0,0,0},{-1,0,2,2,0,2},{-1,2,4,4,5,4},{-1,4,2,0,4,2}
 };
 static const unsigned char opens[]={38,45,50,55,57,62};
 static const unsigned char hand[4][6]={
  {0,3,2,4,1,3},{0,2,3,1,4,2},{0,4,1,3,2,4},{0,3,2,1,3,4}
 };
 int k=hand[S[GROUP]][t/2];
 if(t&1)k=here?2:4;
 if(!k&&frets[d][0]<0)k++;
 if(here&&k>2)k=2;
 int f=frets[d][k];
 emit_finger(1,opens[k]+f+shift,!t?.98f:k<2?.78f:here?.39f:.63f,k<2?1:7,0,(Fingering){6-k,f});
 if(sec&&!t)emit_finger(1,50+frets[d][2]+shift,.38f,24,4,(Fingering){4,frets[d][2]});
}
static void cut_answer(int d,int t,int here,int sec,int grip){
 const Cut *q=cut();
 int mood=q->touch,n=count(),on=(q->guitar>>t)&1;
 int strong=downbeat(t);
 if(bank==12){if(on)berwyn_thumb(d,t,here,sec);return;}
 if(!bank&&grip>=0){
  if(!on||(t&&here))return;
  // FCGCEF. Move the answer onto a different pair for each arrangement.
  static const unsigned char walk[3][6]={{6,4,5,3,2,4},{6,3,4,2,5,3},{6,5,3,4,2,3}};
  int k=walk[S[GROUP]-1][(t/2+(t?bar&1:0))%6];
  if(urbana_grip[grip][6-k]<0)k=5;
  Fingering f={k,urbana_grip[grip][6-k]};
  emit_finger(1,urbana_pitch(1,f),t?.70f:.94f,t?8:3,0,f);
  return;
 }
 if(!on&&(written_hits()||!(sec&&strong&&mood!=1)))return;
 int low=pitch(d)-12;
 while(low<38+shift)low+=12;
 float gain=bank==5&&!sec?.44f+.13f*bar:bank==4&&!sec?.76f:1.f;
 if(mood>=3||(sec&&styles[bank].power)){
  // Short palm strokes between the open chords, with an upstroke into B.
  int mute=t&&!strong&&!sec&&(mood!=4||t%4==2);
  gain*=!t?.88f:strong?.8f:mute?.53f:.66f;
  emit(1,low,gain,1,mute?2:0);
  if(written_hits()?strong||(!mute&&!here):!mute||mood==3)emit(1,low+7,.79f*gain,10,mute?2:4);
  if(!mute&&strong&&(written_hits()?(sec&&!t):(sec||mood==4)))emit(1,low+12,.52f*gain,18,4);
 }else if(!t){
  emit(1,low,.88f*gain,3,0);
  if(mood!=2||!here)emit(1,pitch(d+4),.47f*gain,23,4);
 }else if(!here||strong){
  int interval=(t*3/n+bar+S[GROUP])%3;
  int z=chordtone(S[CHORD+bar],interval+1);
  if(mood==1&&t>=n/2)z=bar&1?7:9;
  emit(1,pitch(z),gain*(here?.42f:.69f),mood==1?12:6,0);
 }else if(mood==2&&t%2)emit(1,pitch(d),.39f,11,2);
}
static void cut_bass(int d,int t,int sec,int echo){
 const Cut *q=cut();
 if((bank==12&&!sec&&(!S[GROUP]||bar<2))||
    (q->touch==1&&!bar&&!lap&&!echo))return;
 if(!((q->bass>>t)&1)&&!echo&&(written_hits()||!(sec&&downbeat(t))))return;
 int root=pitch(d)-24;
 while(root<28)root+=12;
 if(bank==9&&t>=8)root+=12;
 else if(t&&bar%2&&t>=count()-3)root+=pitch(d+4)-pitch(d);
 else if(bank==15&&t%8==6)root+=pitch(d+2)-pitch(d);
 emit(2,root,(bank==12?.61f:1.f)*(!t?.94f:t%4?.65f:.79f),bank==12?10:3,t&&!downbeat(t)?2:0);
}
static void cut_kit(int t,int sec,int echo,int pause){
 const Cut *q=cut();
 int n=count(),soft=q->touch==1||bank==12;
 if(t>=n-4&&(fill||queued>=0)){
  if(t!=n-3)emit(3,t==n-4?1:t==n-2?7:8,soft?.38f:.69f,6,0);
  return;
 }
 if(pause)return;
 if(bank==12){
  if(!sec&&(!S[GROUP]||bar<2))return;
  if(!t)emit(3,0,.48f,5,0);
  if(t==4||t==8)emit(3,t==4?6:9,t==4?.43f:.28f,12,0);
  return;
 }
 if((bank==5&&lap<2&&!sec)||(soft&&!sec&&!bar&&!lap))return;
 int kick=((q->kick>>t)&1)||echo,sn=(q->snare>>t)&1;
 if(!paired()&&sec&&n==16&&styles[bank].power){sn=t==4||t==12;kick|=t==8;}
 if(kick)emit(3,0,(!t?.99f:.81f)*(soft?.79f:1.f),0,0);
 if(sn)emit(3,soft&&!sec?6:1,soft?.71f:sec?.99f:.88f,soft?13:7,0);
 if(!sn&&t==n-5&&bar%2&&q->touch==2)emit(3,1,.25f,11,0);
 if(!t&&bar==4)emit(3,5,soft?.27f:.45f,4,0);
 else if(!(t%2)&&(!soft||sec||downbeat(t)||t==n-2)&&
         !(paired()&&!sec&&!downbeat(t)&&(bank==8||bank==10||bank==11)&&t!=n-2))
  emit(3,sec&&(!paired()||downbeat(t))?4:t==n-2&&bar%2?3:2,downbeat(t)?.39f:t%4?.22f:.3f,t%4?7:2,0);
}
