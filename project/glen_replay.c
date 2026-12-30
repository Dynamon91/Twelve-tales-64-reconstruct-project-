#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "glen_schedule.h"
static void load(char*path,Pixel*dst,int limit){
 FILE*f=fopen(path,"rb");assert(f);
 int n=fread(dst,2,limit,f);assert(feof(f));fclose(f);
 for(int i=0;i<n;i++)dst[i]=__builtin_bswap16(dst[i]);
}
int main(void){
 load("glen.bin",hostRoute,120864);load("lines.bin",glText,80896);
 Glen g;glReset(&g);int next=g.f;
 static Pixel out[57600];
 FILE*all=fopen("glen_motion.csv","w");
 fprintf(all,"frame,x,z,h,face,stage,attack,hit_count,ammunition,line,scheduled_display\n");
 fprintf(stderr,"frame,x,z,h,face,stage,attack,hit_count,ammunition,line\n");
 for(int t=73176;t<=77307;t++){
  assert(t==g.f);
  fprintf(all,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",t,g.x,g.z,g.h,g.face,g.stage,g.move,g.broken,g.ammo,glLine(&g),t==next);
  if(t==next){
   glDraw(&g,out);fwrite(out,2,57600,stdout);
   fprintf(stderr,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",t,g.x,g.z,g.h,g.face,g.stage,g.move,g.broken,g.ammo,glLine(&g));
   next=glNext(t);
  }
  if(!g.done)glStep(&g,0,0,0,1);
 }
 fclose(all);
 assert(g.done&&g.stage==8&&g.hitCount==7&&g.ammo==4);
}
