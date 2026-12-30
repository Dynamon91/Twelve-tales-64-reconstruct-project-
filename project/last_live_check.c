#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "crossing.h"
#include "shoal.h"
#include "last_step.h"
static void go(Last*g,int n,int dx,int dz,int pad){
 for(int i=0;i<n;i++)fnStep(g,dx,dz,pad,i==0?pad:0,0);
}
static void where(Last*g){
 printf("area=%d x=%d z=%d h=%d f=%d crates=%d\n",g->area,g->x,g->z,g->h,g->f,g->broken);
}
static void until(Last*g,int z,int speed,int max){
 int area=g->area;
 for(int i=0;i<max&&g->area==area&&(speed>0?g->z<z:g->z>z);i++)go(g,1,0,speed,0);
}
static void hit(Last*g,int k){
 int dx=fnCrate[k][0]-g->x,dz=fnCrate[k][1]-g->z;
 assert(abs_i(dx)<=69&&abs_i(dz)<=69);
 go(g,1,clamp(dx,-5,5),clamp(dz,-5,5),16384);
 go(g,15,0,0,0);
 where(g);assert(g->broken&(1<<k));
}
int main(void){
 setbuf(stdout,0);
 Last g;fnReset(&g,0);
 go(&g,30,0,0,0);assert(g.f==FN_START);
 go(&g,14,5,0,0);until(&g,2230,5,500);where(&g);assert(g.area==FZ_DOOR);
 go(&g,325,0,5,0);assert(g.z==1401&&g.phase&&g.area==FZ_DOOR);
 go(&g,25,0,0,16384);assert(g.area==FZ_DOOR);
 until(&g,530,-5,225);where(&g);assert(g.area==FZ_HIVE);
 go(&g,160,0,5,0);assert(g.z<680);
 go(&g,24,5,0,0);until(&g,1170,5,131);assert(g.bee);
 until(&g,2100,5,220);where(&g);assert(g.area==FZ_BRIDGE);
 go(&g,200,0,5,0);go(&g,41,-5,0,0);assert(g.area==FZ_SWIM);
 go(&g,37,0,-4,8192);assert(g.h<-140);
 go(&g,42,0,-4,32768);go(&g,222,0,-4,0);where(&g);
 assert(g.z<=-350&&g.area==FZ_SWIM);
 go(&g,38,0,-5,32768);
 until(&g,-680,-5,80);where(&g);assert(g.area==FZ_PAD);
 until(&g,1540,5,340);assert(g.bounce&&g.h>0);
 until(&g,2600,5,251);assert(g.z<2600);
 go(&g,39,-5,0,0);until(&g,2900,5,100);go(&g,39,5,0,0);until(&g,3540,5,166);
 where(&g);assert(g.area==FZ_ROOM);
 // Spin beside the two left crates, one containing the final gift.
 go(&g,24,-5,0,0);go(&g,25,0,5,0);go(&g,12,-5,0,0);hit(&g,3);
 go(&g,35,5,0,0);go(&g,47,0,5,0);go(&g,31,5,0,0);hit(&g,0);
 go(&g,25,5,0,0);go(&g,15,0,5,0);hit(&g,2);
 go(&g,32,0,5,0);hit(&g,1);
 go(&g,62,0,0,0);assert(g.area==FZ_LEAVES);
 go(&g,2000,0,0,0);assert(g.f==FN_END&&g.done);
 fnReset(&g,FZ_ROOM);assert(!g.broken&&!g.done);
 go(&g,28,5,0,0);go(&g,54,0,5,0);go(&g,31,0,3,32768);
 where(&g);assert(g.on==1&&g.h==91);
 go(&g,13,0,0,32768);go(&g,12,0,0,16384);assert(g.broken&1);
 puts("Live traversal, door refusal, hive collision, swimming, beach, bounce, grate, barn, spin, climb, aerial break, book and end passed");
 fnReset(&g,FZ_ROOM);
 go(&g,28,5,0,0);go(&g,76,0,5,0);
 assert(g.z< -64&&g.z>=-69&&g.broken==0);
 int preX=g.x,preZ=g.z;
 go(&g,1,0,0,16384);
 assert(g.broken==1&&g.x==preX&&g.z==preZ);
 puts("Stationary spin beside first crate passed");
 unsigned seed=35;
 for(int i=0;i<60000;i++){
  if(i%2000==0)fnReset(&g,(i/2000)%7);
  seed=seed*1664525u+1013904223u;
  fnStep(&g,(int)(seed%13)-6,(int)((seed>>5)%13)-6,seed,(seed&7)?0:seed,0);
  assert(g.area<=7&&g.f<=FN_END&&g.z<=3580&&g.z>=-738&&abs_i(g.x)<=615&&g.h>=-175&&g.h<=260);
 }
 puts("60000 additional mixed input ticks passed");
}
