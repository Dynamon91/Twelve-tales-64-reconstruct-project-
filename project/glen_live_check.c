#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
static void walk(Glen*g,int x,int z){
 for(int i=0;i<500&&(g->x!=x||g->z!=z);i++)
  glStep(g,clamp(x-g->x,-5,5),clamp(z-g->z,-5,5),0,0);
 assert(g->x==x&&g->z==z);
}
static void until(Glen*g,int f){
 for(int i=0;i<1600&&g->f<f;i++)glStep(g,0,0,0,0);
 assert(g->f>=f);
}
static void idle(Glen*g,int ticks){
 for(int i=0;i<ticks;i++)glStep(g,0,0,0,0);
}
static void stomp(Glen*g){
 glStep(g,0,0,32768,0);idle(g,9);
 assert(g->h>0);
 glStep(g,0,0,8192,0);idle(g,17);
 assert(!g->h);
}
int main(void){
 Glen g;glReset(&g);
 idle(&g,430);assert(!g.stage&&g.f==73488);
 walk(&g,0,1000);assert(g.stage==1&&g.water);
 until(&g,73621);assert(g.stage==2);
 idle(&g,550);assert(!g.visit&&!g.broken);
 walk(&g,-160,1390);until(&g,73964);
 glStep(&g,0,0,16384,0);idle(&g,16);assert(!g.broken);
 walk(&g,-245,1455);stomp(&g);assert(!g.broken);
 glStep(&g,0,0,16384,0);assert(g.broken==1);
 walk(&g,160,1480);until(&g,74375);
 walk(&g,232,1520);glStep(&g,0,0,16384,0);idle(&g,16);
 assert(g.broken==1);stomp(&g);assert(g.broken==2);
 walk(&g,340,1685);until(&g,75280);
 walk(&g,223,1775);glStep(&g,0,0,32768,0);idle(&g,8);
 glStep(&g,0,0,16384,0);idle(&g,20);assert(g.broken==3);
 walk(&g,-279,1720);until(&g,76056);
 for(int i=3;i<6;i++){
  walk(&g,glObjectives[i][0],glObjectives[i][1]);idle(&g,20);
  glStep(&g,1,0,16384,0);assert(g.broken==i+1);
 }
 walk(&g,120,1220);assert(g.stage==6);stomp(&g);assert(g.stage==7);
 idle(&g,55);walk(&g,65,1245);int ammo=g.ammo;assert(ammo==1);
 walk(&g,50,1234);walk(&g,65,1245);assert(g.ammo==ammo);
 walk(&g,0,1100);until(&g,77307);assert(g.done&&g.broken==7);
 glReset(&g);assert(!g.broken&&!g.ammo&&!g.stage&&!g.done);
 printf("Live input stepper reached gift. Waits, out-of-range attacks, wrong moves, four lessons, crate, pickup reuse and reset passed.\n");
 unsigned seed=1357;
 for(int k=0;k<20000;k++){
  seed=seed*1664525u+1013904223u;
  if(k%2000==0){glReset(&g);g.stage=k/2000%8;g.z=1060;g.broken=g.stage<3?0:g.stage<6?g.stage-2:g.stage;g.f=g.stage==0?73176:g.stage==1?73489:strikes[g.broken==7?6:g.broken]-4;}
  glStep(&g,(int)(seed%11)-5,((int)(seed>>9)%11)-5,seed&0xe000,0);
  assert(g.x<=454&&g.x>=-454&&g.z>=0&&g.z<=1880&&g.h>=0&&g.stage<=8);
 }
 puts("20000 mixed input ticks in bounds");
}
