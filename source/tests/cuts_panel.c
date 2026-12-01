// free signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
// Host panel. Mock clock, controls, platform fonts and LED registers.
// All step, part, play, recording and LCD paths are the real app and engine.
// Optional CAPTURE=1 writes PPM snapshots to an existing screens/ folder.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum {OBJ_SETTINGS,OBJ_SONG};
enum {B_FX,B_SEL,B_ENV,B_LFO,B_EDIT,B_GLO,B_HOME,B_SAVE,B_ARP,B_SEQ,B_PLAY,B_REC,B_OCTDN,B_OCTUP};
enum {EN_SELECT,EN_ALGO,EN_PRESET,EN_K1,EN_K2,EN_K3,EN_K4};
static uint32_t ms=1000,bits,keys; static int encoders[7];
static uint32_t plat_buttons(void){return bits;}
static uint32_t plat_keys(void){return keys;}
static uint32_t plat_ms(void){return ms;}
static int plat_master(void){return 2048;}
static unsigned plat_cpu_pct(void){return 0;}
static int plat_enc(int i){int a=encoders[i];encoders[i]=0;return a;}
static int plat_store_load(int i,void*d,int n){return 0;}
static int plat_store_save(int i,const void*d,int n){assert(0);return 0;}
static uint32_t bright,medium,glow,midbuttons;
static void plat_lights(uint32_t a,uint32_t b,uint32_t c,uint32_t d,int e){bright=b;glow=d;}
static void plat_lights_mid(uint32_t a,uint32_t b){midbuttons=a;medium=b;}
#define C_WHITE 65535
#define RGB(r,g,b) ((((r)>>3)<<11)|(((g)>>2)<<5)|((b)>>3))
static const int FONT_B=1,FONT_L=2,FONT_XS=3;
static int legacy;
static void cv_text(int x,int y,const int *f,const char*s,uint16_t c){legacy++;}
static unsigned cv_w,cv_h; static uint16_t cv_px[240*133],lcd[240*240];
static uint16_t swap16(uint16_t a){return __builtin_bswap16(a);}
static void cv_begin(int w,int h,uint16_t c){assert(w>0&&h>0&&w<=240&&h<=133);cv_w=w;cv_h=h;for(int i=0;i<w*h;i++)cv_px[i]=swap16(c);}
static void cv_pset(int x,int y,uint16_t c){if((unsigned)x<cv_w&&(unsigned)y<cv_h)cv_px[y*cv_w+x]=swap16(c);}
static void cv_rect(int x,int y,int w,int h,uint16_t c){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)cv_pset(i,j,c);}
static void cv_line(int x,int y,int x1,int y1,uint16_t c){
 int dx=abs(x1-x),sx=x<x1?1:-1,dy=-abs(y1-y),sy=y<y1?1:-1,err=dx+dy;
 for(;;){cv_pset(x,y,c);if(x==x1&&y==y1)break;int z=err*2;if(z>=dy){err+=dy;x+=sx;}if(z<=dx){err+=dx;y+=sy;}}
}
static int redraw;
static void cv_blit(int x,int y){assert(x>=0&&y>=0&&x+cv_w<=240&&y+cv_h<=240);for(int j=0;j<cv_h;j++)memcpy(lcd+(y+j)*240+x,cv_px+cv_w*j,2*cv_w);redraw+=y==80;}
#include "../firmware/app.c"
static void frame(void){ms+=6;app_frame();int32_t a[512];app_render(a,256,4096);app_frame();}
static void tap(int button){bits=1u<<button;frame();bits=0;frame();}
static unsigned hash(int y,int lines){unsigned r=0;for(int i=240*y;i<240*(y+lines);i++)r=r*31u+lcd[i];return r;}
static void shot(const char *name){
 if(!getenv("CAPTURE"))return; printf("%s %u %u %u\n",name,bright,medium,glow);
 char path[128];snprintf(path,sizeof path,"screens/%s.ppm",name);FILE *out=fopen(path,"wb");assert(out);fprintf(out,"P6\n240 240\n255\n");
 for(int i=0;i<240*240;i++){uint16_t s=swap16(lcd[i]);fputc(((s>>11)&31)*255/31,out);fputc(((s>>5)&63)*255/63,out);fputc((s&31)*255/31,out);}fclose(out);
}
static uint32_t key(int k){return 1u<<pl_key[k-1];}
static void press(int k){keys=key(k);frame();keys=0;frame();}
static void expire(void){ms+=1500;frame();}
static void to_song(void){bits=1u<<B_EDIT;frame();assert(edit==1);ms+=600;frame();bits=0;frame();assert(edit==5);}

int main(void){
 app_init();app_ui_init();frame();
 FILE *out=getenv("CAPTURE")?fopen("decoded.raw","wb"):NULL;
 encoders[EN_PRESET]=-1;frame();assert(ps[6]==15);
 encoders[EN_PRESET]=1;frame();assert(ps[6]==0);
 for(int i=0;i<PL_STYLES;i++){
  if(i){encoders[EN_PRESET]=1;frame();}
  assert(ps[6]==i&&song_pl[GROUP]==0&&cover_pl==i);
  char id[32];snprintf(id,sizeof id,"cover%02d",i+1);shot(id);
  for(int j=0;j<4;j++){
   assert(np_text(0,-1,pl_groups[j],0,0)<=72);
   tap(B_OCTUP);assert(song_pl[GROUP]==((j+1)&3)&&!pl_oct);
   if(!j){snprintf(id,sizeof id,"cuts%02d",i+1);shot(id);}
   expire();
  }
  tap(B_ARP);tap(B_OCTDN);assert(pl_oct==-1&&song_pl[GROUP]==0);
  tap(B_OCTUP);tap(B_ARP);assert(pl_oct==0&&!pl_keys_page);
  tap(B_PLAY);assert(ps[0]);tap(B_OCTDN);assert(ps[PL_NEXT_CUT]==3&&song_pl[GROUP]==0);
  if(i==12)shot("pending");tap(B_OCTUP);assert(ps[PL_NEXT_CUT]==-1);
  tap(B_OCTUP);for(int j=0;ps[PL_NEXT_CUT]>=0&&j<900;j++)frame();
  assert(song_pl[GROUP]==1&&ps[PL_NEXT_CUT]==-1);tap(B_PLAY);tap(B_OCTDN);expire();
  if(out){cv_begin(240,80,0);pl_image(i);fwrite(cv_px,2,240*80,out);}
 }
 if(out)fclose(out);
 puts("PASS 16 covers, text, OCT, cue wrap, queue and cancellation, Keys");
}
