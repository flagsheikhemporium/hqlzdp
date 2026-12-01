// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// Urbana, two players. Store concert pitches in the song, finger numbers
// only in transient voices. Player 2 uses D A E A C# D, capo III.
static const unsigned char urbana_open[2][6]={
 {41,45,48,55,60,64}, {41,48,55,60,64,65}
};
static int urbana_pitch(int ch,Fingering f){
 return urbana_open[ch][6-f.string_no]+f.fret+shift;
}
static Fingering urbana_fret(int n){
 int v=n-shift;
 int i=v>=64?5:v>=60?4:v>=55?3:2;
 return (Fingering){6-i,v-urbana_open[0][i]};
}
// Hand positions on the accompanying guitar. -1 skips a string.
static const signed char urbana_grip[4][6]={
 {-1,0,0,2,0,-1}, // Cadd9
 { 0,0,0,0,0,-1}, // Fmaj9
 { 2,2,0,2,0,-1}, // G6
 {-1,0,2,0,0,-1}  // Am7/C
};
static int urbana_shape(void){
 switch(S[CHORD+bar]){
  case 0:return 0;
  case 3:return 1;
  case 4:return 2;
  case 5:return 3;
  default:return -1;
 }
}
// Keep the first riff and PLAY related, with a distinct reply on riff 1.
// Different chords and part selections keep their normal generators.
static int urbana_theme(int p){
 return new_urbana()&&p<=0&&!variation(0)&&urbana_shape()>=0;
}
static Line urbana_call(int p,int t){
 // Original motif. 12 sixteenths, moving voice against open C and E.
 // Digits are string number and fret. 0 leaves a space for the other player.
 static const unsigned char shapes[8][12]={
  {45,10,22,20, 0,30, 0,32, 0,20, 0, 0},
  {40,10,22,20, 0,30, 0,20,32, 0,30, 0},
  {45,10,22,20, 0,30, 0,32, 0,22,20, 0},
  {30,13,10, 0,22, 0,20, 0,30, 0, 0, 0},
  {15, 0,13,10, 0,20,32, 0,10, 0,13, 0},
  {13, 0,22, 0,10, 0,13, 0,17, 0, 0, 0},
  {15,13, 0,10, 0,20,22, 0,10, 0,20, 0},
  {13, 0,10, 0,22,20, 0,30, 0, 0, 0, 0}
 };
 // A changed chord reuses a compatible hand position from the same phrase.
 static const unsigned char home[]={1,0,3,4};
 static const unsigned char harmony[]={3,0,3,4,5,4,3,0};
 int b=harmony[bar]==S[CHORD+bar]?bar:home[urbana_shape()];
 int a=(t+S[ROTATE])%12;
 int f=shapes[b][a];
 if(p==0){
  static const unsigned char high[4][12]={
   {32,0,13,10,0,20,22,0,10,0,20,0},
   {30,0,13,10,0,22,20,0,30,0, 0,0},
   {32,0,13,10,0,20,22,0,15,13,0,0},
   {30,0,22, 0,10,0,13,0,10,0, 0,0}
  };
  f=high[b%4][a];
 }
 Line e={-1,0,0,0,0};
 if(!f)return e;
 // Vary only the reply. The stock seed has a repeatable first statement.
 unsigned cycle=S[EVOLVE]?lap/S[EVOLVE]:0;
 if(a>=5&&(lead_seed()!=17||cycle||S[MORPH]>16)){
  unsigned r=weave(lead_seed()*571u+cycle*59u+b*13u+a);
  if(r%100<S[MORPH]||(a==8&&S[MORPH]))f=(r&256)?20:10;
 }
 e.note=urbana_pitch(0,(Fingering){f/10,f%10});
 e.wait=t%6?5:1;
 e.strength=(!t?.88f:t==1||t==7?.81f:t==6?.76f:.68f)*(bar<4?1.f:1.04f);
 return e;
}
static Fingering urbana_answer(int row,int t,int here,int p){
 // Different right-hand accents in the second half. Only double the first
 // pulse. A player-entered note can displace a reply without being echoed.
 static const unsigned char path[4][12]={
  {6,0,0,0,4,0,3,0,2,0,4,0},
  {4,0,0,0,5,0,4,0,0,2,0,3},
  {6,4,0,0,3,0,0,5,0,4,0,3},
  {6,5,0,4,0,3,0,4,0,2,0,0}
 };
 static const unsigned char high_reply[2][12]={
  {6,4,0,0,5,0,0,3,0,4,0,0},
  {6,5,0,0,4,0,0,3,0,2,0,4}
 };
 int s=p==0?high_reply[bar&1][t]:path[(bar&1)+2*(bar>=4)][t];
 if(!s||(t&&here))return (Fingering){0,0};
 if(row==2&&!t)s=6;
 if(s==6&&row==0)s=5;
 if(s==6&&row==3)s=4;
 return (Fingering){s,urbana_grip[row][6-s]};
}
static void urbana_lift(int row){
 for(int i=0;i<VOICES;i++){
  Voice *w=v+i;
  if(!w->finger.string_no||w->epoch!=neck_epoch||!w->age||!w->gain)continue;
  int fret=w->finger.fret;
  if(w->age>(unsigned)(fret?rate*2/3:rate*5/4))fade(w,.99966f);
  int lift=fret||(w->ch&&(row<0||urbana_grip[row][6-w->finger.string_no]!=0));
  if((!step&&lift)||w->note!=urbana_pitch(w->ch,w->finger))fade(w,.99915f);
 }
}
static void urbana_bass(int d,int t,int echo){
 if(!lap&&!bar&&!echo)return;
 int n=pitch(d)-24;
 while(n<28)n+=12;
 if(!t||t==7||(bar>=4&&t==4)||echo)
  emit(2,n,!t?.77f:.52f,t?7:3,t?2:0);
}
static void urbana_drums(int t,int sec,int echo){
 if((fill||queued>=0)&&t>=8){
  if(t!=9)emit(3,t==8?1:t==10?7:8,.57f,4,0);
  return;
 }
 if(!t||t==7||(bar%2&&t==10)||echo)emit(3,0,!t?.86f:.59f,0,0);
 if(t==6)emit(3,sec||bar%2?1:6,sec?.89f:.75f,7,0);
 if(t==4&&bar%2)emit(3,1,.24f,11,0);
 if(!t&&sec&&bar==4)emit(3,5,.36f,6,0);
 else if(!(t%2))emit(3,sec?4:t==10&&bar%2?3:2,t%6?.23f:.41f,t?6:2,0);
}
