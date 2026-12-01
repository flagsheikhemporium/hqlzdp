/* SPDX-License-Identifier: MIT
 * Porchlight A. Display-only code included by app.c after the input path.
 * Every strip is composed offscreen before its single transfer.
 */
typedef struct { uint16_t tile,focus,mark,text,ink,bg,deep; } NightStyle;
#include "night_data.h"
static const NightStyle *ns;
static const char *const night_names[]={"Urbana","Kansas City","Champaign","Oak Park","Seattle","Austin","Milwaukee","Denver","Westport","Madison","Chicago","Brooklyn","Berwyn","Logan Square","Wicker Park","Elgin"};
static const char *const night_tracks[]={"Gtr 1","Gtr 2","Bass","Drums","Trumpet","Brush","Vibes","Str"};
static const char *const night_knobs[][4]={
 {"","","",""},{"Drive","Dark","Level","Part"},{"Rise","Damp","Level","Part"},{"Rate","Depth","Level","Part"}};
static const char *const night_notes[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static const int night_steps[]={0,2,4,5,7,9,11};
static uint16_t np_mix(uint16_t a,uint16_t b,int p){
 // p is a coverage in sixteenths. Two packed lanes, no divisions.
 unsigned rb=((a&0xf81fu)*(16-p)+(b&0xf81fu)*p+0x4008u)>>4;
 unsigned g=((a&0x7e0u)*(16-p)+(b&0x7e0u)*p+0x100u)>>4;
 return (rb&0xf81fu)|(g&0x7e0u);
}
static int np_text(int x,int y,const char *s,int font,uint16_t pen){
 int left=x;
 for(;*s;s++){
  unsigned ch=(unsigned char)*s;
  if(ch<32||ch>122)continue;
  const uint8_t *p=np_alpha+np_offset[91*font+ch-32];
  int w=p[0],h=p[1],adv=p[2],top=p[3];
  p+=4;
  if(y>=0){
   for(int j=0,k=0;j<h;j++){
    int yy=y+top+j;
    if(yy>=(int)cv_h)break;
    for(int i=0;i<w;i++,k++){
     int xx=x+i,q=(p[k>>2]>>((k&3)*2))&3;
     if(!q||(unsigned)xx>=cv_w)continue;
     uint16_t *pixel=&cv_px[yy*cv_w+xx];
     *pixel=swap16(q==3?pen:np_mix(swap16(*pixel),pen,5*q));
    }
   }
  }
  x+=adv;
 }
 return x-left;
}
static void np_label(int x,int y,const char *s,uint16_t pen){np_text(x,y,s,0,pen);}
static void np_right(int x,int y,const char *s,uint16_t pen){np_label(x-np_text(0,-1,s,0,0),y,s,pen);}
static void np_centre(int x,int y,const char *s,uint16_t pen){np_label(x-np_text(0,-1,s,0,0)/2,y,s,pen);}
static void np_dot(int x,int y,int r,uint16_t col){
 int w=r;
 for(int i=0;i<=r;i++){
  while(w*w+i*i>r*r)w--;
  cv_rect(x-w,y+i,2*w+1,1,col);
  if(i)cv_rect(x-w,y-i,2*w+1,1,col);
 }
}
static int np_axis(int phase,int radius){
 int p=np_sin[phase%180]*radius;
 return (p+(p<0?-50:50))/100;
}
static void np_knob(int x,int y,int value,int lit){
 uint16_t col=lit?ns->ink:ns->text;
 if(lit)for(int a=60;a<=210;a+=10)
  cv_line(x+np_axis(a+45,19),y+np_axis(a,19),x+np_axis(a+45,21),y+np_axis(a,21),col);
 np_dot(x,y,lit?16:18,ns->ink);
 int a=62+clip_pl(value,0,100)*146/100;
 np_dot(x+np_axis(a+45,14),y+np_axis(a,14),2,lit?ns->mark:ns->text);
}
static void np_tile(int x,int y,uint16_t col){
 static const uint8_t corners[]={6,4,3,2,1,1};
 cv_rect(x,y+6,114,39,col);
 for(int k=0;k<6;k++){
  int dx=corners[k];
  cv_rect(x+dx,y+k,114-dx*2,1,col);
  cv_rect(x+dx,y+50-k,114-dx*2,1,col);
 }
}
static void np_titlecase(char *s,const char *a){
 int cap=1;
 for(int i=0;i<14;i++){
  char ch=a[i];if(!ch)break;
  *s++=!cap&&ch>='A'&&ch<='Z'?ch+32:ch;cap=ch==' ';
 }
 *s=0;
}
static void np_chord(char *a,int r,int c){
 const char *s=night_notes[(r+night_steps[c%7])%12];
 while(*s)*a++=*s++;
 int d=c%7;
 s=c>=21?"sus4":c>=14?"add9":c>=7?"7":d==6?"dim":d==1||d==2||d==5?"m":"";
 while(*s)*a++=*s++;
 *a=0;
}
static void np_cover(int b,int bpm){
 pl_image(b);
 // Preserve the source pixels. Fade the artwork beneath the type and tick strip.
 static const uint8_t shade[]={3,12,9,12,10,12,12,10,13,12,10,10,16,14,14,15};
 for(int y=0;y<80;y++){
  int fade=y<54?0:((y-54)*16+12)/25;
  for(int x=0;x<(fade?240:164);x++){
   int p=x<164?(shade[b]*(164-x)+82)/164:0;
   p+=((16-p)*fade+8)/16;
   if(p){
    uint16_t *q=cv_px+y*240+x;
    *q=swap16(np_mix(swap16(*q),ns->bg,p));
   }
  }
 }
 int start=9;
 np_text(start,9,night_names[b],1,C_WHITE);
 char v[8];pl_num(v,bpm);
 int x=start+1+np_text(start+1,35,v,0,C_WHITE);
 np_label(x+4,35,"bpm",C_WHITE);
 char no[8];pl_num(no,b+1);
 np_label(70,35,"#",ns->focus);
 np_label(84,35,no,C_WHITE);
 if(song_pl[1]>=PL_SCORED){
  int g=song_pl[GROUP];char a[]={'A'+g,0},label[16];
  np_titlecase(label,pl_groups[g]);
  np_label(start+1,50,a,ns->mark);
  np_label(start+15,50,label,C_WHITE);
 }

}
static void np_caption(const char *s,const char *t){
 np_label(10,14,s,ns->focus);np_text(9,33,t,1,C_WHITE);
}
static void np_env(int rise,int v){
 np_caption(rise?"Attack":"Decay",rise?(v<34?"Fast":v<67?"Soft":"Slow"):(v<34?"Long":v<67?"Mid":"Short"));
 int prevx=0,prevy=0;
 // Normalised contour, deliberately not an oscilloscope trace.
 for(int i=0;i<=20;i++){
  int h=rise?clip_pl((120*i)/(4+v),1,24):((np_decay[(i*(4+v*137/100)+10)/20]+2)/4);
  int x=86+(136*i+10)/20,rx=4+(h*5)/24;
  int u=x+rx,w=33;
  uint16_t col=np_mix(ns->mark,ns->focus,i*16/20);
  for(int a=9;a<=180;a+=9){
   int dy=np_axis(a,h),xx=x+np_axis(a+45,rx)-dy*3/10;
   cv_line(u,w,xx,33+dy,col);u=xx;w=33+dy;
  }
  int xx=x+h*3/10;
  if(i)cv_line(prevx,prevy,xx,33-h,C_WHITE);
  prevx=xx;prevy=33-h;
 }
 int pos=rise?4+v*96/100:10000/(100+v*43/10);
 int ht=rise?24:np_decay[pos*(4+v*137/100)/100]/4;
 np_dot(86+136*pos/100+ht*3/10,33-ht,3,C_WHITE);
}
static void np_volume(int v){
 static const uint8_t peaks[]={4,8,11,7,14,21,25,17,9,12,8,15,20,23,16,21,15,10,12,7,4,8,5,4,2};
 np_caption("Volume",!v?"Mute":v<34?"Quiet":v<67?"Mid":"Loud");
 for(int i=0;i<25;i++){
  int h=peaks[i],y=(h*v+50)/100;
  cv_rect(81+i*6,33-h,4,h*2,np_mix(ns->deep,ns->focus,5));
  if(y)cv_rect(81+i*6,33-y,4,y*2,np_mix(ns->mark,ns->text,i*16/24));
 }
}
static void np_fx(int which,int v){
 int rate=song_pl[RATE_PL+live],depth=song_pl[DEPTH_PL+live];
 if(shape==3)np_caption(which?"Depth":"Rate",which?(v<34?"Light":v<67?"Mid":"Deep"):(v<34?"Slow":v<67?"Mid":"Fast"));
 else np_caption(which?"Tone":"Drive",which?(v<34?"Bright":v<67?"Mid":"Dark"):(v<34?"Clean":v<67?"Mid":"Hot"));
 int last=32,guide=32;
 for(int i=0;i<138;i++){
  int a=(i*(2+rate*8/100))%96;
  int y=shape==3?32+((a<48?a:96-a)-24)*depth/100:
        which?53-(40*100)/(100+v*i/18):
        32-clip_pl(np_axis(i*4,12+v/3),-21,21);
  // Faint full-depth reference keeps the rate visible even with Depth at zero.
  int ref=32+(a<48?a:96-a)-24;
  if(i&&shape==3)cv_line(90+i-1,guide,90+i,ref,np_mix(ns->focus,ns->deep,10));
  guide=ref;
  if(i)cv_line(90+i-1,last,90+i,y,ns->mark);
  last=y;
 }
}

static int np_playing(int ch){return song_pl[VAR+8*(ps[2]>=4)+ch];}
// A queued part is a choice among eight slots, not eight predicted notes.
static void np_parts(int ch){
 int now=np_playing(ch),next=ps[49+ch];
 for(int row=0;row<=(next>=0);row++){
  int y=next<0?31:row?46:18;
  uint16_t col=row?ns->mark:ns->text;
  np_label(9,y-5,row?"Next bar":"Now",col);
  for(int i=0;i<8;i++){
   int x=82+i*19;
   if(i==(row?next:now))cv_rect(x-3,y-8,7,16,col);
   else np_dot(x,y,2,np_mix(ns->deep,col,7));
  }
 }
}
static void np_hero(int b,int pane,int v){
 if(!pane){np_cover(b,ps[5]);return;}
 if(shape&&!edit&&pane==4)np_parts(live);
 else if(shape==2&&!edit&&pane<=2)np_env(pane==1,v);
 else if(shape&&!edit&&pane<=2)np_fx(pane-1,v);
 else np_volume(v);
 for(int i=0;i<16;i++)cv_rect(0,64+i,240,1,np_mix(ns->deep,ns->bg,i==15?16:i));
}
static uint16_t np_back[240*16];
static int np_valid;
// Song keeps the three choices in physical left-to-right key order.
// Colour and a filled tab mean current, an underline marks a queued change.
static const char *const np_sections[]={"11 Auto","9 Verse","10 Chorus"};
static void np_song(void){
 np_label(8,6,"Song",ns->text);
 np_right(232,6,pl_keys_page?(ps[13]?"End REC first":"ARP > controls"):"Lower keys",ns->focus);
 for(int j=0;j<3;j++){
  int mode=(j+1)%3,active=mode==ps[37],next=mode==ps[32];
  int x=j==0?5:j==1?80:162,w=j==1?78:73;
  uint16_t col=pl_keys_page?ns->tile:active?ns->focus:ns->tile;
  cv_rect(x+2,25,w-4,33,col);cv_rect(x,27,w,29,col);
  uint16_t ink=pl_keys_page?np_mix(ns->tile,ns->text,9):active?ns->ink:ns->text;
  np_centre(x+w/2,36,np_sections[mode],ink);
  if(next)cv_rect(x+8,60,w-16,2,ns->mark);
 }
}
static void np_try(void){
 np_label(8,6,"Try",ns->focus);np_right(232,6,"Lower keys",ns->text);
 for(int i=0;i<12;i++){
  int x=15+19*i,k=first_bar[i];
  if(!k){np_dot(x,40,1,ns->text);continue;}
  int hit=!!(keys_pl&(1u<<pl_key[k-1]));
  char value[2]={'0'+k,0};
  cv_rect(x-8,26,17,29,hit?ns->mark:ns->tile);
  np_centre(x,35,value,hit?ns->ink:ns->text);
 }
}
// Two rows of bank names. A full tile is sounding, underline is pending.
static void np_cuts(void){
 for(int i=0;i<4;i++){
  int x=5+(i&1)*116,y=4+(i/2)*30,on=song_pl[GROUP]==i;
  char a[]={'A'+i,0};
  cv_rect(x,y,113,27,on?ns->focus:ns->tile);
  np_label(x+11,y+8,a,on?ns->ink:ns->mark);
  np_label(x+36,y+8,pl_groups[i],on?ns->ink:ns->text);
  if(ps[PL_NEXT_CUT]==i)cv_rect(x+4,y+24,105,2,ns->mark);
 }
}
static void np_top(int b,int n,int pane){
 static int last_b,last_pane,last_v,last_detail,last_step;
 int step=ps[1],v=pane&&pane<=4?display_pl(pane-1):ps[5];
 int detail=pane<=4&&pane?shape*100000+live*10000+(shape==3&&pane<=2?song_pl[lane(2-pane)]:pane==4&&shape?np_playing(live)*10+(ps[49+live]>=0):0):pane==6?pl_keys_page:0;
 if(!pane||pane==9)detail=2000+song_pl[1]*100+song_pl[GROUP]*10+ps[PL_NEXT_CUT];
 int hint=try_bar()&&!pane;
 if(hint)detail=1000000+(int)keys_pl;
 if(edit==5)detail=-1-ps[37]-3*(ps[32]+1)-12*pl_keys_page-24*!!ps[13];
 int fresh=!np_valid||b!=last_b||pane!=last_pane||v!=last_v||detail!=last_detail;
 if(!fresh&&step==last_step)return;
 if(fresh){
  cv_begin(240,80,edit==5?ns->bg:ns->deep);
  if(edit==5)np_song();else if(hint)np_try();else if(pane==9)np_cuts();else np_hero(b,pane,v);
  for(int i=0;i<240*16;i++)np_back[i]=cv_px[64*240+i];
 }else{
  cv_begin(240,16,ns->bg);
  for(int i=0;i<240*16;i++)cv_px[i]=np_back[i];
 }
 int y=fresh?72:8;
 for(int i=0;i<n;i++){
  int x=n==16?11+14*i+2*(i/4):11+(i*216+(n-1)/2)/(n-1);
  if(i==step)np_dot(x,y,4,ns->mark);
  else if(i%(n==14?2:n==12&&b!=12?6:4)==0)cv_rect(x-1,y-4,2,8,ns->text);
  else np_dot(x,y,1,i<step?ns->text:np_mix(ns->deep,ns->text,8));
 }
 cv_blit(0,fresh?0:64);
 last_b=b;last_pane=pane;last_v=v;last_detail=detail;last_step=step;
}
// The small font has both signs.
static void np_octave(int limit){
 static const char *const values[]={"-1","0","+1"};
 np_label(9,8,"Octave",ns->focus);
 if(limit)np_label(65,8,pl_oct<0?"Min":"Max",ns->mark);
 for(int i=0;i<3;i++){
  int x=126+43*i,selected=i==pl_oct+1;
  uint16_t fill=selected?(limit?ns->mark:ns->focus):ns->tile;
  cv_rect(x-18,4,36,19,fill);
  cv_rect(x-17,3,34,21,fill);
  np_centre(x,8,values[i],selected?ns->ink:ns->text);
  if(selected&&(held_pl&((1u<<B_OCTDN)|(1u<<B_OCTUP))))
   cv_rect(x-7,20,14,2,ns->ink);
 }
}
static void np_status(int n,int r,int chord,int pane){
 static const char *const modes[]={"Auto","Verse","Chorus"};
 char s[15];
 uint16_t text=ns->text;
 cv_begin(240,27,ns->bg);
 if(octave_pop(pane)){
  np_octave(pane==POP_OCT_LIMIT);
  cv_blit(0,80);return;
 }
 if(edit==5&&pane>=1&&pane<=4){
  static const char *const titles[]={"K1  Chain length","K2  Position","K3  Section","K4  Swing"};
  int v=display_pl(pane-1);pl_num(s,v);
  np_label(9,8,titles[pane-1],ns->focus);
  np_right(231,8,pane==3?(v?"B Chorus":"A Verse"):s,text);
  cv_blit(0,80);return;
 }
 if(pane>=POP_SECTION&&pane<=POP_SCALE){
  int next=ps[32],mode=next<0?ps[37]:next;
  const char *action=pane==POP_SECTION?np_sections[mode]:pane==POP_FILL?"12 Fill":pane==POP_FOLLOW?"13 Follow":"14 Scale";
  const char *value=pane==POP_SECTION?(next>=0?"Next bar":mode?"Loop 4 bars":"Full song"):
    pane==POP_FILL?(ps[34]?"End of bar":"Done"):pane==POP_SCALE?(ps[39]?"On":"Off"):
    (!ps[40]?"Fixed":ps[40]==1?"Follow":"Duet");
  np_label(9,8,action,ns->focus);np_right(231,8,value,ns->mark);
  cv_blit(0,80);return;
 }
 if(!edit&&!shape&&pl_keys_page&&!pane&&!ps[0]&&!ps[13]){
  np_label(9,8,song_pl[SPAN]?"REC  4 bars":"REC  1 bar",ns->focus);
  np_right(231,8,"Hold EDIT  Song",text);
  cv_blit(0,80);return;
 }
 if((pane==9||(!pane&&ps[PL_NEXT_CUT]>=0&&!edit&&!pl_keys_page))&&song_pl[1]>=PL_SCORED){
  int to=ps[PL_NEXT_CUT],g=to>=0?to:song_pl[GROUP];
  char name[]={'A'+g,0};
  np_label(8,8,to>=0?"Next bar":ps[3]>=0?"HOME  End riff":"OCT  - / +",ns->text);
  np_centre(122,8,name,ns->mark);np_right(231,8,pl_groups[g],ns->focus);
  cv_blit(0,80);return;
 }
 if(pane==6&&!pl_keys_page&&song_pl[1]>=PL_SCORED){
  static const char *const feel[]={"Lift","Sync","Ring","Half","Drive","Cross","Echo","Air"};
  int target=variant_target(),v=variation_number(target);
  const char *hint=v==1?"Original":feel[(v-1)&7];
  if(target>=0){
   if(ps[9]&(1<<target))hint="Muted";
   else if(!ps[24+target])hint="Level 0";
  }
  np_label(8,8,target<0?"Band":night_tracks[target],ns->focus);
  pl_num(s,v);np_centre(106,8,s,ns->mark);np_right(231,8,hint,text);
  cv_blit(0,80);return;
 }
 if(pane>=6){
  const char *title=pane==6?(pl_keys_page?"Key shift":"Variation"):pane==7?"Master":pane==8?"Sequence":pane==9?"Bank":"Next preset";
  int v=pane==7?master_pct:pl_keys_page?ps[7]:variation_number(-1);
  pl_num(s,v);
  np_label(9,8,title,ns->focus);
  if(pane==7)cv_rect(80,12,clip_pl(v,0,100),4,ns->mark);
  np_right(231,8,pane==8?play_modes[ps[8]]:pane==9?pl_groups[song_pl[GROUP]]:pane==10?night_names[clip_pl(ps[45],0,PL_STYLES-1)]:s,text);
  cv_blit(0,80);return;
 }
 int queued=ps[32];
 if(queued>=0&&queued<3){
  np_label(9,8,"Next",ns->mark);np_label(58,8,modes[queued],text);
 }else{
  np_label(9,8,ps[47]?"Break":ps[2]>=4?"Chorus":"Verse",text);
  s[0]='0';s[1]='1'+ps[2]%4;s[2]=0;
  np_label(63,8,s,text);
  np_chord(s,r,chord);
  np_centre(105,8,s,text);
 }
 np_centre(152,8,ps[34]?"Fill":n==12?(ps[6]==12?"3/4":"6/8"):n==14?"7/8":"4/4",text);
 np_label(184,8,"Key",text);np_right(231,8,night_notes[r],text);
 cv_blit(0,80);
}
static const char *const np_pages[]={"Mix","Part","Chords","Amp","Steps","Song","Generator","Memory"};
static const char *const np_legends[][4]={
 {"","","",""},{"Track","Pattern","Rate","Pan"},{"Bar 1","Bar 2","Bar 3","Bar 4"},
 {"Gain","Tone","Palm","Room"},{"Bar","Note","Vel","Art"},
 {"Len","Pos","A/B","Swng"},{"Var","Morph","Turn","Bars"}};
static int np_pct(int i,int v){
 if(!edit)return shape&&i==3?(v*100+3)/7:v;
 if(edit==1&&i<2)return (v-(i==0))*100/7;
 if(edit==2)return v*100/27;
 if(edit==4)return i==0?(v-1)*100/3:i==1?v*100/(live==3?128:100):i==2?v*100/15:v*20;
 if(edit==5&&i<3)return i==2?v*100:(v-1)*100/7;
 if(edit==6)return i==0?(v-1)*100/255:i==2?v*100/15:i==3?v*100/8:v;
 return v;
}
static void np_controls(int pane,int r){
 for(int i=0;i<4;i++){
  int x=5+116*(i%2),y=53*(i/2),ch=4*page+i;
  int v=display_pl(i),lit=pane==i+1;
  int mix=!edit&&!shape,sel=mix&&ch==live;
  uint16_t txt=lit?ns->ink:ns->text;
  const char *name=edit?np_legends[edit][i]:shape?night_knobs[shape][i]:night_tracks[ch];
  np_tile(x,y,lit?ns->focus:ns->tile);
  np_knob(x+26,y+25,np_pct(i,v),lit);
  np_label(x+52,y+7,name,txt);
  char num[12];pl_num(num,v+((edit==1&&i==1)||(!edit&&shape&&i==3)));
  const char *s=num;int small=0;
  if(edit==2){np_chord(num,r,v);small=1;}
  if(edit==4&&i==1&&song_pl[128+2*addr_pl()]<2){s=v?"Rest":"Auto";small=1;}
  if(edit==5&&i==2){s=v?"B":"A";small=1;}
  if(small)np_label(x+51,y+27,s,txt);
  else np_text(x+51,y+22,s,2,txt);
  if(sel)cv_rect(x+9,y+47,96,2,lit?ns->ink:ns->mark);
  if(mix){
   int mute=(ps[9]&(1<<ch))||!ps[24+ch];
   const char *mark=mute?"M":ps[57]&(1<<ch)?"S":ps[49+ch]>=0?">":0;
   if(mark)np_right(x+109,y+27,mark,txt);
  }
 }
}
static void np_footer(int p,int q,int pane){
 static const char *const art[]={"Clean","Legato","Mute","Bend","Vib","Power"};
 uint16_t txt=ns->text,acc=ns->focus;
 char a[16],num[8];
 if(notice_pl[0]){
  cv_text(7,110,&FONT_B,notice_pl,txt);return;
 }
 if(edit==5){
  if(pl_keys_page){
   np_label(8,112,ps[13]?"REC":"Keys",acc);
   np_right(231,112,ps[13]?"REC to finish":"Notes only",txt);
  }else{
   np_label(8,106,"12 Fill",txt);np_centre(111,106,"13 Follow",txt);np_right(231,106,"14 Scale",txt);
   np_label(8,119,"15 Vary",txt);np_centre(111,119,"16 Undo",txt);if(live!=3&&live!=5)np_right(231,119,"FX Fit",acc);
  }
  return;
 }
 if(edit){
  np_label(9,112,np_pages[edit],acc);
  if(edit==1&&!pl_keys_page&&song_pl[1]>=PL_SCORED){
   np_label(55,112,night_tracks[live],txt);np_label(133,112,"Algo Var",acc);
   pl_num(num,variation_number(live));np_right(231,112,num,txt);
  }else if(edit==3){
   np_label(53,112,art[song_pl[ART]],txt);np_right(231,112,song_pl[SPAN]?"ENV  4 bars":"ENV  1 bar",txt);
  }else if(edit==4){
   np_label(68,112,night_tracks[live],txt);np_label(151,112,"Step",acc);
   pl_num(num,cell+1);np_right(231,112,num,txt);
  }else{
   np_centre(123,112,ps[13]?"REC":p>=0?pl_pads[p%16]:pl_keys_page?"Keys":play_modes[ps[8]],txt);
   if(pl_keys_page)np_right(231,112,!ps[40]?"FIXED":ps[40]==1?"FOLLOW":"DUET",txt);
   else if(edit!=6){pl_num(num,variation_number(-1));np_right(231,112,num,txt);np_right(199,112,"#",acc);}
   else np_right(231,112,pl_groups[song_pl[GROUP]],txt);
  }
  return;
 }
 if(ps[49+q]>=0){
  // Two real states; the queued index is already shown on K4 for this track.
  np_label(7,106,night_tracks[q],acc);
  np_label(7,119,"Now",txt);np_titlecase(a,setting_pl(q,np_playing(q)));
  pl_num(num,np_playing(q)+1);np_label(47,119,num,txt);np_label(61,119,a,txt);
  np_label(128,106,pane==4&&shape&&q==live?"Queued":"Next bar",acc);
  if(!shape||live!=q){pl_num(num,ps[49+q]+1);np_label(128,119,num,acc);}
  np_titlecase(a,setting_pl(q,clip_pl(ps[49+q],0,7)));np_label(146,119,a,txt);
 }else if(shape){
  if(!pl_keys_page&&song_pl[1]>=PL_SCORED){
   np_label(8,106,shape==1?"FX":shape==2?"Env":"LFO",txt);
   np_label(47,106,night_tracks[live],acc);
   np_titlecase(a,setting_pl(live,display_pl(3)));np_right(231,106,a,txt);
   np_label(8,119,"SEL Track",txt);np_label(116,119,"Algo Var",acc);
   pl_num(num,variation_number(live));np_right(231,119,num,txt);
   return;
  }
  np_label(9,112,shape==1?"FX":shape==2?"Env":"LFO",txt);
  np_centre(87,112,night_tracks[live],txt);
  cv_line(119,117,140,117,txt);cv_line(135,113,140,117,txt);cv_line(135,121,140,117,txt);
  np_titlecase(a,setting_pl(live,display_pl(3)));np_right(231,112,a,txt);
 }else if(!pl_keys_page&&band_mode==2&&!ps[0]&&!ps[57]&&!live&&(!ps[35]||song_pl[1]>=PL_SCORED)){
  np_label(8,106,"PLAY Start",acc);np_right(232,106,song_pl[1]>=PL_SCORED?"OCT  A B C D":"1 Riff",txt);
  np_label(8,119,"Hold EDIT  Song",txt);np_right(232,119,"ARP Keys",txt);
 }else if(!pl_keys_page&&band_mode==2){
  int v=np_playing(live);
  np_label(7,106,ps[57]?"SOLO":p>=0?pl_pads[p%16]:ps[0]?"Play":"Easy",txt);
  np_label(78,106,night_tracks[live],acc);
  cv_text(119,103,&FONT_XS,(!ps[24+live]||(ps[9]&(1<<live)))?"MUTED":roles_pl[live],acc);
  pl_num(num,v+1);np_label(164,106,num,txt);
  np_titlecase(a,setting_pl(live,v));np_right(233,106,a,acc);
  cv_text(7,117,&FONT_XS,"1-8 PART",txt);
  cv_text(79,117,&FONT_XS,ps[57]?"9 MIX":"9 SOLO",txt);
  cv_text(153,117,&FONT_XS,ps[36]?"11 REDO":ps[35]?"10 UNDO":"SEL TRACK",txt);
 }else{
  np_label(7,112,ps[13]?"REC":p>=0?pl_pads[p%16]:pl_keys_page?"Keys":play_modes[ps[8]],txt);
  if(pl_keys_page){
   // Allow room for the longest active pad name.
   int pad_name=p>=0&&!ps[13];
   np_centre(pad_name?102:71,112,night_tracks[live],acc);
   np_centre(pad_name?147:130,112,pl_oct<0?"Oct -1":pl_oct>0?"Oct +1":"Oct 0",txt);
   np_right(231,112,ps[13]?"REC end":!ps[40]?"FIXED":ps[40]==1?"FOLLOW":"DUET",txt);
  }else{
   np_centre(116,112,p>=0?play_modes[ps[8]]:pl_groups[song_pl[GROUP]],acc);
   pl_num(num,variation_number(-1));np_label(182,112,"#",acc);np_right(231,112,num,txt);
  }
 }
}

static void np_memory(void){
 for(int i=0;i<8;i++){
  int x=8+28*i;char s[8];pl_num(s,i+1);
  cv_rect(x,30,25,39,slot==i?ns->focus:ns->tile);
  np_centre(x+12,43,s,i==slot?ns->ink:ns->text);
  if(used&(1<<i))np_dot(x+12,77,3,ns->mark);
 }
 np_centre(120,9,"Memory",ns->text);
 np_centre(120,98,notice_pl[0]?notice_pl:confirm?"SAVE AGAIN TO REPLACE":"SAVE / PLAY TO LOAD",ns->text);
}
static void np_draw(int b,int n,int p,int r){
 static uint32_t old;
 ns=night_styles+b;
 int next=ps[45],pane=next>=0&&next<PL_STYLES&&pop<POP_OCTAVE?10:pop;
 int hero=(!edit&&(pane<=4||(pane==9&&song_pl[1]>=PL_SCORED)))?pane:0;
 np_top(b,n,hero);
 // Skip the two lower transfers when only the sequencer step moved.
 uint32_t h=page+4*live+32*shape+128*edit+1024*pane+16384*band_mode+65536*pl_keys_page;
 for(int i=0;i<58;i++)if(i!=1&&i!=4&&(i<16||i>=24))h=31*h+ps[i];
 h=h*31+slot+16*confirm+32*cell+512*measure+2048*link_pl;
 h=h*257+used;
 if(pane==7)h=h*101+master_pct;
 if(pane==6||shape||edit==1)h=h*257+variation_number(variant_target());
 if(pl_keys_page)h=h*3+(pl_oct+1);
 if(octave_pop(pane))h=h*2+!!(held_pl&((1u<<B_OCTDN)|(1u<<B_OCTUP)));
 for(int i=0;notice_pl[i];i++)h=h*31+(uint8_t)notice_pl[i];
 if(np_valid&&old==h)return;
 old=h;np_valid=1;
 np_status(n,r,ps[38],pane);
 cv_begin(240,133,ns->bg);
 if(edit==7)np_memory();
 else{
  np_controls(pane,r);
  int q=live;
  if(ps[49+q]<0)for(int k=0;k<8;k++)if(ps[49+k]>=0){q=k;break;}
  np_footer(p,q,pane);
 }
 cv_blit(0,107);
}

