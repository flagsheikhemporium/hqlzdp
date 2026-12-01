// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// Patterns follow the current metre. Offsets are sixteenths, including
// 3+3+2 eighths in 4/4, 3+2+2 in 7/8 and two dotted quarters in 6/8.
// The user grid, written rests and density are evaluated before these.
static int split_beat(int n){return n==16?8:6;}
static int group_hit(int t,int n){
 return !t||t==6||(n==14&&t==10)||(n==16&&t==12)||(n==12&&(t==3||t==9));
}
static void guitar_part(int d,int t,int alt,int busy,int here){
 int n=count(),mid=split_beat(n),root=pitch(d)-12;
 while(root<40)root+=12;
 int third=pitch(chordtone(S[CHORD+bar],1)),fifth=pitch(d+4);
 int low5=pitch(d+4)-pitch(d)+root;
 int weak=t%2||here||busy;
 switch(alt){
 case 1: // Long open dyad with a common top note
  if(!t){emit(1,root,.78f,4,0);emit(1,fifth,.55f,22,4);emit(1,pitch(d==4?9:8),.38f,43,4);}
  if(t==mid+2&&!here&&bar%2)emit(1,third,.43f,10,0);
  break;
 case 2:{ // Cross-picked, with answers between the lead's attacks
  if(t&&t!=3&&t!=mid&&t!=mid+3&&t!=n-2&&!(t==5&&!busy&&n==16))return;
  int note=!t?root:t==3?fifth:t==5?pitch(8):t==mid?third:t==mid+3?pitch(d+7):fifth;
  emit(1,note,!t?.79f:here?.34f:.56f,5+t%4,0);
  break;}
 case 3: // High offbeats
  if(t%4==2||(n==12&&t==9&&bpm<116)){
   if(busy&&t>mid&&here)return;
   emit(1,third,.56f,10,0);emit(1,fifth,.45f,2,4);
  }
  break;
 case 4: // Additive group accents
  if(group_hit(t,n)){
   emit(1,root,.76f,3,0);emit(1,low5,.60f,11,4);
   if(!here)emit(1,pitch(d+8),.35f,23,4);
  }else if(!busy&&t%6==3)emit(1,third,.47f,5,0);
  break;
 case 5: // Palm-muted low string, opening on the last group
  if(!(t%2)&&(!busy||t%4==0||t==6||t==n-2)){
   int open=t==n-2;
   emit(1,root,weak?.65f:.87f,1,open?0:2);
   if(!t||open)emit(1,low5,.47f,9,open?4:2);
  }
  break;
 case 6: // Downstrokes with a lifted upstroke
  if(t%2||t==n-2||(busy&&t==mid-2))return;
  emit(1,root,t%4?.49f:.72f,t%4?9:1,t%4?2:0);
  emit(1,low5,t%4?.40f:.55f,t%4?2:8,t%4?2:4);
  break;
 case 7: // Open, then accelerate into a two-string tremolo
  if(!t){emit(1,root,.68f,5,0);emit(1,third,.54f,24,4);}
  else if(t>=mid&&(t%2==0||(!busy&&bpm<111&&t>=n-4)))
   emit(1,t%4<2?fifth:pitch(d+7),(.35f+.025f*(t-mid))*(here?.8f:1.f),4,0);
  break;
 }
}
static void bass_part(int d,int t,int alt,int busy,int echo){
 int n=count(),mid=split_beat(n),base=pitch(d)-24;
 while(base<28)base+=12;
 int interval=pitch(d+4)-pitch(d);
 int hit=!t||echo,up=0,shorten=0;
 switch(alt){
 case 1:break;
 case 2:if(t==mid){hit=1;up=interval;}break;
 case 3:hit|=t==mid-1||t==mid+2||(!busy&&t==n-2);shorten=t==mid-1;break;
 case 4:hit|=group_hit(t,n);break;
 case 5:hit|=t==mid||t==2||t==mid+2;up=t%mid==2?12:0;shorten=up!=0;break;
 case 6:hit|=t%2==0&&(!busy||t%4==0||t==6||t==n-2);shorten=t%4!=0;break;
 case 7:{
  // Approach the next actual chord, including section loops and song chains.
  int next=bar+1;
  if(queued>=0)next=4*(queued?queued-1:S[10]);
  else if(bar%4==3)next=S[6]?startbar():4*S[10+(chain+1)%S[9]];
  int dist=(S[CHORD+next]%7-d+10)%7-3;
  if(t==mid){hit=1;up=interval;}
  if(t==n-2){hit=1;int move=dist>0?dist-1:dist+1;up=pitch(d+move)-pitch(d);}
  if(t==mid-2&&!busy){hit=1;up=pitch(d+2)-pitch(d);}
  break;}
 }
 if(hit)emit(2,base+up,t?(shorten?.64f:.76f):.92f,2,shorten?2:0);
}
static void drum_part(int t,int alt,int busy,int echo,int turn,int sec){
 int n=count(),mid=split_beat(n),back=n==12?t==6:n==14?(t==6||t==10):(t==4||t==12);
 int kick=!t||echo,sn=0,hat=0,tom=0;
 switch(alt){
 case 1:sn=t==mid;hat=t%mid==0?9:0;break;
 case 2:kick|=t==mid-2||t==mid+2;sn=t==mid;hat=t%2==0?2:0;break;
 case 3:kick|=t==mid-1||t==mid+2;sn=back;hat=t%4==2?10:t%2==0?2:0;break;
 case 4:kick|=group_hit(t,n)&&t!=n-4;sn=n==12?t==6:n==14?(t==3||t==10):t==12;
  hat=t%2==0?2:0;if(!busy&&t==3&&!sn)emit(3,1,.30f,10,0);break;
 case 5:kick|=t==mid;sn=t==n-2;tom=t==3?7:t==mid+1?8:t==mid-2?8:0;hat=t%mid==0?9:0;break;
 case 6:kick|=(t==mid&&!back)||(t==n-2&&!back)||(t==2&&!busy);sn=back;hat=t%2==0?2:0;break;
 case 7:kick|=t==mid+1;sn=back;hat=t%2==0?4:0;break;
 }
 if(kick)emit(3,0,t?.79f:.97f,0,0);
 if(sn)emit(3,alt==1?6:1,alt==1?.58f:sec?.96f:.87f,alt==6?2:8,0);
 if(tom)emit(3,tom,t==3?.48f:.64f,5,0);
 if(turn&&sec&&alt>1)emit(3,5,.44f,3,0);
 else if(hat){
  float a=(alt==4?group_hit(t,n):t%4==0)?.44f:.25f;
  emit(3,hat,a*(busy?.86f:1.f)*(hat==4?.74f:1.f),t%4?7:2,0);
 }
}
