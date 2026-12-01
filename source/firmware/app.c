// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
/* SPDX-License-Identifier: MIT
   FM-1 front panel / fm1-base unity build. Audio interrupt owns the engine. */
#include "engine.h"
#include "art.h"

static volatile int tomb,write_pl,read_pl,ps[58];
static int pq[64][3],pl_oct,pl_keys_page,pl_dirty;
static uint32_t held_pl,keys_pl,notice_time,pop_time,bank_time;
static int pop=0,bank_wave,prev_master=-1,master_pct;
enum { POP_OCTAVE=11, POP_OCT_LIMIT, POP_SECTION, POP_FILL, POP_FOLLOW, POP_SCALE };
static uint32_t edit_time;
static int hold_edit;
static int song_key(int mode){return mode?7+mode:10;}
static int octave_pop(int pane){return pane==POP_OCTAVE||pane==POP_OCT_LIMIT;}
static int held_pad[27];
static const char *const play_modes[]={"ONE SHOT","LOOP","HOLD"};
static void show_pl(int k){pop=k;pop_time=plat_ms();pl_dirty=1;}
static char notice_pl[26];
static const int pl_btn[]={B_FX,B_SEL,B_ENV,B_LFO};
static const int pl_key[]={0,2,4,6,7,9,11,12,14,16,18,19,21,23,24,26};
static const int high_pl[]={1,3,5,8,10,13,15,17,20,22,25};
static const char *const pl_names[]={"URBANA","KANSAS CITY","CHAMPAIGN","OAK PARK","SEATTLE","AUSTIN","MILWAUKEE","DENVER","WESTPORT","MADISON","CHICAGO","BROOKLYN","BERWYN","LOGAN SQUARE","WICKER PARK","ELGIN"};
static const char *const pl_pads[]={"TAPPING","CASCADE","PULL-OFF","CHIMES","OCTAVES","TRILL","RISE","RESOLVE","WINDOWS","SKIP","REVERSE","HALF","PEDAL","FIVES","THREAD","LANDING"};
static const char *const pl_groups[]={"RIFFS","EUCLID","PHASE","MIRROR"};
static int page,live,pressed[27],band_mode,shape;
static const char *const effect[4][4]={
 {"","","",""},{"DRIVE","DARK","LEVEL","PART"},
 {"RISE","DAMP","LEVEL","PART"},{"RATE","DEPTH","LEVEL","PART"}};
