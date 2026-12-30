#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "crossing.h"
#include "shoal_step.h"
static void simulate(Shoal*g,int n,int x,int z,u32 pad){
 for(int i=0;i<n;i++)sqStep(g,x,z,pad,i==0?pad:0,0);
}
static void showPose(Shoal*g){
 printf("pose x=%d z=%d y=%d mode=%d on=%d flags=%d stage=%d\n",g->x,g->z,g->y,g->mode,g->on,g->flags,g->stage);
}
int main(void){
 setbuf(stdout,0);
 Shoal g;sqReset(&g,0);
 simulate(&g,47,0,0,8192);assert(g.y==-175);
 simulate(&g,39,0,0,32768);assert(g.y==-11);
 simulate(&g,60,-4,0,0);simulate(&g,25,0,4,0);assert(g.mode==SQ_HANG&&g.on==1);
 simulate(&g,24,0,0,16384);assert(g.mode==SQ_WATER);
 simulate(&g,12,0,4,0);assert(g.mode==SQ_HANG&&g.on==1);
 simulate(&g,17,0,0,32768);assert(g.on==1&&g.mode==SQ_RUN);
 simulate(&g,22,0,5,0);
 simulate(&g,32,0,5,32768);showPose(&g);assert(g.on==2);
 simulate(&g,24,0,5,0);assert(g.flags==1);
 simulate(&g,12,0,-5,0);simulate(&g,15,0,5,0);assert(g.spark==0);
 simulate(&g,6,0,5,0);simulate(&g,32,0,5,32768);showPose(&g);assert(g.on==3);
 assert(g.mode==SQ_HANG);simulate(&g,17,0,0,32768);simulate(&g,21,0,5,0);simulate(&g,32,0,5,32768);showPose(&g);assert(g.on==4);
 simulate(&g,5,0,5,0);simulate(&g,19,0,5,32768);showPose(&g);
 simulate(&g,15,0,0,0);assert(g.on==5);
 simulate(&g,16,0,5,0);assert(g.flags==3);
 simulate(&g,48,-5,0,0);simulate(&g,21,0,0,0);
 assert(g.mode==SQ_WATER&&g.stage==6);simulate(&g,360,0,-4,0);
 simulate(&g,37,0,-5,32768);simulate(&g,41,0,-5,0);showPose(&g);
 assert(g.done&&g.flags==3);
 sqReset(&g,1);simulate(&g,40,5,0,0);assert(!g.flags&&g.mode==SQ_WATER);
 sqReset(&g,0);assert(!g.flags&&!g.done);
 assert(sqSolid(380,479,-54)&&!sqSolid(380,0,-45)&&sqSolid(380,0,-170));
 printf("Dive, ascent, ledge grab, release, three rafts, two steps, pickups, beach and reset passed\n");
 unsigned v=9;
 for(int k=0;k<50000;k++){
  if(k%2300==0)sqReset(&g,k%3==0);
  v=v*1664525u+1013904223u;
  sqStep(&g,(int)(v%13)-6,(int)(v/17%13)-6,v,v&0x010000?0:v,0);
  assert(abs_i(g.x)<=615&&g.z<=1360&&g.z>=-738&&g.y>=-175&&g.y<=260&&g.on<=6);
 }
 printf("50000 further mixed input ticks in bounds\n");
}
