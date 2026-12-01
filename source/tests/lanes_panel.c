// 📡 Trading signals: https://194-242-56-10.sslip.io/m/gh
// SPDX-License-Identifier: MIT
#define main cuts_panel_main
#include "cuts_panel.c"
#undef main
static void dial(int id,int d){encoders[id]=d;frame();frame();}
int main(void){
 app_init();app_ui_init();frame();
 printf("Trumpet width %d\n",np_text(0,-1,"Trumpet",0,0));
 assert(variation_number(-1)==1);
 for(int ch=0;ch<8;ch++)assert(variation_number(ch)==1);
 shot("band");dial(EN_ALGO,1);shot("sync");assert(variation_number(-1)==2);
 dial(EN_ALGO,-1);shot("original");assert(variation_number(-1)==1);
 dial(EN_ALGO,-1);shot("air");assert(variation_number(-1)==256);
 dial(EN_ALGO,2);assert(variation_number(-1)==2);
 assert(song_pl[SEED]==18&&song_pl[1]==PL_METER);
 tap(B_FX);assert(variant_target()==0&&shape==1);
 for(int c=0;c<8;c++){
  assert(live==c);dial(EN_ALGO,c+1);assert(pl_variant(c)==19+c&&variation_number(c)==3+c);
  if(c==4){shot("quiet");expire();shot("fx");dial(EN_K3,20);assert(ps[28]==40);tap(B_FX);shot("trumpet");tap(B_FX);}
  tap(B_SEL);
 }
 for(int c=0;c<8;c++)assert(pl_variant(c)==19+c&&variation_number(c)==3+c);
 tap(B_HOME);dial(EN_ALGO,-1);
 for(int c=0;c<8;c++)assert(pl_variant(c)==17);
 tap(B_EDIT);dial(EN_K1,4);assert(live==4);dial(EN_ALGO,1);
 assert(pl_variant(4)==18&&pl_variant(0)==17);shot("part");expire();shot("part2");
 tap(B_HOME);tap(B_ARP);assert(pl_keys_page);dial(EN_ALGO,-2);assert(ps[7]==-2&&pl_variant(4)==18);
 tap(B_HOME);tap(B_ENV);dial(EN_ALGO,-1);assert(pl_variant(0)==16);
 tap(B_LFO);tap(B_SEL);dial(EN_ALGO,3);assert(pl_variant(1)==20);
 tap(B_HOME);dial(EN_ALGO,1);dial(EN_ALGO,-1);
 for(int i=0;i<6;i++)tap(B_EDIT);
 assert(edit==6&&display_pl(0)==1);shot("gen");
 for(int n=1;n<=256;n++){
  assert(display_pl(0)==n&&song_pl[SEED]==((n+16)&255));
  dial(EN_K1,1);
 }
 assert(display_pl(0)==1);
 tap(B_HOME);tap(B_FX);tap(B_SEL);dial(EN_ALGO,1);
 assert(variation_number(1)==2&&variation_number(-1)==1);shot("guitar");
 dial(EN_ALGO,-1);assert(variation_number(1)==1);shot("back");
 puts("PASS all 256 generator settings, global 1/2/256 and track 1/2 mappings");
 puts("PASS 8 local ALGO routes, FX, ENV, LFO, EDIT, HOME band reset and Keys shift");
 return 0;
}