static int lane(int i){
 return (shape==1?DIRT_PL:shape==2?RISE_PL:RATE_PL)+8*i+live;
}
static const char *const combo_names[]={"BASE","AIR","PICK","HALF","SYNC","MATH","PALM","PUNK","TOMS","RIDE","BUILD"};
static const char *const part_names[][8]={
 {"STYLE","SPACE","THIRDS","LOW","INVERT","PEDAL","OCTAVES","LEGATO"},
 {"STYLE","RING","PICK","OFFBEAT","GROUP","PALM","DOWN","BUILD"},
 {"STYLE","HOLD","FIFTH","SYNC","GROUP","OCTAVE","PULSE","WALK"},
 {"STYLE","RIM","HALF","SYNC","GROUP","TOMS","PUNK","RIDE"}
};
static const char *const roles_pl[]={"LEAD","RHYTHM","LOW","BEAT","BRASS","PERC","MALLET","PAD"};
static const char *setting_pl(int ch,int var){
 static const char *const base_pl[]={"MELODY","BACKING","BASSLINE","GROOVE","PHRASE","BRUSHES","CHIMES","STRINGS"};
 if(!var)return base_pl[ch];
 return ch<4?part_names[ch][var]:"OFFSET";
}
static int edit,slot,used,confirm,measure,cell,link_pl;
static const char *const labels[]={"GTR 1","GTR 2","BASS","DRUMS","TRUMPET","BRUSH","VIBES","STR"};
typedef struct { int magic,style,tempo,key,mutes,loop,gains[8]; } Patch;
static void request_pl(int op,int a,int b){
 int w=write_pl;if(((w+1)&63)==read_pl)return;
 pq[w][0]=op;pq[w][1]=a;pq[w][2]=b;
 __asm__ volatile("":::"memory");write_pl=(w+1)&63;pl_dirty=1;
}
static void cache_pl(void){for(int i=0;i<58;i++)ps[i]=pl_status(i);}
void app_init(void){
 write_pl=read_pl=tomb=pl_keys_page=pl_oct=held_pl=keys_pl=0;notice_pl[0]=0;
 shape=page=live=edit=slot=used=confirm=measure=cell=link_pl=0;band_mode=2;
 hold_edit=pop=bank_wave=0;prev_master=-1;
 pl_init(44100);
 Patch q;
 if(plat_store_load(OBJ_SETTINGS,&q,sizeof q)==sizeof q && q.magic==0x504c3032){
  pl_command(PL_BANK,q.style,0);pl_command(PL_TEMPO,q.tempo,0);
  pl_command(PL_SHIFT,q.key,0);pl_command(PL_MUTE,q.mutes,0);pl_command(PL_REPEAT,q.loop,0);
  for(int i=0;i<8;i++)pl_command(PL_LEVEL,i,q.gains[i]);
 }
 cache_pl();
}
void app_panic(void){tomb=1;}
void app_overload(void){pl_relief(1);}
void app_render(int32_t *lr,uint32_t n,uint32_t master_q12){
 static float data[512],master;
 if(plat_cpu_pct()>=70u)pl_relief(0);
 while(read_pl!=write_pl){
  int r=read_pl;pl_command(pq[r][0],pq[r][1],pq[r][2]);read_pl=(r+1)&63;
 }
 for(uint32_t j=0;j<n;j+=256){
  int len=(int)(n-j>256?256:n-j);
  if(!tomb)pl_render(data,len);
  for(int i=0;i<2*len;i++){
   master+=((float)master_q12/4096.f-master)*.002f;
   lr[2*j+i]=tomb?0:(int32_t)(data[i]*master*8290000.f);
  }
 }
 cache_pl();
}
static int cover_pl=-1;
static int clip_pl(int,int,int);
// One byte per decoded pixel. No allocation in the render interrupt.
// The offline encoder rejects unreachable intervals and checks every plane.
static void pl_image(int style){
 static unsigned char pixels[240*80];
 static unsigned short freq[256][16],sum[256];
 int b=clip_pl(style,0,PL_STYLES-1),full=!b||b>=12;
 int width=full?240:156;
 if(cover_pl!=b){
  for(int i=0;i<256;i++){
   sum[i]=16;for(int k=0;k<16;k++)freq[i][k]=1;
  }
  int offset=cover_start[b],end=cover_start[b+1];
  unsigned lo=0,hi=~0u,code=0;
  for(int i=0;i<4;i++)code=(code<<8)|porch_art[offset++];
  for(int i=0;i<(full?19200:8112);i++){
   int key=(i?pixels[i-1]*16:0)+(i>=width?pixels[i-width]:0);
   unsigned unit=(hi-lo)/sum[key];int x=0;
   if(!unit)return;
   while(x<15&&code-lo>=freq[key][x]*unit){lo+=freq[key][x]*unit;x++;}
   hi=lo+unit*freq[key][x]-1;
   pixels[i]=x;sum[key]+=8;freq[key][x]+=8;
   while((lo^hi)<0x1000000u){
    if(offset>=end)return;
    code=(code<<8)|porch_art[offset++];lo<<=8;hi=(hi<<8)|255;
   }
  }
  cover_pl=b;
 }
 for(int y=0;y<80;y++)for(int x=0;x<240;x++){
  int j=full?y*240+x:y*52/80*156+x*156/240;
  cv_pset(x,y,porch_pal[b*16+pixels[j]]);
 }
}
#define PL_INK RGB(17,20,38)
#define PL_TAN RGB(255,169,96)
void app_splash(void){
 cv_begin(240,120,PL_INK);pl_image(ps[6]);
 cv_text(14,84,&FONT_L,"PORCHLIGHT",C_WHITE);cv_blit(0,0);
 cv_begin(240,120,PL_INK);cv_text(16,6,&FONT_B,"MIDWEST EMO  /  FM-1",PL_TAN);
 for(int i=0;i<8;i++)cv_rect(16+26*i,78,21,4,i%2?RGB(130,128,210):PL_TAN);
 cv_blit(0,120);
}
void app_say(const char *a,const char *b){
 int n=0;while(a&&*a&&n<24)notice_pl[n++]=*a++;
 notice_pl[n++]=' ';while(b&&*b&&n<25)notice_pl[n++]=*b++;notice_pl[n]=0;
 notice_time=plat_ms();pl_dirty=1;
}
static int clip_pl(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}
static int pl_slot(int n){
 int nbytes=plat_store_load(OBJ_SONG+n,import_pl,SIZE_PL);
 return (nbytes==SIZE_PL||(nbytes==BASE_PL&&import_pl[1]<5))&&pl_valid(import_pl);
}
static void slot_pl(int n,int save){
 if(ps[0]){app_say("STOP FIRST","");return;}
 if(save){
  if(plat_store_save(OBJ_SONG+n,song_pl,SIZE_PL))app_say("SAVE ERROR","");
  else {app_say("SONG SAVED","");used|=1<<n;edit=0;}
 }else if(pl_slot(n)){
  request_pl(PL_LOAD,0,0);app_say("SONG LOADED","");edit=pl_keys_page=0;
 }else app_say("EMPTY SLOT","");
 confirm=0;pl_dirty=1;
}
// One-based front panel. Keep the legacy seed byte (17 at power-up)
// and the original part offsets so old songs recall identically.
static int variation_number(int ch){
 return 1+((pl_variant(ch)-17)&255);
}
static int variant_target(void){
 return song_pl[1]>=PL_SCORED&&((!edit&&shape)||edit==1)?live:-1;
}
static int addr_pl(void){return ((4*(ps[2]>=4)+measure)*8+live)*16+cell;}
static int display_pl(int i){
 int idx=8*(ps[2]>=4)+live;
 int a=addr_pl(),v=song_pl[128+2*a],flag=song_pl[129+2*a];
 if(!edit&&shape)return i<2?song_pl[lane(i)]:i==2?ps[24+live]:
    (ps[49+live]<0?song_pl[VAR+idx]:ps[49+live]);
 if(edit==1)return i==0?live+1:song_pl[(i==1?VAR:i==2?DENS:PAN)+idx];
 if(edit==2)return song_pl[CHORD+(ps[2]>=4)*4+i];
 if(edit==3)return song_pl[DRIVE+i];
 if(edit==4)return i==0?measure+1:i==1?v<2?v:live==3?v-128:v:i==2?(flag>>3)&15:flag&7;
 if(edit==5)return i==0?song_pl[9]:i==1?link_pl+1:i==2?song_pl[10+link_pl]:song_pl[SWING];
 if(edit==6)return i? song_pl[i==1?MORPH:i==2?ROTATE:EVOLVE]:variation_number(-1);
 if(edit==7)return slot+1;
 return ps[24+page*4+i];
}
static void knob_pl(int i,int d){
 int idx=8*(ps[2]>=4)+live;
 if(!edit&&shape){
  if(i<2)request_pl(PL_SET,lane(i),display_pl(i)+d);
  else if(i==2)request_pl(PL_LEVEL,live,display_pl(i)+d*2);
  else request_pl(PL_CYCLE,live,d);
 }else if(edit==1){
  if(!i){live=clip_pl(live+d,0,7);page=live/4;}
  else request_pl(PL_SET,(i==1?VAR:i==2?DENS:PAN)+idx,display_pl(i)+d);
 }else if(edit==2)request_pl(PL_SET,CHORD+4*(ps[2]>=4)+i,display_pl(i)+d);
 else if(edit==3)request_pl(PL_SET,DRIVE+i,display_pl(i)+d);
 else if(edit==4){
  if(!i){measure=clip_pl(measure+d,0,3);return;}
  int a=addr_pl(),n=song_pl[128+2*a],tag=song_pl[129+2*a];
  if(i==1){
   if(live==3)n=clip_pl(n<2?n+d:n-127+d,0,128),n=n<2?n:n+127;
   else n=clip_pl(n<2?n+d:n-22+d,0,78),n=n<2?n:n+22;
  }
  if(i==2)tag=(tag&135)+8*clip_pl(display_pl(2)+d,1,15);
  if(i==3)tag=(tag&248)+clip_pl(display_pl(3)+d,0,5);
  if(!(tag&120))tag|=96;
  request_pl(PL_STEP,a,n+256*tag);
 }else if(edit==5){
  if(!i){int length=clip_pl(song_pl[9]+d,1,8);request_pl(PL_SET,9,length);link_pl=clip_pl(link_pl,0,length-1);}
  if(i==1)link_pl=clip_pl(link_pl+d,0,song_pl[9]-1);
  if(i==2)request_pl(PL_SET,10+link_pl,d>0);
  if(i==3)request_pl(PL_SET,SWING,song_pl[SWING]+d);
 }else if(edit==6){
  if(!i)request_pl(PL_VARIANT,-1,d);
  else request_pl(PL_SET,i==1?MORPH:i==2?ROTATE:EVOLVE,display_pl(i)+d);
 }
 else if(!edit)request_pl(PL_LEVEL,page*4+i,display_pl(i)+d*2);
}
static void panel_pl(void){
 uint32_t b=plat_buttons(),k=plat_keys(),e=b&~held_pl;
 if(!(b&(1u<<B_EDIT))||e||k!=keys_pl)hold_edit=0;
 if(cell>=ps[PL_GRID])cell=0;
 int delta=plat_enc(EN_PRESET);
 if(delta&&edit!=7){
  hold_edit=0;pop=0;
  if(ps[13])app_say("END REC FIRST","");
  else request_pl(PL_BANK,delta,1);
 }
 int level=(int)plat_master();
 // The potentiometer is sampled continuously. Suppress small ADC changes
 // for the display only. Keep tracking slow turns against the last accepted
 // position, including small changes close to either stop.
 int pct=(level*100+2048)/4096;
 if(prev_master<0||plat_ms()<550){prev_master=level;master_pct=pct;}
 else if(level-prev_master>=64||prev_master-level>=64||
         ((pct==0||pct==100)&&pct!=master_pct)){
  prev_master=level;master_pct=pct;show_pl(7);
 }else if(pop==7&&pct!=master_pct&&
         (level*100-master_pct*4096>3100||master_pct*4096-level*100>3100)){
  master_pct=pct;pl_dirty=1;
 }
 delta=plat_enc(EN_SELECT);
 if(delta){hold_edit=0;show_pl(5);if(edit==7){slot=clip_pl(slot+delta,0,7);confirm=0;}else request_pl(PL_TEMPO,ps[5]+delta,0);pl_dirty=1;}
 delta=plat_enc(EN_ALGO);if(delta&&edit!=7){
  hold_edit=0;show_pl(6);if(pl_keys_page)request_pl(PL_SHIFT,ps[7]+delta,0);
  else{request_pl(PL_VARIANT,variant_target(),delta);pl_dirty=1;}
 }
 if(e||k!=keys_pl)pl_dirty=1;
 // A played note must not erase the octave feedback before the next frame.
 if(e||(!octave_pop(pop)&&((k^keys_pl)&k)))pop=0;
 if((e&(1u<<B_HOME))&&(b&(1u<<B_GLO))&&!edit&&!pl_keys_page){
  band_mode=(band_mode+2)%3;shape=0;request_pl(PL_SOLO,0,0);app_say(band_mode==2?"EASY":band_mode?"BAND / PARTS":"CHORDS","");
 }else if(e&(1u<<B_HOME)){
  page=edit=pl_keys_page=live=confirm=shape=0;request_pl(PL_SOLO,0,0);request_pl(PL_PAD,-1,0);request_pl(PL_REC,0,0);notice_pl[0]=0;
 }else if(edit==7){
  for(int j=0;j<8;j++)if((k&~keys_pl)&(1u<<pl_key[j])){slot=j;confirm=0;}
  if(e&(1u<<B_PLAY))slot_pl(slot,0);
  if(e&(1u<<B_SAVE)){
   if(!confirm&&(used&(1<<slot)))confirm=1;
   else slot_pl(slot,1);
  }
 }else if(e&(1u<<B_SAVE)){
  if(ps[0])app_say("STOP TO SAVE","");
  else{
   used=confirm=shape=0;edit=7;
   for(int j=0;j<8;j++)if(pl_slot(j))used|=1<<j;
   for(int j=0;j<8;j++)if(!(used&(1<<j))){slot=j;break;}
  }
 }else{
  if(e&(1u<<B_GLO)){page^=1;live=4*page+(live%4);if(ps[57])request_pl(PL_SOLO,1<<live,0);notice_pl[0]=0;}
  if(e&(1u<<B_EDIT)){
   hold_edit=!edit&&!shape&&!ps[13]&&b==(1u<<B_EDIT);
   edit_time=plat_ms();shape=0;edit=(edit+1)%7;notice_pl[0]=0;
  }
  if(hold_edit&&edit==1&&plat_ms()-edit_time>=550u){
   edit=5;hold_edit=pop=0;pl_dirty=1;
  }

  for(int i=0;i<4;i++){
   int ch=4*page+i;delta=plat_enc(EN_K1+i);
   if(delta){hold_edit=0;show_pl(i+1);knob_pl(i,delta);pl_dirty=1;}
   if(e&(1u<<pl_btn[i])){
    if(edit==1||edit==4)live=ch;
    else if(edit==5&&i==0){
     int has=0;
     for(int j=0;j<4;j++)for(int t=0;t<ps[PL_GRID];t++)
      if(song_pl[128+2*((4*(ps[2]>=4)+j)*128+16*live+t)]>1)has=1;
     if(live==3||live==5)app_say("PITCHED PART","");
     else if(!has)app_say("NO NOTES","");
     else{request_pl(PL_FIT,ps[2]>=4,live);app_say("FIT",labels[live]);}
    }
    else if(edit==2){measure=i;request_pl(PL_CHORD,display_pl(i),0);}
    else if(edit==3){
     if(i<2)request_pl(PL_SET,ART,(song_pl[ART]+(i?1:5))%6);
     if(i==2)request_pl(PL_SET,SPAN,!song_pl[SPAN]);
     if(i==3)request_pl(PL_UNDO,1,0);
    }else if(edit==6){
     if(i==0&&ps[3]>=0){request_pl(PL_PIN,ps[3]+1,ps[2]>=4);app_say("PHRASE SAVED","");}
     if(i==1)request_pl(PL_PIN,0,ps[2]>=4);
     if(i==2)request_pl(PL_SET,SEED,song_pl[SEED]+93);
     if(i==3)request_pl(PL_UNDO,-1,0);
    }else if(!edit){
     notice_pl[0]=0;
     if(i==1){live=(live+1)&7;page=live/4;pop=0;if(ps[57])request_pl(PL_SOLO,1<<live,0);notice_pl[0]=0;}
     else{int next=i?i:1;shape=shape==next?0:next;}
    }
   }
  }

  if(e&(1u<<B_PLAY))request_pl(PL_RUN,!ps[0],0);
  if(e&(1u<<B_SEQ)){request_pl(PL_REPEAT,(ps[8]+1)%3,0);show_pl(8);}
  if(e&(1u<<B_ARP)){if(ps[13])request_pl(PL_REC,0,0);pl_keys_page^=1;if(edit==4)edit=0;}
  if(e&(1u<<B_REC)){request_pl(PL_REC,!ps[13],0);pl_keys_page=1;edit=0;}
  if(!pl_keys_page&&!ps[13]){
   if(e&((1u<<B_OCTDN)|(1u<<B_OCTUP))){show_pl(9);bank_time=plat_ms();bank_wave=1;}
   if(e&(1u<<B_OCTDN))request_pl(PL_CUT,-1,0);
   if(e&(1u<<B_OCTUP))request_pl(PL_CUT,1,0);
  }else if(e&((1u<<B_OCTDN)|(1u<<B_OCTUP))){
   int previous=pl_oct;
   if((e&(1u<<B_OCTDN))&&pl_oct>-1)pl_oct--;
   if((e&(1u<<B_OCTUP))&&pl_oct<1)pl_oct++;
   int limit=pl_oct==previous&&pl_oct!=0;
   show_pl(limit?POP_OCT_LIMIT:POP_OCTAVE);
  }
  for(int i=0;i<27;i++)if((k^keys_pl)&(1u<<i)){
   if(!(k&(1u<<i))){
    if(held_pad[i]){request_pl(PL_PAD_UP,held_pad[i]-1,0);held_pad[i]=0;}
    if(pressed[i])request_pl(PL_RELEASE,pressed[i],0);
    pressed[i]=0;continue;
   }
   int p=-1;for(int j=0;j<16;j++)if(i==pl_key[j])p=j;
   if(edit==4&&p>=0){
    if(p<ps[PL_GRID])cell=p;
    else app_say(ps[PL_GRID]==12?"12 STEPS":"14 STEPS","");
    continue;
   }
   if(edit==4){
    int n=live==3?128|(1<<(i%7)):53+i+12*pl_oct;
    request_pl(PL_STEP,addr_pl(),n+256*(96+song_pl[ART]));continue;
   }
   if(pl_keys_page){pressed[i]=53+i+pl_oct*12;request_pl(PL_NOTE,pressed[i],108|(live<<8));continue;}
   if(p<0){
    int j=0;while(j<11&&high_pl[j]!=i)j++;
    static const int code[]={0,1,2,3,4,5,6,14,10,11,12};
    if(j<11&&!edit&&band_mode==2&&!ps[13]){
     if(j<8){request_pl(PL_SWAP,live,j);shape=0;notice_pl[0]=0;pop=0;}
     else if(j==8){request_pl(PL_SOLO,ps[57]==(1<<live)?0:1<<live,0);}
     else{
      int back=j==9;
      request_pl(PL_UNDO,back?-1:1,0);
      app_say(back?(ps[35]?"UNDO":"NO CHANGES"):(ps[36]?"REDO":"NO REDO"),"");
     }
    }else if(j<11&&!edit&&band_mode&&!ps[13]){
     request_pl(PL_COMBO,j,0);app_say(ps[2]>=4?"CHORUS /":"VERSE /",combo_names[j]);
    }else if(j<11){request_pl(PL_CHORD,code[j],0);if(edit==2)request_pl(PL_SET,CHORD+(ps[2]>=4)*4+measure,code[j]);}
   }else if(p<8||edit!=5){held_pad[i]=p+16*(ps[PL_NEXT_CUT]<0?song_pl[GROUP]:ps[PL_NEXT_CUT])+1;request_pl(PL_PAD,held_pad[i]-1,0);}
   else if(p<11){request_pl(PL_SECTION,(p-7)%3,0);show_pl(POP_SECTION);}
   else if(p==11){request_pl(PL_FILL,0,0);show_pl(POP_FILL);}
   else if(p==12){request_pl(PL_SET,8,(ps[40]+1)%3);show_pl(POP_FOLLOW);}
   else if(p==13){request_pl(PL_SET,7,!ps[39]);show_pl(POP_SCALE);}
   else if(p==14){request_pl(PL_VARY,(ps[2]>=4)*8+live,0);app_say("VARY",labels[live]);}
   else {request_pl(PL_UNDO,-1,0);app_say(ps[35]?"UNDO":"NO CHANGES","");}
  }
 }
 held_pl=b;keys_pl=k;
}
void app_input_only(void){panel_pl();}
static void pl_num(char *p,int val){
 if(val<0){*p++='-';val=-val;}
 if(val>99)*p++='0'+val/100;
 if(val>9)*p++='0'+val/10%10;
 *p++='0'+val%10;*p=0;
}

