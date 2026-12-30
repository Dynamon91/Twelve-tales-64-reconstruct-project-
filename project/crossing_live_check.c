#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "crossing.h"
static void moveTicks(Crossing*g,int n,int dx,int dz,int pad,int edge){
 for(int i=0;i<n;i++)crStep(g,dx,dz,pad,i?0:edge,0);
}
int main(void){
 Crossing g;
 crReset(&g,0);
 moveTicks(&g,1450,0,0,0,0);
 assert(g.gift&&g.stage==1&&g.f==CR_TALK-1&&!g.lesson);
 moveTicks(&g,54,0,5,0,0);
 assert(g.stage==2);
 int z=g.z;
 moveTicks(&g,35,5,5,0,32768);
 assert(g.z==z&&g.x==0&&!g.h);
 moveTicks(&g,860,0,0,0,0);assert(g.stage==3&&g.lesson&&g.f==CR_PIER-1);
 moveTicks(&g,20,0,5,0,32768);assert(g.h);
 moveTicks(&g,10,-5,0,0,16384);assert(g.spin&&!g.h);
 moveTicks(&g,391,0,5,0,0);assert(g.stage==4&&g.stolen&&g.gift);
 moveTicks(&g,271,0,0,0,0);assert(g.stage==5&&g.f==CR_WET-1);
 moveTicks(&g,38,5,0,0,0);assert(g.wet&&g.x>101&&g.depth==5);
 moveTicks(&g,118,0,0,0,0);assert(g.stage==6&&g.f==CR_UNDER-1);
 moveTicks(&g,85,0,0,8192,0);assert(g.stage==7&&g.depth==184);
 moveTicks(&g,156,0,4,0,0);
 moveTicks(&g,1001,0,0,0,0);assert(g.f==CR_LAST-1);
 moveTicks(&g,58,0,0,32768,0);assert(g.f==CR_LAST&&g.depth<=34);
 crReset(&g,1);
 assert(!g.wet&&!g.stolen&&g.lesson&&g.stage==3);
 moveTicks(&g,30,0,5,0,0);assert(g.stage==4&&!g.stolen);
 moveTicks(&g,11,0,0,0,0);assert(g.stolen);
 moveTicks(&g,125,-5,0,0,0);assert(g.stage==5);
 moveTicks(&g,50,-5,0,0,0);assert(g.wet&&g.x<0);
 moveTicks(&g,80,0,0,8192,0);assert(g.stage==7);
 assert(!crClear(-79,3702,60)&&!crClear(79,3702,60));
 assert(!crClear(-184,3410,95)&&crClear(-184,3410,74));
 assert(!crClear(298,3755,102)&&crClear(298,3755,98));
 crReset(&g,0);assert(!g.stolen&&!g.gift&&!g.wet&&!g.lesson&&g.f==CR_FIRST);
 puts("Waiting, jump and spin, two-way entry, gift loss at the bridge, constrained diving, return to surface and reset passed");
 static Pixel pixels[57600];
 unsigned rnd=197;int n=0;
 for(int k=0;k<20000;k++){
  if(k%500==0){
   crReset(&g,1);
   if(k%1500==0){g.f=78290;g.z=1202;g.stage=1;}
   else if(k%1500==500){g.stage=7;g.wet=1;g.f=79606;g.depth=142;g.z=3680;g.x=214;}
  }
  rnd=rnd*1103515245u+12345u;
  crStep(&g,(int)(rnd%13)-6,(int)((rnd>>6)%13)-6,rnd,(rnd>>12)&0xc000,0);
  assert(abs_i(g.x)<=440&&g.z<=4650&&g.z>=1020&&g.depth<=184&&g.h>=0);
  if(k%47==0){crDraw(&g,pixels);n++;}
 }
 printf("20000 mixed input ticks and %d extra camera checks passed\n",n);
}
