// 📡 Signals → https://194-242-56-10.sslip.io/m/gh
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../firmware/engine.c"
int main(void){
 unsigned char before[SIZE_PL],after[SIZE_PL];
 float x[512];int cases=0;
 for(int style=0;style<12;style++)for(int sec=0;sec<2;sec++)for(int ch=0;ch<8;ch++)for(int dest=0;dest<8;dest++){
  pl_init(44100);pl_command(PL_NEW,style,0);pl_command(PL_SECTION,1+sec,0);
  S[VAR+8*sec+ch]=(dest+3)%8;
  S[pos(4*sec,0,7)]=61;S[pos(4*sec,0,7)+1]=96;
  pl_command(PL_PAD,0,0);pl_render(x,256);
  memcpy(before,S,SIZE_PL);assert(pl_valid(before));
  int start=step;memcpy(after,before,SIZE_PL);after[VAR+8*sec+ch]=dest;
  pl_command(PL_SWAP,ch,dest);assert(!memcmp(S,after,SIZE_PL));
  pl_command(PL_SOLO,1<<ch,0);assert(pl_status(57)==1<<ch);pl_command(PL_SOLO,0,0);
  pl_command(PL_UNDO,-1,0);assert(!memcmp(S,before,SIZE_PL));
  pl_command(PL_UNDO,1,0);assert(!memcmp(S,after,SIZE_PL));
  assert(active&&step==start&&bar==sec*4&&pad==0);cases++;
 }
 printf("%d live swaps: only the targeted section/part byte changed. Solo, undo, redo, active transport and user note OK.\n",cases);
}
