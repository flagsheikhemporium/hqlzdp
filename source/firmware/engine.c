/* Porchlight. FM-1 hybrid sample and waveguide engine.
   SPDX-License-Identifier: MIT */
#include "engine.h"
#include "bank.h"
// The hardware plays ADPCM directly from flash. No allocation on note-on.
#define VOICES 18
static unsigned char takes_pl[12],pluck_pl[2][16];
static int next_cut=-1,next_style=-1,released=-1,phrase_span,brk_active,attacks[8],cycles[12];
// Short cabinet and early diffusion delays. Reset with pl_init like the room.
static float allpass[2][3][512],cab1[2],cab2[2],lowmid[2],late_lp[2];
static float ampLow[2],ampHigh[2],body[2],detector,lowbass;
static int phrase_bars(int p);
static void select_style(int i);
static void reroll(int choice);
// The player's clock and humanisation stream are local to each instrument.
typedef struct { unsigned recent[3];int count,prior; } Touch;
static Touch picking,guide;
static unsigned human[8];
static int local_line,auto_strum,brush_count,brush_note,brush_lag;
static unsigned brush_time[2];
static float feel(int ch){
 unsigned x=human[ch]=human[ch]*1664525u+1013904223u;
 return (float)(x>>16)*(1.f/65536.f);
}
// Independent contact history for the sequencer and the player's fingers.
typedef struct {unsigned when; int note,take,run,dir;} Hand;
static Hand hands[2];
static unsigned neck_epoch;
static int auto_line;
static void perform_reset(void){
 neck_epoch++;hands[0].note=hands[1].note=-1;
 auto_strum=brush_count=picking.count=guide.count=0;
 for(int j=0;j<8;j++)human[j]=778u+7919u*j;
 for(int j=0;j<8;j++)attacks[j]=0;
 for(int j=0;j<12;j++)cycles[j]=0;
 for(int j=0;j<12;j++)takes_pl[j]=0;
 for(int j=0;j<16;j++)pluck_pl[0][j]=pluck_pl[1][j]=0;
 released=-1;brk_active=0;
}
// Optional per-voice position. String 6 is the lowest, 0 selects legacy routing.
typedef struct { unsigned char string_no,fret; } Fingering;
typedef struct Voice { int id,ch,delay,note,manual;
 float *wave;struct Voice *link;
 unsigned serial,origin,epoch;int line,legato;unsigned char arranged;Fingering finger;
 unsigned tap_index;float frac_delay,period,bridge,loss,excite,ramp,head,advance,share;
 float q1,q2,split,recent_out;
 const unsigned char *stream; const Forecast *forecast;
 int a,b; unsigned decoded,limit,age; float pos,speed,gain,damp,tone,lp,attack,env,bend,goal,vib; } Voice;
static Voice v[VOICES];
static float residue[8];
static int relief,urgent_pl;
static int rate,bank,bpm,step,bar,active,pad,pstep,repeat,pending,autoend,shift,muted;
static int lev[8],meters[8],last[8],recording,has_take;
static float mix[8],clock_s,cur[2],bus[2],hip[2],ring[2][16384],early[2][4096];
static unsigned cursor,seed;
// Quarter notes per minute. Bank changes within a city share the clock.
// The non-zero entries index the paired grooves and the original two-bar
// pad grids. In v9 the written phrase length never depends on the dial.
static const unsigned char tempos[]={94,113,107,108,113,78,76,101,113,92,85,93,88,110,101,94};
static const unsigned char pair_id[]={0,1,2,3,0,0,4,0,5,6,7,8,0,0,9,10};
static const int tonic[]={50,52,45,55,50,48,52,55,50,45,48,52,50,50,48,52};
static const int lengths[]={16,16,14,16,16,12,16,16,16,16,14,16,12,16,14,16};
static const int seq[PL_STYLES][8]={
 {3,0,4,5,3,0,5,4},{0,4,5,3,0,4,3,3},{5,3,0,4,5,1,3,4},
 {0,3,1,4,5,3,0,4},{5,2,3,1,3,0,4,5},{14,10,12,4,3,5,0,4},
 {0,5,3,4,3,4,0,5},{10,7,8,11,5,14,10,11},{5,3,1,3,0,4,5,3},
 {1,3,0,5,3,0,4,1},{7,8,10,12,3,1,0,4},{5,0,3,4,0,3,5,4},
 {0,5,3,4,3,0,5,4},{3,0,5,4,0,4,3,3},{0,1,3,5,3,1,0,4},{0,4,3,0,5,3,0,4}};
