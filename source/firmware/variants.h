// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// One motif per two bars. Adjacent values change the rhythmic family.
// Further revolutions alter voicing and pickups inside that family.
static unsigned phrase_hash(int v,int ch){
 unsigned epoch=S[EVOLVE]?lap/S[EVOLVE]:0;
 return weave(v*3511u+bank*37u+S[GROUP]*257u+ch*977u+(bar>>1)*71u+epoch*227u);
}
static Line played_line(int p,int posn,int span){
 int v=lead_seed();
 if(S[1]<PL_LANES||v==17)return plan(p,posn,span);
 int n=count(),t=posn%n,k=(v-17)&7;
 unsigned r=phrase_hash(v,0);
 // Reorder the notes within each beat without moving the next downbeat.
 // Keep the original time base for held pads and saved, stretched hooks.
 int beat=n==12&&bank!=12?3:n==14?2:4;
 int a=t%beat,src=t;
 if(p<0&&a){
  if(k==1||k==5)src=t-a+beat-a;
  else if(k==2||k==6)src=t-a+(a+1)%beat;
 }
 Line e=plan(p,posn+src-t,span);
 int chord=S[CHORD+bar],anchor=downbeat(t);
 if(t&&!anchor&&((k==7&&a)||(k==3&&(t&1))||(k==6&&a==1)))e.note=-1;
 if(p<0&&e.note<0&&((k==1&&t==split_beat(n)-1)||(k==4&&!(t%2))||
     (k==5&&t%3==0)||(k==6&&t==n-2))){
  e=(Line){pitch(chordtone(chord,1+(r+t)%2)),0,5,0,.66f};
 }
 if(e.note<0)return e;
 static const signed char contour[8][4]={
  {2,4,5,2},{4,-2,2,1},{2,1,4,-1},{-2,-4,2,-1},
  {2,-2,4,-3},{-4,3,1,2},{2,4,-1,1},{-2,1,-3,2}
 };
 int z=degreeof(e.note-shift)+contour[k][(t+bar+(r>>9))&3];
 if(anchor)z=snap_degree(z,chord);
 int note=pitch(z);
 while(note<(bank==12?50:48)+shift)note+=12;
 while(note>(bank==12?71:74)+shift)note-=12;
 e.note=note;e.extra=0;
 if(!anchor&&k==4&&a)e.kind=2;
 return e;
}
static void trumpet(int z,float amp){
 int q=pitch(z);
 while(q<60+shift)q+=12;
 while(q>74+shift)q-=12;
 emit(4,q,amp,12,0);
}
// Short answers with room to breathe. Long tones across the Urbana
// phrase, a more percussive pickup into the Oak Park refrain.
static void brass_reply(int d,int t){
 int b=bar&3;
 if(!bank){
  if((b==0&&t==5)||(b==1&&t==2)||(b==2&&t==7))
   trumpet(d+(b==0?4:b==1?2:7),.83f);
  if((b==1||b==3)&&t==8)trumpet(d+(b==1?4:2),.73f);
 }else if((b!=2&&t==3)||(b%2&&t==10)||(!b&&t==12))
  trumpet(d+(t==3?4:b==3?0:2),t==3?.86f:.76f);
}
static void alternate(int ch,int d,int t,int alt,int busy,int here,int sec,int grip,int pause){
 static const unsigned char grooves[8]={5,3,2,1,6,4,7,1};
 static const unsigned short answer[8]={0x4545,0x4929,0x1115,0x0141,0x5555,0x9249,0x2449,0x0109};
 int v=pl_variant(ch),k=(v-17)&7,n=count(),mid=split_beat(n);
 unsigned r=phrase_hash(v,ch);
 int echo=S[8]&&S[pos(bar,0,t)]>1&&t&&!(t&1);
 int groove=grooves[k];
 if(alt)groove=1+(groove-1+alt)%7;
 int pickup=(bar&1)&&t==n-((r&1)?2:3);
 if(ch==1){
  auto_strum=1;
  if(grip>=0||bank==12){
   if(!((answer[k]>>t)&1)&&!(pickup&&!busy))return;
   if(bank==12){berwyn_thumb(d,t?(t+2*((r+alt)%5))%12:0,here,sec);return;}
   int i=t?1+(t/2+bar+r+alt)%4:0;
   if(urbana_grip[grip][i]<0)i=1;
   Fingering f={6-i,urbana_grip[grip][i]};
   emit_finger(1,urbana_pitch(1,f),!t?.92f:here?.46f:.72f,t?8:2,0,f);
  }else guitar_part(d,t,groove,busy,here);
  return;
 }
 if(ch==2){
  if(pickup&&k!=3&&k!=7){
   int z=pitch(d+((r&2)?4:2))-24;while(z<29)z+=12;
   emit(2,z,.72f,3,2);
  }else bass_part(d,t,groove,busy,echo);
  return;
 }
 if(ch==3){
  if(pause||((fill||queued>=0)&&t>=n-4)){kit(t,sec,busy,echo,pause);return;}
  drum_part(t,groove,busy,echo,!t&&!(bar%4),sec);
  if(pickup&&k!=7&&k!=3)emit(3,(r&4)?7:6,.38f,5,0);
  return;
 }
 int phase=((k+alt)&1)+2*((r>>13)&1);
 int start=1+phase;
 int z=chordtone(S[CHORD+bar],(phase+bar+(t>=mid))%3);
 if(ch==4){
  if((t==start&&((bar&1)||k==4))||(t==mid+phase&&!(bar&1)))
   trumpet(z,.82f);
  if(k!=7&&k!=3&&(bar&1)&&t==n-3)trumpet(d+((r&1)?4:7),.68f);
 }else if(ch==5){
  if(((answer[k]>>((t+1+phase)%n))&1)||pickup)
   emit(5,90+phase*8+(t>=mid?13:0),t&1?.38f:.49f,6,0);
 }else if(ch==6){
  if(t==start||(t==mid+phase&&k!=7)||(k==4&&pickup))
   emit(6,pitch(z+7),here?.42f:.64f,9,0);
 }else if(t==phase||(k==4&&t==mid+phase)){
  emit(7,pitch(z),.53f,12,0);emit(7,pitch(z+(k&1?4:2)),.38f,26,0);
 }
}