// Printed numbers refer to the 16 lower keys only. One cell = one step.
static const unsigned char first_bar[]={1,7,6,5,0,2,0,3,0,5,0,0};
static int try_bar(void){
 return variation_number(0)==1&&pl_keys_page&&!ps[0]&&!edit&&!shape&&!live&&!pl_oct&&
        ps[6]==0&&(song_pl[1]<PL_SCORED||!song_pl[GROUP])&&ps[PL_GRID]==12&&!ps[2]&&!ps[14]&&ps[38]==3&&
        !song_pl[HOOK]&&!song_pl[VAR]&&!song_pl[ROTATE];
}
#include "night.h"
static void draw_pl(void){
 int b=clip_pl(ps[6],0,PL_STYLES-1),n=ps[PL_GRID],p=ps[3];
 uint32_t light=ps[0]?1u<<B_PLAY:0;
 if(page)light|=1u<<B_GLO;
 if(ps[13])light|=1u<<B_REC;
 if(edit)light|=1u<<B_EDIT;
 if(ps[8])light|=1u<<B_SEQ;
 if(!pl_keys_page)light|=1u<<B_ARP;


 int d=ps[10],r=(ps[PL_ROOT]+ps[7]+12)%12;
 const int *intervals=night_steps;
 // Bright means engaged. Mid calls out a choice. Glow marks an action.
 uint32_t dim=0,mid=0,choices=0;
 if(edit!=7){
  dim=(1u<<B_EDIT)|(1u<<B_HOME)|(1u<<B_PLAY)|(1u<<B_ARP)|(1u<<B_SEQ)|
      (1u<<B_GLO)|(1u<<B_REC)|(1u<<B_OCTDN)|(1u<<B_OCTUP);
  if(!ps[0])dim|=1u<<B_SAVE;
  for(int i=0;i<4;i++){
   if(edit==5&&(i||live==3||live==5))continue;
   if(edit==6&&!i&&ps[3]<0)continue;
   int focus=edit==1||edit==4?live==4*page+i:edit==2?measure==i:
             !edit?(i==1||shape==(i?i:1)):0;
   if(focus)light|=1u<<pl_btn[i];
   else dim|=1u<<pl_btn[i];
  }
  if(edit==5&&pl_keys_page)mid|=1u<<B_ARP;
 }else dim=(1u<<B_HOME)|(1u<<B_SAVE)|(1u<<B_PLAY);
 np_draw(b,n,p,r);
 uint32_t guide=0,lit=0;
 if(edit==7){lit=1u<<pl_key[slot];for(int i=0;i<8;i++)if(used&(1<<i))guide|=1u<<pl_key[i];}
 else if(edit==4){
  lit=1u<<pl_key[cell];
  for(int i=0;i<n;i++){
   guide|=1u<<pl_key[i];
   if(song_pl[128+2*(addr_pl()-cell+i)]>1)choices|=1u<<pl_key[i];
  }
  for(int i=0;i<11;i++)guide|=1u<<high_pl[i];
 }else if(edit==5&&!pl_keys_page){
  for(int i=0;i<16;i++)guide|=1u<<pl_key[i];
  for(int i=0;i<11;i++)guide|=1u<<high_pl[i];
  for(int i=8;i<11;i++)choices|=1u<<pl_key[i];
  lit|=1u<<pl_key[song_key(ps[37])];
  if(ps[34])lit|=1u<<pl_key[11];
  if(p>=0&&p%16<8)lit|=1u<<pl_key[p%16];
  if(ps[12]>=0&&ps[12]%16<8)lit|=1u<<pl_key[ps[12]%16];
 }else if(!pl_keys_page){
  for(int i=0;i<16;i++)guide|=1u<<pl_key[i];
  if(!edit&&band_mode){
   int combo=band_mode==2?song_pl[VAR+(ps[2]>=4)*8+live]:pl_combo(ps[2]>=4);
   for(int i=0;i<11;i++)guide|=1u<<high_pl[i];
   if(combo>=0)lit|=1u<<high_pl[combo];
   if(band_mode==2&&ps[57])lit|=1u<<high_pl[8];
  }
  if(edit||!band_mode)for(int i=0;i<11;i++)guide|=1u<<high_pl[i];
  if(p>=0)lit|=1u<<pl_key[p%16];
  if(ps[12]>=0)lit|=1u<<pl_key[ps[12]%16];
  if(bank_wave&&song_pl[1]<PL_SCORED)for(int i=0;i<4;i++)lit|=1u<<pl_key[4*song_pl[GROUP]+i];
  if(!edit&&song_pl[1]>=PL_SCORED)mid|=(1u<<B_OCTDN)|(1u<<B_OCTUP);
  if(ps[0]&&ps[1]>=0&&ps[1]<n&&edit!=5)lit|=1u<<pl_key[ps[1]];
 }else for(int i=0;i<27;i++){
  int note=(53+i+12-ps[PL_ROOT])%12;
  for(int j=0;j<5;j+=2)if(note==intervals[(d+j)%7])guide|=1u<<i;
 }
 if(try_bar())for(int i=0;i<12;i++)if(first_bar[i])
   choices|=1u<<pl_key[first_bar[i]-1];
 plat_lights(light|held_pl,keys_pl|lit,dim,guide,2);
 plat_lights_mid(mid,choices);
}
void app_ui_init(void){np_valid=0;cover_pl=-1;pl_dirty=1;draw_pl();}
void app_frame(void){
 static uint32_t prev;panel_pl();
 if(pop&&plat_ms()-pop_time>(pop<=4?1200u:1450u)){pop=0;pl_dirty=1;}
 if(bank_wave&&plat_ms()-bank_time>360){bank_wave=0;pl_dirty=1;}
 if(notice_pl[0]&&plat_ms()-notice_time>1200){notice_pl[0]=0;pl_dirty=1;}
 uint32_t h=held_pl^keys_pl;
 for(int i=0;i<58;i++)if(i<=15||i>=24)h=h*31u+(uint32_t)ps[i];
 if(pl_dirty||h!=prev){prev=h;pl_dirty=0;draw_pl();}
}