typedef struct {unsigned short kick,snare,bass,guitar;unsigned char lead,drive,tone,mute,space,power;} Style;
static const Style styles[]={
 {0,0,0,0,0,11,68,0,54,0},{0,0,0,0,0,48,56,31,23,1},{0,0,0,0,0,42,68,0,31,0},
 {0x4949,0x1090,0x6949,0x5b6d,9,58,70,15,16,1},
 {0x0401,0x0100,0x1411,0x1491,11,65,41,14,47,1},
 {0x081,0x040,0x041,0x555,6,27,55,0,76,0},
 {0x4141,0x1010,0x5555,0x5555,12,37,74,22,24,1},
 {0x0201,0x1010,0x1241,0x5295,3,17,60,0,84,0},
 {0x1841,0x1010,0x5949,0x4991,10,58,49,34,44,1},
 {0x2181,0x0810,0x69a5,0x5225,14,37,66,9,36,0},
 {0x0411,0x1080,0x1489,0x1295,13,8,83,0,68,0},
 {0x4541,0x1010,0x55d5,0x555d,15,63,54,32,26,1},
 {1,16,17,0x555,0,2,55,0,29,0},
 {0x941,0x1010,0x2941,0x4995,0,25,68,6,36,0},
 {0x489,0x1020,0x1489,0x1549,0,16,76,3,24,0},
 {0x4141,0x1010,0x5555,0x5555,0,51,63,24,20,1}
};
static const int scale[]={0,2,4,5,7,9,11};
static int lim(int x,int a,int b){return x<a?a:x>b?b:x;}
static float absf1(float x){return x<0?-x:x;}
static float sat(float x){return x/(1.f+absf1(x));}
static float rand1(void){seed=seed*1664525u+1013904223u;return (float)(seed>>16)*(1.f/65536.f);}
static int new_urbana(void){return bank==0&&song_pl[1]>=PL_URBANA_12;}
static int count(void){return new_urbana()?12:lengths[bank];}
static int key_root(void){return new_urbana()?48:tonic[bank];}
static int pitch(int d){return key_root()+shift+scale[(d+28)%7]+12*((d+28)/7-4);}
static float ratio(int n){
 float f=1;while(n>0){f*=1.059463094f;n--;}while(n<0){f*=0.943874313f;n++;}return f;
}

