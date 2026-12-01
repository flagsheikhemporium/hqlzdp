// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
// The transport never changes speed for a guitar. Only the guitar's own
// grid stretches. User notes and explicit rests override accompaniment.
static void select_style(int i){
 savepoint(-1);
 for(int k=0;k<VOICES;k++){
  Voice *w=v+k;
  if(w->delay>0)w->gain=0;
  else if(w->ch!=3)fade(w,w->ch==2?.9981f:.99942f);
 }
 preset(i);chain=0;bar=startbar();next_style=-1;refresh();
 lap=0;fill=0;pstep=0;phrase_span=phrase_bars(pad);
 int lifted=released;perform_reset();released=lifted;
}
#include "grooves.h"
static void low_end(int d,int t,int sec,int alt,int busy,int echo){
 if(alt){bass_part(d,t,alt,busy,echo);return;}
 int bass=pitch(d)-24;
 while(bass<28)bass+=12;
 int hit=bank==0?(t==0||t==9||(sec&&t==6)):bank==1?!(t%2):
   bank==2?(t==0||t==3||t==6||t==10||t==12):((styles[bank].bass>>t)&1);
 if(!t)hit=1;
 if(bank==3)hit=(!t||t==8||((bar%2)&&t==6)||(!busy&&t==13));
 if(bank==1)hit=t==0||t==4||t==8||t==12||(sec&&!busy&&t==6);
 if(bank==6)hit=t==0||t==6||t==8||t==12||(!busy&&bar%2&&t==2);
 if(bank==11)hit=!t||t==6||t==8||t==12||(sec&&!busy&&t==10);

 if(echo&&t%4==2)hit=1;
 if(busy&&t&&t%4&&t!=6&&t!=9)return;
 if(busy&&bank==1&&t%4)return;
 if(!busy&&bar%2&&t==count()-2){
  int goal=pitch(S[CHORD+((bar+1)%8)]%7)-24;
  while(goal<28)goal+=12;
  if(goal!=bass){bass=goal+(goal>bass?-2:2);hit=1;}
 }else if(t>count()/2&&bank==9&&!busy)bass+=12;
 // A quiet lead-in into the next root in the space after the drums.
 if(bank==0&&t==14&&bar%4==3&&!busy&&!hit){
  int goal=pitch(S[CHORD+((bar+1)%8)]%7)-24;
  while(goal<28)goal+=12;
  if(goal!=bass){emit(2,goal+(goal>bass?-2:2),.54f,8,2);return;}
 }
 if(hit)emit(2,bass,t?(t%4?.66f:.78f):.96f,bank==0?7:bank==11?1:3,t%4&&!busy?2:0);
}
static void kit(int t,int sec,int busy,int echo,int pause){
 int n=count(),lastBeat=step>=n-4;
 unsigned f=weave(917*bank+(unsigned)(lap/4)*13+bar+23);
 int request=fill||queued>=0;
 int turn=step==0&&bar%4==0;
 int fillType=request?1+f%3:bank==1&&bar==3?2:bar%4==3&&!busy&&f%4?1+f%3:0;
 int kick=t==0||(bank==0?(t==7||t==10||(bar%2&&t==14)):bank==1?(t==6||t==8||t==14):(t==6||t==9||t==12));
 int sn=bank==2?(t==4||t==10):(t==4||t==12);
 if(bank>=3){
  kick=(styles[bank].kick>>t)&1;sn=(styles[bank].snare>>t)&1;
  if(bank==5){
   if(lap<2)kick=sn=0;
   if(lap%32>=16){kick=t==0||t==5||t==9;sn=t==6;}
  }
  if(bank==11&&!sec){
   kick=t==0||t==3||t==10;sn=t==8;
  }
  if(bank==3){
   kick=t==0||t==6||((bar%2)&&t==10)||(sec&&t==8);
   sn=sec?(t==4||t==12):t==8;
  }
  if(bank==9&&!sec){kick=t==0||t==9;sn=t==4||t==12;}

  if(sec&&bank==4){sn=t==4||t==12;kick|=t==8;}
  if(sec&&bank==5)kick|=t==9;
 }
 if(pause&&(!fillType||!lastBeat)){
  if(step%4==0)emit(3,9,.32f,3,0);
  return;
 }
 if(lastBeat&&fillType&&(!busy||request||pause)){
  int k=step-(n-4);
  if(!k)emit(3,1,.79f,5,0);
  if(k==1&&fillType==2&&!busy)emit(3,1,.36f,11,0);
  if(k==2)emit(3,fillType==1?1:7,.65f,3,0);
  if(k==3&&fillType!=1&&!busy)emit(3,8,.73f,5,0);
  if(kick&&!k)emit(3,0,.81f,1,0);
  return;
 }
 if(variation(3)){drum_part(t,variation(3),busy,echo,turn,sec);return;}
 if(busy&&t%4&&t!=6&&t!=10&&t!=7)kick=0;
 if(kick||echo)emit(3,0,kick?(t?.86f:1.0f):.57f,0,0);
 int soft=!sec&&(bank==0||bank==5||bank==7||bank==10);
 if(sn)emit(3,soft&&!(bar%2)?6:(sec&&styles[bank].power&&t==12?11:1),
   soft?((bar%2)?.76f:.65f)*(t==4?.86f:1.02f):sec?.99f:.91f,
   bank==3?2:bank==5?14:soft&&t==4?13:8,0);
 if(!sn&&busy&&t==n-5&&bar%4==2&&(bank==0||bank==11))emit(3,1,.20f,7,0);
 if(!busy&&!sn&&t==n-5&&(bar+lap/4)%3==1)emit(3,1,.25f,9,0);
 if(turn&&((sec&&bank!=5)||(bank==5&&lap>=16)))emit(3,5,.49f,6,0);
 else if(!(t%2)&&!(bank==5&&lap<4&&t%3)){
  int cym=t==n-2&&bar%2&&!busy?3:sec&&(bank==0||bank==4||bank==7)?4:sec&&t%4==0?10:2;
  if(bank==0&&bar%4==3&&t==n-2&&!sec)return;
  float a=t%4?(t%8==2?.20f:.27f):(t%8?.36f:.45f);
  emit(3,cym,a*(busy?.82f:1.f)*(t%4==2&&bar%2?.82f:1.f),t%4?(bpm<115?10:6):2,0);
 }
}
#include "variants.h"
static void tick(void){
 int changeBank=next_style>=0&&step+1>=count();
 int newPad=pending>=0;
 if(newPad){
  picking.count=guide.count=0;pad=pending;pstep=0;pending=-1;phrase_span=phrase_bars(pad);
 }else if(pad>=0){
  ++pstep;
  int end=pstep%(count()*phrase_span)==0;
  if((repeat==2&&released==pad)||(end&&!repeat)){
   pad=released=-1;pstep=0;
   if(autoend&&!changeBank){stop();return;}
  }else if(end){
   if(phrase_span!=phrase_bars(pad)){phrase_span=phrase_bars(pad);pstep=0;}
   if(pstep>1000000)pstep%=count()*phrase_span*315;
  }
 }
 if(++step>=count()){
  step=0;
  if(next_style>=0){
   if(queued>=0){change(6,queued);queued=-1;}
   select_style(next_style);if(pad<0)autoend=0;
  }else nextbar();
 }
 if(!step){
  if(next_cut>=0){change(GROUP,next_cut);next_cut=-1;picking.count=guide.count=brush_count=0;}
  commit_patterns();
 }
 int d=S[CHORD+bar]%7,sec=bar>=4;
 int p=pad>=0?pad:S[HOOK+bar]-1,span=pad>=0?phrase_span:phrase_bars(p);
 int posn=pad>=0?pstep:p>=0?cycle_position(p,step):bar*count()+step;
 // Breathe without gating the reverb or interrupting a held phrase.
 int pause=(bank==1&&bar==3&&step>=8)||(bank==3&&bar%4==2&&step>=13)||(bank==8&&bar==3&&step>=10);
 brk_active=pause;
 // Keep the same cue for the bass, drummer and replies. A second
 // melodic plan is only needed when the lead has its own override.
 Line cue=played_line(p,posn,span),line=cue;
 int independent=pl_variant(0)!=S[SEED];
 if(independent){
  local_line=1;line=played_line(p,posn,span);local_line=0;
 }
 int arranged=cut_active();
 int porch=new_urbana(),grip=porch?urbana_shape():-1;
 if(porch)urbana_lift(grip);
 Fingering finger={0,0};
 if(porch&&line.note>=0&&line.note>=48+shift&&line.note<=76+shift)
  finger=urbana_fret(line.note);
 if(bank==12&&line.note>=50+shift&&line.note<=76+shift)finger=berwyn_fret(line.note);
 if(pad<0&&(pause||!pass(0)||S[pos(bar,0,step)]))line.note=cue.note=-1;
 if(!(muted&1)&&lev[0]){
  phrase_touch(&line,&picking);
  if(independent)phrase_touch(&cue,&guide);
  else {cue=line;guide=picking;}
 }
 // A fretting hand comes off the strings before a real rest.
 if(p==0&&!variation(0)&&count()==16&&(step==12||step==13)&&bar%4==1){
  // First the pad of the fingertip, then the weight of the hand.
  // The room and sustained manual keys keep their own decay.
  for(int i=0;i<VOICES;i++)if(v[i].arranged&&v[i].age>(unsigned)rate/16)
   fade(v+i,step==12?.99954f:.9989f);
 }
 if(pause&&line.note<0){
  for(int i=0;i<VOICES;i++)if(v[i].arranged&&v[i].age>(unsigned)rate/8)
   fade(v+i,v[i].age>(unsigned)rate/4?.99939f:.99972f);
 }
 if(p>=0&&bar%4==3&&step==count()-1&&line.note<0&&bank!=5){
  for(int i=0;i<VOICES;i++)if(v[i].arranged&&v[i].age>(unsigned)rate/8)fade(v+i,bpm>140?.99907f:.99944f);
 }
 int here=!(muted&1)&&lev[0]&&(cue.note>=0||S[pos(bar,0,step)]>1);
 int busy=0;
 if(!(muted&1)&&lev[0]){
  int notes=0;
  for(int k=0;k<5;k++)notes+=played_line(p,posn+k,span).note>=0;
  busy=notes>=3||(p>=0&&notes>=2)||S[pos(bar,0,step)]>1;
 }
 for(int ch=0;ch<8;ch++){
  auto_strum=0;
  if(muted&(1<<ch))continue;
  if(!ch&&pad>=0){pick(line,finger);continue;}
  if(manualstep(ch,d,step))continue;
  if(!pass(ch))continue;
  int alt=variation(ch),t=step;
  if(alt&&ch>3)t=(step+alt)%count();
  if(pause&&ch!=3)continue;
  if(!ch){pick(line,finger);continue;}
  if(S[1]>=PL_LANES&&pl_variant(ch)!=17){
   alternate(ch,d,step,alt,busy,here,sec,grip,pause);continue;
  }
  if(ch==4&&!alt&&S[1]>=PL_SCORED&&brass_level(bank,S[GROUP],sec)){
   brass_reply(d,t);continue;
  }
  if(ch==1){
   auto_strum=1;
   if(arranged&&!alt){cut_answer(d,t,here,sec,grip);continue;}
   if(grip>=0&&!alt){
    Fingering answer=urbana_answer(grip,t,here,p);
    if(answer.string_no){
     float amp=!t?.94f:t==6?.80f:t==11?.57f:.74f;
     if(answer.string_no==1)amp*=.74f;
     emit_finger(1,urbana_pitch(1,answer),amp,t?8:4,0,answer);
    }
    continue;
   }
   if(!alt&&p==0&&!variation(0)&&bar%4==1&&count()==16&&t>=11){
    int answer=(lap/4+pl_variant(1)+bank)%3;
    if(!here&&(t==12||(t==14&&answer!=2))){
     int z=chordtone(S[CHORD+bar],1);
     if(t==12)z=answer==0?d+2:d+4;
     else if(!answer)z=d+4;
     if(pitch(z)==guide.prior)z-=7;
     emit(1,pitch(z),t==12?.60f:.47f,8,t==14&&bank==11?2:0);
    }
    continue;
   }
   if(alt){guitar_part(d,t,alt,busy,here);continue;}
   if(bank==4&&sec&&t%4==0){
    // Sustained power dyads open into the chorus.
    int lo=pitch(d)-12;while(lo<39)lo+=12;
    emit(1,lo,.86f,2,0);emit(1,lo+7,.78f,10,4);emit(1,lo+12,.61f,18,4);
   }else if(busy||p>=0){
    int down=!t||(t==8&&count()==16)||(t==6&&count()!=16);
    if(down&& (bank==0||bank==7||bank==10)){
     int top=bank==10?9:7;
     if(top==d+4)top=d+8;
     // Use the same three notes, but brush back across the strings
     // on the second stroke. Leave the lead room on unison attacks.
     int up=t!=0,match=here&&cue.note==pitch(d);
     // The spacing guard runs on the first audible string of each stroke.
     if(up)emit(1,pitch(top),.60f,5,4);
     else emit(1,pitch(d),match?.60f:.76f,5,0);
     emit(1,pitch(d+4),up?.52f:.61f,up?18:21,4);
     if(up)emit(1,pitch(d),match?.47f:.63f,32,0);
     else emit(1,pitch(top),.46f,39,4);
    }else if(down){
     int base=pitch(d)-12;while(base<40)base+=12;
     emit(1,base,.70f,5,0);emit(1,base+7,.62f,18,4);
     if((!busy||sec)&&base+12!=pitch(d))emit(1,pitch(d+7),.47f,32,4);
    }else if(!here&&(!busy||t%8==3)&&(t%4==3||t==count()-2)){
     // Don't answer twice into a downstroke. At speed, give the new
     // chord at least an eighth of space. In Urbana answer in the gaps.
     int n=count();
     if(t==n-1||(bpm>=116&&(t==split_beat(n)-1||t==n-3)))continue;
     if(bank==3&&t==n-2&&bar%2==0)continue;
     if(bpm>=116&&((n!=16&&t==7)||(bank==4&&sec&&t%4==3)))continue;
     // Reply on a ringing open string or the ninth.
     int z=bank==0||bank==7?(bar%2?7:4):chordtone(S[CHORD+bar],(t/3+bar)%3);
     if(bank==0&&t>=8)z=(bar%2?4:7);
     // Soft single-string replies. On a fast pulse keep them below the lead.
     emit(1,pitch(z),busy?.43f:.50f,10,0);
     if(bank==7&&t==3&&!busy&&bpm<130){
      // Three evenly spaced attacks over two eighths.
      emit(1,pitch(d+4),.47f,7+20000/bpm,0);
      emit(1,pitch(d+2),.42f,7+40000/bpm,0);
     }
    }
   }else if(!here||!t||t%4==0)rhythm(d,t,sec);
   if(t==count()-2&&bar%2&&!busy&&p<0)emit(1,pitch(d),.075f,11,7);
   continue;
  }
  int echo=S[8]&&S[pos(bar,0,step)]>1&&(step%2==0)&&step>0;
  if(arranged&&!alt&&ch==2){cut_bass(d,t,sec,echo);continue;}
  if(arranged&&!alt&&ch==3){cut_kit(t,sec,echo,pause);continue;}
  if(porch&&!alt&&ch==2){urbana_bass(d,t,echo);continue;}
  if(porch&&!alt&&ch==3){urbana_drums(t,sec,echo);continue;}
  if(ch==2){low_end(d,t,sec,alt,busy,echo);continue;}
  if(ch==3){kit(t,sec,busy||p>=0,echo,pause);continue;}
  if(ch==4&&bar%2&&!here&&(!busy||t==count()-5)){
   if(t==(bank==1?2:3))emit(4,pitch(d+4),.69f,13,0);
   if(t==7||t==count()-5)emit(4,pitch(d+(t==7?2:bar==7?0:1)),.62f,9,0);
  }
  if(ch==5&&(t%4==2||t==count()-1)&&(!busy||t==6))emit(5,t%4==2?99:125,t==6?.47f:.36f,8,0);
  if(ch==6&&!(bar%2)&&(t==2||t==count()-4)&&!here&&!busy)emit(6,pitch(d+(t==2?11:9)),.66f,6,0);
  if(ch==7&&(sec||alt)&&t==0){
   emit(7,pitch(d),.58f,15,0);emit(7,pitch(d+4),.40f,28,0);
  }
 }
}
