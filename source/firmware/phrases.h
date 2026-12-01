// Interpret the same gesture against each drummer. A phrase is a grid of
// 12/14/16 musical events extending across 1, 2 or 4 measures.
// Strides can be uneven (Oak Park) or triplet-based (Denver, Austin).
static int two_bars(void){
 return S[1]>=PL_METER?!!pair_id[bank]:bpm>=126;
}
static int phrase_bars(int p){
 int slow=two_bars();
 if(p>=0&&(p%16==11||p%16==15))return slow?4:2;
 return slow?2:1;
}
static const unsigned char pulse[PL_STYLES][16]={
 {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15},
 {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30},
 {0,2,3,6,8,10,12,14,16,18,20,21,24,26,0,0},
 {0,2,3,5,7,8,10,13,16,19,20,22,24,26,27,30},
 {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15},
 {0,1,2,3,4,5,6,7,8,9,10,11,0,0,0,0},
 {0,2,4,7,8,10,12,14,16,18,20,23,24,26,28,30},
 {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15},
 {0,2,4,6,7,10,12,13,16,18,20,22,24,26,28,30},
 {0,2,3,6,8,10,12,15,16,18,20,22,23,26,28,30},
 {0,2,4,6,8,10,12,14,16,17,20,22,24,26,0,0},
 {0,2,4,5,8,10,12,14,16,18,20,21,24,26,28,30},
 {0,1,2,3,4,5,6,7,8,9,10,11},
 {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15},
 {0,2,3,6,8,10,11,14,16,19,20,23,24,26},
 {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30}
};
// A melodic line is written in scale degrees. Negative entries leave
// openings for the rhythm player. Each style has a distinct contour.
static const signed char calls[PL_STYLES][16]={
 {4,-1,8,7,-1,4,6,-1,2,-1,-1,4,-1,2,1,-1},
 {2,2,4,-1,7,-1,6,4,2,-1,1,2,-1,4,2,-1},
 {7,6,-1,4,-1,2,4,7,-1,6,4,-1,8,6,-1,-1},
 {4,6,7,-1,2,4,-1,9,7,6,4,-1,2,1,2,-1},
 {4,-1,-1,6,-1,-1,-1,7,-1,-1,6,-1,2,-1,-1,-1},
 {7,-1,-1,4,-1,-1,2,-1,4,-1,-1,-1,-1,-1,-1,-1},
 {2,-1,4,7,-1,6,4,-1,2,1,2,-1,4,-1,1,-1},
 {9,-1,7,-1,4,6,-1,-1,2,-1,6,4,-1,7,-1,-1},
 {2,4,-1,7,6,-1,-1,2,4,-1,2,1,-1,6,4,-1},
 {4,-1,4,6,7,-1,9,7,-1,6,4,-1,6,4,2,-1},
 {2,7,-1,8,4,-1,6,-1,11,9,-1,7,-1,4,-1,-1},
 {7,6,-1,4,2,-1,4,6,7,-1,6,4,-1,2,1,-1},
 {7,-1,-1,6,-1,4,-1,-1,2,-1,4,-1},
 {4,-1,7,-1,-1,9,-1,-1,7,-1,6,-1,-1,4,-1,-1},
 {4,-1,7,-1,-1,6,-1,2,-1,8,-1,-1,4,-1},
 {4,-1,6,-1,7,-1,-1,4,-1,-1,2,-1,4,-1,-1,-1}
};
static const unsigned short breath[]={0x8490,0x8890,0x224,0xa8c8,0xaaac,0xa92,0x4884,0x9224,0x4268,0x9210,0x1124,0x8892,0x292,0x8910,0x1224,0x8220};
static int cycle_position(int p,int t){
 // Adjacent identical pinned hooks form one continuous phrase.
 int a=bar;
 while(a%4&&S[HOOK+a-1]==p+1)a--;
 return (bar-a)*count()+t;
}
static int snap_degree(int z,int chord){
 int best=z,dist=30;
 for(int k=0;k<4;k++){
  int a=chordtone(chord,k);
  while(a-z>3)a-=7;
  while(z-a>3)a+=7;
  int v=a>z?a-z:z-a;
  if(v<dist){dist=v;best=a;}
 }
 return best;
}
static Line plan(int p,int posn,int span){
 Line e={-1,0,0,0,0};
 int n=count(),idx=p<0?-1:p%16,d=S[CHORD+bar]%7,sec=bar>=4;
 if(p<0&&cut_active()&&!variation(0))return cut_lead(posn,span);
 if(urbana_theme(p))return urbana_call(p,posn%n);
 int half=span>1&&two_bars(),cell=posn%(span*n),j=-1;
 int styleClock=half&&pair_id[bank]&&(p<16||p>=32);
 for(int k=0;k<n;k++){
  int t=styleClock?pulse[bank][k]*(span/2):k*span;
  if(t==cell){j=k;break;}
 }
 if(j<0)return e;
 int phrase=posn/(span*n),reply=(bar%4>=2);
 // Four-bar sentence. In the second half, answer the opening notes,
 // then leave the last beat free for a cadence.
 int a=(j+S[ROTATE])%n;
 int z=calls[bank][a];
 if(p<0){
  if(bank==5&&!sec&&j>3+(bar%4))z=-1;
  if((bar%4)==1&&!half&&j>n/2&&j%3==0)z=-1;
  if(reply&&z>=0&&j>=n/2)z=(bank==0||bank==7||bank==10)?12-z:z-2;
  if(sec&&z>=0)z+=bank==5?3:bank==4?4:bank==2?-1:2;
 }
 // The riff banks keep their own pulse rules even as styles change.
 z=mathnote(p,j,d,z,phrase*n);
 if(z<0&&j==0&&p>=0)z=d+2;
 // Keep long phase runs breathable even when a 3-note cell is full.
 if(p>=32&&span==1&&(j==n-1||j==6||(bank==4&&j==11)))return e;
 if(z<0)return e;
 if(j&&p<16&&((breath[bank]>>j)&1)&&
    (p<0||idx==0||idx==1||idx==5||idx==12||idx==14))return e;
 if(j&&bar%4==3&&cell%count()>=n-2&&p<0)return e;
 if(p>=0){
  if(bank==1)z=3+(z+4)%7;
  if(bank==11)z=j>7?9-z:z;
  if(bank==2&&j%3==1)z+=2;
  if(bank==3&&j>7)z=10-z;
  if(bank==4||bank==5)z-=2;
  if(bank==6&&j>7)z+=2;
  if(bank==7&&j%3==0)z+=2;
  if(bank==8&&j%4==2)z+=3;
  if(bank==9&&j>7)z+=1;
  if(bank==10&&j%2)z+=4;
  if(reply&&j>n/2&&idx!=5&&idx!=12)z+=j%2?1:-1;
 }
 if(idx==0&&p<16){
  // Three-string shapes: ringing common tones under a moving upper pair.
  // Riffs has its own fingering. Euclid, Phase and Mirror keep their maths.
  static const signed char shapes[PL_STYLES][16]={
   {4,8,6,4,-1,9,6,-1,4,8,7,-1,6,4,2,-1},
   {4,6,7,9,-1,7,6,-1,4,6,4,-1,2,1,2,-1},
   {7,9,-1,6,8,-1,4,7,6,-1,9,8,6,-1,-1,-1},
   {4,7,6,-1,2,4,-1,-1,7,9,7,-1,4,-1,6,-1},
   {4,-1,7,-1,6,-1,4,-1,2,4,-1,6,-1,-1,-1,-1},
   {7,9,7,-1,4,-1,6,-1,4,-1,2,-1,-1,-1,-1,-1},
   {4,6,7,-1,9,7,-1,4,7,-1,6,4,-1,6,7,-1},
   {7,11,9,-1,7,9,-1,6,4,-1,6,7,-1,9,-1,-1},
   {6,7,6,-1,-1,4,2,-1,7,9,7,-1,6,7,-1,-1},
   {6,-1,7,9,-1,7,4,-1,6,4,2,-1,4,6,4,-1},
   {7,9,-1,11,7,-1,4,9,-1,6,7,-1,4,-1,-1,-1},
   {7,6,4,-1,7,9,7,-1,4,6,-1,7,4,-1,2,-1},
 {7,-1,6,4,-1,9,-1,7,-1,4,2,-1},
   {7,9,-1,4,7,-1,6,-1,2,-1,4,7,-1,6,-1,-1},
   {4,7,-1,9,6,-1,2,4,-1,8,7,-1,4,-1},
   {7,6,4,-1,7,-1,9,7,-1,6,4,-1,2,4,-1,-1}
  };
  int target=shapes[bank][a];if(target<0&&j)return e;
  int diff=z; // apply a bounded embellishment to the local hand shape
  unsigned r=weave(157u*lead_seed()+bar*73u+a+bank*91u+(S[EVOLVE]?lap/S[EVOLVE]:0));
  z=target<0?4:target;
  if(j&&(r%100)<S[MORPH])z+=diff%2?1:-1;
  if(reply&&j>=n/2)z+=sec?2:-1;
 }
 // Leave a window for a reply at the end of alternating sentences.
 if(p==0&&!variation(0)&&n==16&&bar%4==1&&cell%n>=(bank==11?11:12))return e;
 int local=cell%n;
 int anchor=n==12?local%3==0:n==14?(local==0||local==6||local==10):local%4==0;
 // Transform the actual line after all riff/Euclid/phase/mirror rules,
 // including the first key's custom fingering. Never overwrite a user note.
 int lead=variation(0);
 if(lead==1&&j&&!anchor)return e;
 if(lead==2)z+=2;
 if(lead==3)z-=4;
 if(lead==4)z=2*(d+3)-z;
 if(lead==5&&j&&!anchor)z=7;
 if(!j||anchor||(j&&bar%4==3&&j>=n-3))z=snap_degree(z,S[CHORD+bar]);
 if(!lead&&p<0&&bank==0&&j==0)z=d+2;
 if(p<0&&bank==5&&lap%32>=16&&z<7)z+=7;
 while(z<0)z+=7;
 if((bank==1||bank==11||bank==2||bank==9)&&z<4)z+=7;
 int note=pitch(z);
 while(note<48)note+=12;
 while(note>(lead==3?64:bank==3||bank==4?75:78))note-=12;
 e.note=note;
 e.strength=(anchor?.86f:j%2?.68f:.76f)*(sec?1.f:.96f);
 e.wait=anchor?1:bank==3?2:bank==5?11:6;
 // In the cascade and the trill, place real triplets at 0, 4/3, 8/3.
 // The engine schedules fractional onsets without changing the beat grid.
 if((idx==1||idx==5)&&p<16&&(bank==0||bank==7)&&span==1&&j<4){
  // The next downbeat starts the next group. Leave slot 3 silent.
  if(j==3){e.strength=0;return e;}
  e.wait=1+(5000*j)/bpm;
 }
 int hammer=idx==0||idx==5||((bank==0||bank==2||bank==3||bank==10)&&j%3);
 e.kind=idx==2&&j?8:hammer&&j?(j%3==2?8:1):
  ((bank==3||bank==1||bank==11)&&!anchor&&j%3==1?2:
   ((bank==4||bank==5||idx==3)&&anchor?6:0));
 if(lead==7){e.kind=j%2?8:1;e.strength*=.96f;}
 e.extra=lead==6?(anchor||j%4==2):idx==4&&anchor;
 if(lead==5&&!local)e.extra=2;
 if(idx==3||idx==11||idx==15)e.strength*=.89f;
 if(p<0&&((bank==1&&sec)||(bank==11&&anchor&&sec)))e.extra=1;
 return e;
}
// Articulate the generated line only. Never alter the user's notes or
// feed thinning back into the drummer's look-ahead. Times are sample frames
// before the small random finger delay, including fractional triplet offsets.
static void phrase_touch(Line *e,Touch *h){
 if(e->note<0)return;
 if(!e->strength){e->note=-1;return;}
 unsigned now=cursor+(unsigned)e->wait*rate/1000u;
 if(h->count){
  unsigned gap=now-h->recent[0];
  // In Logan Square three adjacent sixteenths span 273 ms at
  // 110 BPM. Keep the lead breathing as it did at 124 BPM. This guard
  // applies to a generated pad or hook only. Live and recorded notes
  // never pass through this function.
  unsigned three=(bank==13&&S[1]>=PL_METER&&(pad>=0||S[HOOK+bar]))?288u:255u;
  if((h->prior==e->note&&gap<175u*rate/1000u)||
     (h->count>=2&&now-h->recent[1]<three*rate/1000u)||
     (h->count>=3&&now-h->recent[2]<395u*rate/1000u)){
   e->note=-1;return;
  }
  if(gap<95u*rate/1000u){
   int late=96-(int)(gap*1000u/rate);
   if(late>32){e->note=-1;return;}
   e->wait+=late;now=cursor+(unsigned)e->wait*rate/1000u;
   e->strength*=.87f;
   if(!e->kind)e->kind=1;
  }
 }
 h->recent[2]=h->recent[1];h->recent[1]=h->recent[0];h->recent[0]=now;
 if(h->count<3)h->count++;
 h->prior=e->note;
}
static void pick(Line e,Fingering finger){
 if(e.note<0)return;
 // Finger pressure tapers across a short run, and a pulled note
 // is usually quieter than the attack that sets it up. Automatic lines
 // only. Never re-accent recorded or manually triggered notes.
 if(finger.string_no){
  // A string crossing gets a pick. Slur only into an unaccented note
  // reachable from the same vibrating string, including an open pull-off.
  e.kind=0;
  if(step%(bank==12?4:6))for(int i=0;i<VOICES;i++)if(urbana_link(v+i,finger,e.note,neck_epoch)){
   e.kind=e.note>v[i].note?1:8;
   break;
  }
 }
 if(finger.string_no?step%(bank==12?4:6)==0:(step&3)==0)e.strength*=1.06f;
 else if(step&1)e.strength*=.915f;
 if(e.kind==8)e.strength*=.88f;
 if(picking.count>=2){
  unsigned gap=picking.recent[0]-picking.recent[1];
  if(gap<(unsigned)rate/4&&e.kind==1)e.strength*=.91f;
  if(gap>(unsigned)rate/3&&e.kind==1){e.kind=0;e.strength*=1.045f;}
 }
 if(step%4==3)e.strength*=.91f;
 // Phrase-level weight shifts independently of the recorded take.
 if(!variation(0)){
  if(step<4&&bar%4==2)e.strength*=1.075f;
  if(step>=8&&bar%4==3)e.strength*=.87f;
  if(step&&step%4==2&&bank==0&&bpm<=115)e.wait+=3;
  if(e.kind==8&&bank==11&&step%4==2)e.kind=2;
 }
 if(bpm<119&&step%4==2)e.wait+=4;
 auto_line=1;
 emit_finger(0,e.note,e.strength,e.wait,e.kind,finger);
 if(e.extra==2)emit(0,pitch(0)==e.note?pitch(-7):pitch(0),e.strength*.55f,e.wait+8,4);
 else if(e.extra)emit(0,e.note<=65?e.note+12:e.note-12,e.strength*.52f,e.wait+9,4);
 auto_line=0;
}

// Dice compares notes on the current harmony, not just seed numbers.
// The compare is bounded and does not render audio or consume random takes.
// An absolute seed edit still selects the requested number exactly.
static void reroll(int choice){
 int p=pending>=0?pending:pad>=0?pad:S[HOOK+bar]-1;
 int span=phrase_bars(p),size=count(),prev=S[SEED];
 // Test the current bar only. The next bar can have a different chord,
 // so scoring it here can incorrectly accept an unchanged melody.
 int notes[16],phase=pad>=0&&pending<0?pstep/size*size:
  pending>=0?0:p>=0?cycle_position(p,0):bar*size;
 for(int i=0;i<size;i++)notes[i]=plan(p,phase+i,span).note;
 savepoint(-1);
 if(!S[MORPH])S[MORPH]=25;
 if(choice==prev)choice=(choice+73)&255;
 for(int j=0;j<24;j++){
  int v=(choice+j*73)&255;
  if(v==prev)continue;
  S[SEED]=v;
  for(int k=0;k<size;k++)if(notes[k]!=plan(p,phase+k,span).note){rev++;return;}
 }
 S[SEED]=choice;rev++;
}