unsigned char song_pl[SIZE_PL],import_pl[SIZE_PL];
#define S song_pl
#define HIST 12
static unsigned char history[HIST][SIZE_PL];
static int head,depth,redo,rev,chain,queued,fill,lap,punch,playingBar,playingCh,recorded;
static int group,groupTime,time_s;
static float phase_pl[8],lfo_depth[8],fx_lp[8],colour[8],crunch[8];
static int solo,next_pattern[8];
static int cancel_patterns(void){
 int found=0;
 for(int i=0;i<8;i++){found|=next_pattern[i]>=0;next_pattern[i]=-1;}
 return found;
}
static void default_timbre(void){
 S[1]=5;
 for(int j=BASE_PL;j<SIZE_PL;j++)S[j]=0;
 for(int j=0;j<8;j++)S[RATE_PL+j]=35;
}
static int pos(int b,int ch,int t){return 128+((b*8+ch)*16+t)*2;}
static int startbar(void){return (S[6]?S[6]-1:S[10])*4;}
static int section(void){return bar>=4?8:0;}
static void copybytes(unsigned char *dst,const unsigned char *src,int n){
 for(int j=0;j<n;j++)dst[j]=src[j];
}
static void savepoint(int id){
 if(id>=0&&group==id&&(unsigned)(time_s-groupTime)<(unsigned)(rate/3)){
  groupTime=time_s;return;
 }
 copybytes(history[head],S,SIZE_PL);head=(head+1)%HIST;
 if(depth<HIST-1)depth++;
 redo=0;group=id;groupTime=time_s;
}
static void loadmix(void){
 muted=S[MUTES+(bar>=4)];
 for(int j=0;j<8;j++)lev[j]=S[LEVEL+section()+j];
}
static void refresh(void){
 bank=S[2];bpm=S[3];shift=S[4]-5;repeat=S[5];loadmix();
 rev=(rev+1)&0x7fffffff;
}
static int bound(int i,int a){
 if(i>=BASE_PL)return lim(a,0,100);
 if(i==2)return lim(a,0,PL_STYLES-1);
 if(i==3)return lim(a,55,205);
 if(i==4)return lim(a,0,11);
 if(i==6||i==8)return lim(a,0,2);
 if(i==9)return lim(a,1,8);
 if(i==5)return lim(a,0,2);
 if(i==7||(i>=10&&i<18)||i==SPAN)return !!a;
 if(i==SEED)return a&255;
 if(i==GROUP)return a&3;
 if(i==EVOLVE)return lim(a,0,8);
 if(i==ROTATE)return a&15;
 if(i==ART)return lim(a,0,5);
 if(i==25||i==26)return a&255;
 if(i>=CHORD&&i<LEVEL)return lim(a,0,27);
 if(i>=VAR&&i<DENS)return a&7;
 if(i>=ORIGIN&&i<HOOK)return lim(a,0,7);
 if(i>=HOOK)return lim(a,0,64);
 return lim(a,0,100);
}
// v8 keeps all 2,224 bytes in place. The low three ORIGIN bits are
// the recorded chord. The two spare nibbles hold an unsigned seed offset.
static int offset_at(const unsigned char *p,int ch){
 return (p[ORIGIN+ch]>>3)|((p[ORIGIN+8+ch]>>3)<<4);
}
int pl_variant(int ch){
 if(ch<0||ch>7||S[1]<PL_LANES)return S[SEED];
 return (S[SEED]+offset_at(S,ch))&255;
}
// The band listens to the ensemble cue even during a lead-only edit.
static int lead_seed(void){return local_line?pl_variant(0):S[SEED];}
static int varied(const unsigned char *p){
 if(p[SEED]!=17)return 1;
 for(int i=0;i<8;i++)if(offset_at(p,i))return 1;
 return 0;
}
static void reset_lanes(void){
 for(int i=ORIGIN;i<HOOK;i++)S[i]&=7;
}
static void set_variant(int ch,int seed_value){
 if(ch < -1||ch>7)return;
 savepoint(300+ch);
 if(ch<0){
  reset_lanes();S[SEED]=seed_value&255;
 }else{
  unsigned delta=(seed_value-S[SEED])&255;
  int i=ORIGIN+ch;
  S[i]=(S[i]&7)|((delta&15)<<3);
  S[i+8]=(S[i+8]&7)|((delta>>4)<<3);
 }
 if(S[1]<PL_METER)S[1]=varied(S)?PL_LANES:PL_SCORED;
 rev++;
}
int pl_valid(const unsigned char *p){
 if(p[1]>PL_METER||(p[1]==PL_LANES&&!varied(p)))return 0;
 if(p[1]<PL_SCORED&&p[2]>=12)return 0;
 if(p[1]>=PL_SCORED){
  if(p[0]!=80)return 0;
 }else if(p[1]==PL_URBANA_12){
  if(p[0]!=80||p[2])return 0;
 }else if(p[0]!=80||(p[1]!=3&&p[1]!=4&&p[1]!=5)||(p[1]==3&&p[5]>1))return 0;
 for(int j=2;j<128;j++){
  if(p[1]>=PL_LANES&&j>=ORIGIN&&j<HOOK){if(p[j]&128)return 0;}
  else if(bound(j,p[j])!=p[j])return 0;
 }
 if(p[1]>=5)for(int j=BASE_PL;j<SIZE_PL;j++)if(p[j]>100)return 0;
 for(int i=128;i<BASE_PL;i+=2){
  int v=p[i];
  if(v>1 && ((i-128)/32%8==3?v<129:(v<24||v>100)))return 0;
  if((p[i+1]&7)>5)return 0;
 }
 return 1;
}
// Style defaults. A user-set level survives browsing. Both sections have
// separate levels, so entering a chorus changes the band, not just its notes.
static const unsigned char mixes[PL_STYLES][8]={
 {73,72,77,75,43,34,39,31},{70,74,81,85,34,29,30,25},
 {67,72,78,80,36,38,35,24},{70,70,79,83,34,32,27,25},
 {73,64,79,77,38,32,32,39},{71,67,73,70,42,36,37,43},
 {72,74,79,82,37,33,33,28},{73,68,77,74,40,35,36,35},
 {70,74,80,80,42,38,31,33},{73,69,81,80,36,34,36,28},
 {72,68,76,74,48,38,39,36},{70,73,81,83,38,30,33,31},
 {78,77,65,54,0,0,0,0},{75,72,78,77,0,0,0,0},
 {72,71,77,77,0,0,0,0},{72,73,83,82,0,0,0,0}
};
static int default_level(int x,int j){
 static const signed char delta[]={1,4,1,3,2,-3,-2,4};
 return mixes[x][j%8]+(j>=8?delta[j%8]:0);
}
static int starting_level(int x,int j,int open){
 // A quartet at power-on. A deliberate level edit still travels with
 // the player, and the other styles recover their own auxiliary mix.
 return (open||x>=12)&&j%8>=4?0:default_level(x,j);
}
static int brass_level(int x,int g,int chorus){
 if(x==0&&g==1)return chorus?50:45;
 if(x==3&&g==3)return chorus?54:48;
 return 0;
}
static int old_default(int j){
 if(S[1]>=PL_SCORED&&j%8==4)return brass_level(S[2],S[GROUP],j>=8);
 return starting_level(S[2],j,S[1]>=PL_URBANA_12);
}
static void preset(int x){
 if(S[1]>=PL_LANES){reset_lanes();S[SEED]=17;}
 int open=!x;
 // Never hide a recorded attack when entering Urbana from a longer grid.
 if(open&&S[0]&&has_take)
  for(int i=0;i<64&&open;i++)for(int t=12;t<16;t++)
   if(S[128+32*i+2*t]>1){open=0;break;}
 for(int j=0;j<16;j++)
  if(!S[0]||S[LEVEL+j]==old_default(j))
   S[LEVEL+j]=starting_level(x,j,x||open);
 if(!S[0]||(!has_take&&S[SPAN]==(S[1]>=PL_URBANA_12&&(!S[2]||S[2]==12))))S[SPAN]=open||x==12;
 // A take which needs the long Urbana grid remains v5.
 S[1]=(x||open)?PL_METER:5;
 S[GROUP]=0;next_cut=-1;
 S[2]=x;S[3]=open?70:tempos[x];S[4]=5;
 const Style *style=styles+x;
 S[DRIVE]=style->drive;S[TONE]=style->tone;S[PALM]=style->mute;S[SPACE]=style->space;
 static const unsigned char open_seq[]={3,0,3,4,5,4,3,0};
 for(int i=0;i<8;i++)S[CHORD+i]=open?open_seq[i]:seq[x][i];
 if(open){S[DRIVE]=5;S[TONE]=74;S[SPACE]=38;}
}
static void factory(int x){
 static const int pans[]={30,72,50,50,64,39,28,57};
 for(int i=0;i<SIZE_PL;i++)S[i]=0;
 default_timbre();preset(x);S[0]=80;S[5]=1;S[7]=1;S[8]=1;S[9]=2;S[11]=1;S[MORPH]=16;S[SEED]=17;
 for(int i=0;i<16;i++){S[DENS+i]=100;S[PAN+i]=pans[i%8];}
}
static int chordtone(int code,int idx){
 int d=code%7;
 if(idx==1&&code/7==3)return d+3;
 if(idx==3&&code/7==1)return d+6;
 if(idx==3&&code/7==2)return d+8;
 return d+idx*2+(idx==3);
}
static int degreeof(int note){
 int x=note-key_root()+48;
 int d=(x/12-4)*7;
 for(int i=6;i>0;i--)if(x%12>=scale[i])return d+i;
 return d;
}
int pl_smart(int note,int b){
 int degree=degreeof(note);
 return S[7]?pitch(degree)-shift:note;
}
static int pass(int ch){
 int x=S[DENS+section()+ch];
 return x>0&&(x==100||!step||(step*37+bar*17+ch*53)%100<x);
}
static int variation(int ch){return S[VAR+section()+ch];}
#include "voices.h"
static void clear_voices(void){for(int i=0;i<VOICES;i++)v[i].gain=0;for(int i=0;i<8;i++)residue[i]=0;}
static void start(void){
 for(int i=0;i<8;i++)phase_pl[i]=0;
 perform_reset();lap=chain=0;bar=startbar();step=-1;clock_s=0;active=1;autoend=0;queued=-1;loadmix();
}
static void stop(void){
 cancel_patterns();next_cut=next_style=released=-1;brk_active=0;recording=active=autoend=fill=0;step=pad=pending=queued=-1;bar=startbar();chain=pstep=0;loadmix();
 for(int i=0;i<VOICES;i++){
  if(v[i].delay>0)v[i].gain=0;
  if(v[i].ch!=3)fade(&v[i],v[i].ch==2?.99938f:.999835f);
 }
}
// Called in the audio interrupt only. The guard never changes a pattern,
// note, saved patch, timing or pitch. Release the weakest old sustain only
// if the platform signals a block past 90% of the audio deadline.
void pl_relief(int urgent){
 relief=rate/2;
 if(urgent){
  urgent_pl=rate/2;
  Voice *quiet=0;float low=999;
  for(int j=0;j<VOICES;j++){
   Voice *w=v+j;
   if(!w->period||w->gain<.0008f||w->age<(unsigned)rate/9||w->damp<.99f)continue;
   float level=(w->manual?1.65f:1.f)*w->gain/(1.f+.00012f*w->age);
   if(level<low){low=level;quiet=w;}
  }
  if(quiet)fade(quiet,.954f);
 }
}
void pl_init(int sr){
 relief=urgent_pl=solo=0;
 for(int j=0;j<8;j++)phase_pl[j]=lfo_depth[j]=fx_lp[j]=colour[j]=crunch[j]=0;
 rate=sr;perform_reset();detector=lowbass=0;seed=778;cursor=depth=redo=head=rev=has_take=time_s=0;group=-1;
 factory(0);refresh();stop();
 for(int j=0;j<8;j++){
  // Keep the original startup ramp when a non-Urbana slot loads before the first block.
  // Silent aux tracks cannot emit a note at zero level.
  mix[j]=default_level(0,j)*.01f;last[j]=-1;meters[j]=0;}
 for(int i=0;i<2;i++){cur[i]=hip[i]=bus[i]=body[i]=ampHigh[i]=ampLow[i]=0;for(int j=0;j<16384;j++)ring[i][j]=0;for(int j=0;j<4096;j++)early[i][j]=0;}
 for(int c=0;c<2;c++){
  cab1[c]=cab2[c]=lowmid[c]=late_lp[c]=0;
  for(int d=0;d<3;d++)for(int i=0;i<512;i++)allpass[c][d][i]=0;
 }
 clear_voices();
}
static void recount(void){
 has_take=0;for(int j=128;j<BASE_PL;j+=2)if(S[j]>1){has_take=1;break;}
}
static float duration(int t){return (15.f*rate/bpm)*(1.f+((t&1)?-.003f:.003f)*S[SWING]);}
static void change(int i,int val){
 if(i<2||(i>=128&&i<BASE_PL)||i>=SIZE_PL)return;
 if(i>=VAR&&i<VAR+16)next_pattern[(i-VAR)&7]=-1;
 if(i==SEED&&S[1]>=PL_SCORED){set_variant(-1,val);return;}
 if(i>=ORIGIN&&i<HOOK)return;
 int a=bound(i,val);
 if(S[i]==a)return;
 if(i==5){if(a==2&&(pending>=0||pad>=0))released=pending>=0?pending:pad;else released=-1;}
 savepoint(i);
 if(i==GROUP&&S[1]>=PL_SCORED)for(int j=4;j<16;j+=8)
  if(S[LEVEL+j]==old_default(j))S[LEVEL+j]=brass_level(bank,a,j>=8);
 S[i]=a;
 if(!active)bar=startbar();
 if(chain>=S[9])chain=0;
 refresh();
}
static void playnote(int ch,int note,int art,float amp){
 if(ch==3){for(int j=0;j<7;j++)if(note&(1<<j))emit(3,j,amp*(j<2?1.f:.57f),0,3);return;}
 int n=ch==5?lim(108+note-60,70,145):lim(note+shift,23,109);
 static const int kinds[]={3,1,2,5,6,3};
 emit(ch,n,amp,0,kinds[lim(art,0,5)]);
 if(ch<2&&art==5){emit(ch,n+7,amp*.7f,5,4);emit(ch,n+12,amp*.56f,10,4);}
}
static void capture(int ch,int n,int vel,int art){
 if(!recorded){savepoint(-1);recorded=1;playingCh=ch;playingBar=bar;}
 if(ch!=playingCh||bar/4!=playingBar/4){recording=0;return;}
 int t=step<0?0:(step+(clock_s<duration(step)*.5f));
 int b=bar;if(t==count()){t=0;b=(bar/4)*4+((bar+1)%4);}
 int mask=S[SPAN]?1<<(b%4):15;
 int idx=ORIGIN+section()+ch;
 if(!punch)S[idx]=(S[idx]&~7)|(S[SPAN]?0:S[CHORD+bar]%7+1);
 for(int j=0;j<4;j++)if(mask&(1<<j)){
  int at=pos((bar/4)*4+j,ch,0);
  if(!(punch&(1<<j)))for(int k=0;k<(S[1]>=PL_SCORED?count():16);k++){S[at+2*k]=1;S[at+2*k+1]=0;}
  punch|=1<<j;
  at+=2*t;
  S[at]=(ch==3&&S[at]>128)?S[at]|n:n;
  S[at+1]=(S[SPAN]?0:128)|(lim((vel+4)/8,1,15)<<3)|art;
 }
 has_take=1;rev++;
}
static void recall(int dir){
 if((dir<0&&!depth)||(dir>0&&!redo))return;
 int i=dir<0?(head+HIST-1)%HIST:head;
 for(int j=0;j<SIZE_PL;j++){unsigned char v=S[j];S[j]=history[i][j];history[i][j]=v;}
 if(dir<0){depth--;redo++;head=i;}else{depth++;redo--;head=(head+1)%HIST;}
 recording=0;group=-1;queued=next_cut=next_style=-1;
 if(!active||chain>=S[9]){bar=startbar();chain=0;}
 if(repeat!=S[5]&&S[5]==2)released=pending>=0?pending:pad;
 refresh();recount();
 if(active&&step>=count())step=count()-1;
}
// Score scale-degree chords against a recorded melody. Prefer a third or
// root on a strong beat. Keep the original harmonic rhythm on empty bars.
static void fit_part(int sec,int ch){
 int first=sec*4,old=-1,origin=(S[ORIGIN+sec*8+ch]&7)-1;
 if(ch==3||ch==5)return;
 int any=0;
 for(int m=0;m<4;m++){
  int b=first+m,scores[6]={0},played=0;
  for(int t=0;t<count();t++){
   int a=pos(b,ch,t),n=S[a];
   if(n<24)continue;
   int deg=degreeof(n),strong=count()==14?(t==0||t==6||t==10):count()==12?t%3==0:t%4==0;
   int weight=strong?4:t%2?1:2;
   static const int consonance[]={5,1,5,-2,4,0,1};
   for(int d=0;d<6;d++)scores[d]+=weight*consonance[(deg-d+42)%7];
   played++;
  }
  if(!played)continue;
  if(!any){savepoint(-1);any=1;}
  int best=-10000,pick=0;
  for(int k=0;k<6;k++){
   int score=scores[k]-(k==old?played+5:0)+(k==S[CHORD+b]%7?2:0);
   if(m==0&&(k==0||k==5))score+=3;
   if(m==3&&(k==4||k==0))score+=4;
   if(score>best){best=score;pick=k;}
  }
  S[CHORD+b]=pick+(bank==1||bank==3||bank==11?0:7);
  old=pick;
 }
 // Fitting must preserve the exact recorded pitches in all four bars.
 if(any){
  if(origin>=0)for(int j=0;j<4;j++)for(int t=0;t<16;t++)S[pos(first+j,ch,t)+1]&=127;
  S[ORIGIN+sec*8+ch]&=~7;rev++;
 }
}
// Upper keys write only the accompaniment patterns, as one undo step.
// The singer's line, user events, mixer and the opposite section survive.
static const unsigned char backing[11][3]={
 {0,0,0},{1,1,1},{2,2,1},{1,2,2},{3,3,3},{4,4,4},
 {5,5,2},{6,6,6},{4,1,5},{2,7,7},{7,3,5}
};
int pl_combo(int part){
 unsigned char *partvars=S+VAR+8*!!part+1;
 for(int i=0;i<11;i++)if(partvars[0]==backing[i][0]&&partvars[1]==backing[i][1]&&partvars[2]==backing[i][2])return i;
 return -1;
}
// One transaction for the next downbeat, in the section actually played.
static void commit_patterns(void){
 int saved=0;
 for(int ch=0;ch<8;ch++)if(next_pattern[ch]>=0){
  if(next_pattern[ch]!=variation(ch)){
   if(!saved){savepoint(-1);rev++;saved=1;}
   S[VAR+section()+ch]=next_pattern[ch];
  }
  next_pattern[ch]=-1;
 }
}
void pl_command(int op,int a,int b){
 switch(op){
 case PL_VARIANT:
  if(S[1]>=PL_SCORED)set_variant(a,pl_variant(a)+b);
  else change(SEED,S[SEED]+b);
  break;
 case PL_CUT:{
  if(recording)break;
  int g=((next_cut<0?S[GROUP]:next_cut)+a+4)&3;
  if(active&&S[1]>=PL_SCORED)next_cut=g==S[GROUP]?-1:g;
  else change(GROUP,g);
  break;}
 case PL_SET:
  if(a==GROUP)next_cut=-1;
  if(a!=2){change(a,b);break;}
  a=b;b=0;
  // fall through
 case PL_BANK:
  if(!recording){
   a=b?((next_style>=0?next_style:bank)+a)&15:lim(a,0,PL_STYLES-1);
   if(active)next_style=a==bank?-1:a;
   else if(a!=bank)select_style(a);
  }
  break;
 case PL_TEMPO:change(3,a);break;
 case PL_RUN:if(a){if(!active)start();autoend=0;}else stop();break;
 case PL_PAD:if(a<0){pending=pad=-1;if(autoend&&!repeat)stop();else autoend=0;break;}
  if(!active){start();autoend=1;}pending=lim(a,0,63);released=-1;break;
 case PL_PAD_UP:
  if(repeat==2&&((pending>=0?pending:pad)==a))released=a;
  break;
 case PL_REPEAT:change(5,a);break;
 case PL_NOTE:{
  int ch=(b>>8)&7,vol=lim(b&255,1,127),n=lim(a,24,100);
  if(ch==3)n=128|(1<<((a+17)%7));else if(ch!=5)n=pl_smart(n,bank);
  if(recording)capture(ch,n,vol,S[ART]);
  playnote(ch,n,S[ART],vol*.0088f);break;
 }
 case PL_REC:
  if(!a){recording=0;break;}
  cancel_patterns();next_cut=next_style=-1;recorded=punch=0;recording=1;pad=pending=-1;
  if(!active)start();
  autoend=0;break;
 case PL_RELEASE:for(int i=0;i<VOICES;i++)if(v[i].manual&&v[i].note==pl_smart(a,bank)+shift)fade(v+i,v[i].ch<2?.99946f:.99974f);break;
 case PL_LEVEL:change(LEVEL+section()+lim(a,0,7),b);break;
 case PL_SHIFT:change(4,a+5);break;
 case PL_MUTE:change(MUTES+(bar>=4),a);break;
 case PL_SECTION:
  a=lim(a,0,2);
  if(active){queued=a;autoend=0;}else{change(6,a);bar=startbar();loadmix();}break;
 case PL_STEP:{
  if(a<0||a>=1024)break;
  int n=b&255,tag=(b>>8)&255,ch=a/16%8;
  if((n>1&&(ch==3?n<129:n<24||n>100))||(tag&7)>5)break;
  savepoint(-1);S[128+2*a]=n;S[129+2*a]=tag;rev++;recount();
  if(!active&&n>1)playnote(ch,n,tag&7,((tag>>3)&15)*.068f);
  break;}
 case PL_COMBO:{
  if(recording||a<0||a>=11||b<0||b>2)break;
  int part=b?b-1:bar>=4;
  for(int i=1;i<=3;i++)next_pattern[i]=-1;
  if(pl_combo(part)!=a){savepoint(-1);copybytes(S+VAR+8*part+1,backing[a],3);rev++;}
  if(!b&&!active)start();
  break;}
 case PL_SWAP:
  if(!recording&&a>=0&&a<8&&b>=0&&b<8){
   next_pattern[a]=-1;
   if(variation(a)!=b){savepoint(-1);S[VAR+section()+a]=b;rev++;}
  }
  break;
 case PL_CYCLE:
  if(!recording&&a>=0&&a<8){
   int from=next_pattern[a]>=0?next_pattern[a]:variation(a);
   int to=(from+(b<0?7:1))&7;
   next_pattern[a]=(to==variation(a))?-1:to;
   if(!active){commit_patterns();start();}
  }
  break;
 case PL_SOLO:{
  // Fade channels that are already sounding. Silence idle channels before
  // the very first sample, including a stick click on the same downbeat.
  int audible=0;
  for(int i=0;i<VOICES;i++)if(v[i].gain>.00079f&&v[i].age)audible|=1<<v[i].ch;
  solo=lim(a,0,255);
  for(int j=0;j<8;j++)if(!(audible&(1<<j)))
   mix[j]=((muted>>j)&1||(solo&&!(solo&(1<<j))))?0.f:lev[j]*.01f;
  break;}
 case PL_DICE:if(S[1]==PL_LANES||(S[1]==PL_METER&&varied(S)))set_variant(-1,a);else reroll(a&255);break;
 case PL_VARY:
  a=lim(a,0,15);next_pattern[a&7]=-1;savepoint(-1);
  S[VAR+a]=(S[VAR+a]+1+(int)(rand1()*7))%8;rev++;break;
 case PL_UNDO:if(cancel_patterns())break;recall(a<0?-1:1);break;
 case PL_FILL:fill=1;break;
 case PL_CHORD:
  a=lim(a,0,27);
  for(int j=0;j<(a/7==1||a/7==2?4:3);j++)emit(1,pitch(chordtone(a,j)),.72f,9*j,3);
  emit(2,pitch(a%7)-12,.7f,0,3);break;
 case PL_NEW:hands[0].note=hands[1].note=-1;solo=0;savepoint(-1);factory(lim(a,0,PL_STYLES-1));stop();refresh();recount();break;
 case PL_COPY:{
  int from=lim(a,0,7),to=lim(b,0,7);savepoint(-1);
  copybytes(S+pos(to,0,0),S+pos(from,0,0),256);
  S[CHORD+to]=S[CHORD+from];S[HOOK+to]=S[HOOK+from];
  if(from/4!=to/4)for(int c=0;c<8;c++)S[ORIGIN+to/4*8+c]=(S[ORIGIN+to/4*8+c]&~7)|(S[ORIGIN+from/4*8+c]&7);
  refresh();recount();break;}
 case PL_CLEAR:{
  a=lim(a,0,15);savepoint(-1);
  for(int j=0;j<4;j++)for(int k=0;k<32;k++)S[pos((a/8)*4+j,a%8,0)+k]=0;
  S[ORIGIN+a]&=~7;rev++;recount();break;}
 case PL_PROGRESSION:
  savepoint(-1);for(int j=0;j<4;j++)S[CHORD+4*!!a+j]=lim((b>>(5*j))&31,0,27);
  rev++;break;
 case PL_CHAIN:
  savepoint(-1);S[9]=lim(a,1,8);
  for(int j=0;j<8;j++)S[10+j]=(b>>j)&1;
  if(chain>=S[9])chain=0;
  if(!active)bar=startbar();
  refresh();break;
 case PL_FIT:fit_part(!!a,lim(b,0,7));break;
 case PL_PIN:
  savepoint(-1);
  for(int j=0;j<4;j++)S[HOOK+4*!!b+j]=lim(a,0,64);
  pad=pending=-1;autoend=0;rev++;break;
 case PL_LOAD:
  if(!pl_valid(import_pl))break;
  hands[0].note=hands[1].note=-1;
  if(!b)savepoint(-1);
  copybytes(S,import_pl,SIZE_PL);
  if(S[1]==3){
   static const int old[]={88,72,63,74,57,51,49,48};
   for(int j=0;j<16;j++)if(S[LEVEL+j]==old[j%8])S[LEVEL+j]=default_level(S[2],j);
  }
  if(S[1]<5)default_timbre();
  solo=0;
  stop();refresh();recount();break;
 }
}
int pl_status(int f){
 switch(f){case 0:return active;case 1:return step;case 2:return bar;case 3:return pad;
 case 4:return pstep;case 5:return bpm;case 6:return bank;case 7:return shift;
 case 8:return repeat;case 9:return muted;case 10:return S[CHORD+bar]%7;
 case 11:return autoend;case 12:return pending;case 13:return recording;case 14:return has_take;case 15:return rev;
 case 32:return queued;case 33:return chain;case 34:return fill;case 35:return depth;case 36:return redo;
 case 37:return S[6];case 38:return S[CHORD+bar];case 39:return S[7];case 40:return S[8];case 41:return lap;
 case PL_GRID:return count();case PL_ROOT:return key_root()%12;
 case PL_NEXT_CUT:return next_cut;case 45:return next_style;
 case 46:return pad>=0?phrase_span:phrase_bars(pending);
 case 47:return brk_active;
 case 48:return phrase_bars(0);case 57:return solo;}
 if(f>=49&&f<57)return next_pattern[f-49];
 if(f>=16&&f<20){int t=meters[f-16];meters[f-16]=0;return t;}
 if(f>=20&&f<24)return last[f-20];
 if(f>=24&&f<32)return lev[f-24];
 return -1;
}
// Degrees within the key, with a common high pedal over changing roots.
// -1 is a rest. These are original phrases, not song transcriptions.
static const signed char motifs[16][16]={
 {2,9,6,2,7,6,2,9,6,4,8,6,4,7,6,4},
 {11,9,7,6,-1,9,7,4,2,-1,6,4,2,-1,1,-1},
 {4,-1,6,7,-1,6,4,-1,2,-1,4,6,-1,4,2,-1},
 {11,-1,-1,9,-1,-1,14,-1,-1,-1,13,-1,11,-1,-1,-1},
 {0,-1,-1,2,-1,-1,4,-1,6,-1,4,-1,2,-1,-1,-1},
 {7,8,7,4,6,7,6,2,4,6,4,2,1,2,1,-1},
 {2,-1,-1,-1,4,-1,6,-1,-1,7,-1,9,-1,-1,6,-1},
 {9,7,6,4,-1,6,4,2,-1,4,2,1,0,-1,-1,-1},
 {0,4,8,-1,7,4,2,-1,0,4,8,11,-1,7,4,-1},
 {4,7,-1,9,7,-1,4,6,-1,7,-1,9,7,-1,4,2},
 {9,-1,2,4,-1,7,6,-1,2,4,-1,7,6,4,2,-1},
 {0,-1,-1,7,6,4,2,-1,-1,9,8,7,4,2,-1,-1},
 {7,4,7,2,7,-1,6,4,6,2,6,-1,4,2,4,0},
 {2,4,7,-1,-1,2,4,9,-1,-1,2,4,11,-1,9,7},
 {4,2,4,-1,8,7,4,-1,-1,7,6,4,-1,2,1,0},
 {11,-1,7,-1,4,6,-1,2,4,-1,1,2,-1,-1,0,-1}
};
// The hash is indexed by musical position. Muting the drums or changing
// the audio block size cannot change the pitches of the melody.
static unsigned weave(unsigned n){
 n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;return n^(n>>16);
}
static int mathnote(int p,int j,int d,int z,int offset){
 int mode=p<0?0:p/16,index=p<0?0:p%16;
 int t=(j+S[ROTATE])%count();
 if(p>=0)z=motifs[index][t];
 int cycle=S[EVOLVE]?lap/S[EVOLVE]:0;
 unsigned r=weave(1543u*lead_seed()+197u*cycle+(unsigned)(p+2)*3301u+bar*37u+t+bank*877u);
 int amount=S[MORPH];
 if(mode==1){
  // Evenly space K pulses on a ring of 14 or 16 steps. A new pulse
  // takes the next note of a broken chord, across several registers.
  int hits=4+index%10;if(hits>count())hits=count();
  if((t*hits)%count()>=hits)z=-1;
  else{
   int num=(t*hits)/count(),v=(num*(1+index%3)+index+bar)%5;
   z=v==4?d+9:chordtone(S[CHORD+bar],v);
  }
 }else if(mode==2){
  // Against the bar, loop a 3,5,7 or 9 step cell without resetting it.
  int width=3+(index%4)*2;
  int off=(offset+t)%width;
  z=motifs[index][off];if(z>=0&&off==width-1)z+=2;
 }else if(mode==3){
  // Retrograde reply about the third of the current chord.
  int m=t<count()/2?t:count()-1-t;
  z=motifs[index][m];if(t>=count()/2&&z>=0)z=2*(d+3)-z;
  if(z< -1)z+=14;
 }
 int anchor=bank==5||new_urbana()?(j==0||j==6):count()==14?(j==0||j==6||j==10):!(j%4);
 if(amount&&r%100u<(unsigned)amount){
  if(z<0){if((r>>10)%3==0||anchor)z=d+((r>>8)&1?4:2);}
  else if(!anchor&&(r>>13)%9==0)z=-1;
  else{
   static const int moves[]={-2,-1,1,2,-1,1,4,-3};
   z+=moves[(r>>16)&7];if(z<0)z+=7;
  }
 }
 if(z>=0&&anchor&&(mode||amount)){
  int best=z,dist=30;
  for(int k=0;k<4;k++){
   int a=chordtone(S[CHORD+bar],k);
   while(a-z>3)a-=7;
   while(z-a>3)a+=7;
   int distance=a>z?a-z:z-a;
   if(distance<dist){dist=distance;best=a;}
  }
  z=best<0?best+7:best;
 }
 return z;
}
typedef struct {int note,kind,wait,extra;float strength;} Line;
#include "urbana.h"
#include "cuts.h"
#include "phrases.h"
static void rhythm(int d,int t,int section){
 int base=pitch(d), low=base-12;
 if(bank>=3){
  const Style *v=styles+bank;
  int strong=(v->guitar>>t)&1;
  // Oak Park: two short, asymmetric calls and space before the next bar.
  if(bank==3)strong=!t||t==3||t==6||t==8||t==11||((bar&1)&&t==14);
  if(!strong&&!(section&&!(t%4)))return;
  int loud=section||bank==3||bank==11;
  float gain=(bank==5?.42f+bar*.1f:bank==4&&!section?.52f:1.f);
  if((v->power&&loud)||((bank==5||bank==7)&&section&&!(t%4))){
   int shorted=t%4&&bank!=5&&bank!=7;
   emit(1,low,.85f*gain,0,shorted?2:0);emit(1,low+7,.69f*gain,7,shorted?2:0);
   if(!shorted)emit(1,base,.5f*gain,13,0);
  }else{
   int k=t?(t/2+bank+bar)%4:0;
   emit(1,pitch(chordtone(S[CHORD+bar],k)),.91f*gain,3,bank==10?1:0);
   if(!t)emit(1,low,.8f*gain,0,0);
  }
 }else if(bank==0){
  // Four open voicings. Keep A and E on top through the changes.
  static const int vo[7][5]={{-5,0,2,4,8},{0},{0},{-4,0,3,4,8},{-3,1,4,7,8},{-2,2,4,5,8},{0}};
  static const signed char arp[]={0,-1,2,-1,4,-1,3,1,-1,2,3,-1,4,-1,1,-1};
  int k=arp[(t+(bar%2&&t>7?1:0))%16];
  int custom=S[CHORD+bar]>=7||d==1||d==2||d==6;
  if(k>=0)emit(1,custom?pitch(k==0?d-7:chordtone(S[CHORD+bar],k-1)):pitch(vo[d][k]),k==0?1.1f:.78f,5,0);
  if(section&&t==0)emit(1,pitch(custom?d+4:vo[d][3]),.64f,12,0);
 }else if(bank==1){
  if(t%2==0||(t==11&&bpm<116)){
   if(!section&&t==6&&bar%2)return;
   int mute=!section&&(t==2||t==4||t==10||t==14);
   float a=mute?.57f:t%4==0?.95f:.76f;
   int up=t%4!=0&&!mute;
   int root=low;
   if(root<39)root+=12;
   emit(1,root,a,up?17:0,mute?2:0);emit(1,root+7,a*.85f,8,mute?2:0);
   if(!mute)emit(1,root+12,.55f,up?0:16,0);
   if(!t&&S[CHORD+bar]>=7)emit(1,pitch(chordtone(S[CHORD+bar],S[CHORD+bar]>=21?1:3)),.6f,14,0);
  }
 }else{
  if(t==0||t==6||t==10){emit(1,base,.94f,1,0);emit(1,base+7,.8f,5,0);}
  if(t==3||(t==5&&bpm<130)||t==8||t==12)emit(1,pitch(t==5?chordtone(S[CHORD+bar],3):chordtone(S[CHORD+bar],t==3?1:2)),.8f,4,1);
 }
}
static void nextbar(void){
 int prev=bar;lap=(lap+1)&0x7fffffff;
 if(queued>=0){
  change(6,queued);queued=-1;chain=0;bar=startbar();
 }else if(bar%4==3){
  if(!S[6])chain=(chain+1)%S[9];
  bar=4*(S[6]?S[6]-1:S[10+chain]);
 }else bar++;
 if(recorded&&recording&&prev/4!=bar/4)recording=0;
 fill=0;loadmix();
}
static int manualstep(int ch,int d,int t){
 int at=pos(bar,ch,t),n=S[at],f=S[at+1];
 if(!n)return 0;
 if(n==1)return 1;
 int base=(S[ORIGIN+section()+ch]&7)-1;
 int follow=base>=0&&S[8]&&(f&128)&&ch!=3&&ch!=5;
 if(follow){
  int diff=d-base;
  if(diff>3)diff-=7;
  if(diff< -3)diff+=7;
  n=lim(pitch(degreeof(n)+diff)-shift,24,100);
 }
 float vol=((f>>3)&15)*.07f;
 playnote(ch,n,f&7,vol);
 if(follow&&S[8]==2&&ch<2&&bar%2)
  emit(ch,pitch(degreeof(n)+2),vol*.53f,10,4);
 return 1;
}
#include "ensemble.h"
#include "mix.h"
