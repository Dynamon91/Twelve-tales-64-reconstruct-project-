#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <stdlib.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "crossing.h"
#include "shoal.h"
static void load(char*path,Pixel*dst,int limit){
 FILE*f=fopen(path,"rb");assert(f);
 int n=fread(dst,2,limit,f);assert(feof(f));fclose(f);
 for(int i=0;i<n;i++)dst[i]=__builtin_bswap16(dst[i]);
}
#include "last_play.h"
static void display(Last*g,Pixel*out,int timed){
 for(int i=0;i<57600;i++)out[i]=0xf83e;
 if(g->area!=FZ_LEAVES)fnDraw(g,out,timed);
 else{
  int k=fnPage[fnPageAt(g->f)][1];
  if(k==-999)fnPageDraw(out,k,NULL);
  else if(k<0){
   FILE*fp=fopen("reward.bin","rb");assert(fp);
   fseek(fp,(-k-1)*120320,SEEK_SET);assert(fread(out,2,57600,fp)==57600);
   for(int i=0;i<57600;i++)out[i]=__builtin_bswap16(out[i]);
   fclose(fp);
  }else{
   Pixel p[FN_BYTES/2];
   FILE*fp=fopen("finalbook.bin","rb");assert(fp);
   fseek(fp,k*FN_BYTES,SEEK_SET);assert(fread(p,1,FN_BYTES,fp)==FN_BYTES);
   for(int i=0;i<256;i++)p[i]=__builtin_bswap16(p[i]);
   fnPageDraw(out,k,p);fclose(fp);
  }
 }
 for(int i=0;i<57600;i++)if(out[i]==0xf83e){
  fprintf(stderr,"Gap at frame %d pixel %d,%d\n",g->f,i%320,i/320);abort();
 }
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 static Pixel out[57600];Last g;fnReset(&g,0);
 int next=FN_START,n=0;
 FILE*a=argc==1?fopen("last_schedule.csv","w"):NULL,*b=argc==1?fopen("last_motion.csv","w"):NULL;
 if(a)for(int i=0;i<2;i++)fprintf(i?a:b,"frame,area,x,z,height,heading,yaw,broken_mask,bee,spin,display\n");
 for(int f=FN_START;f<=FN_END;f++){
  assert(g.f==f);
  if(a)for(int j=0;j<1+(f==next);j++)
   fprintf(j?a:b,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",f,g.area,g.x,g.z,g.h,g.face,g.yaw,g.broken,g.bee,g.spin,f==next);
  if(f==next||argc>1)display(&g,out,1);
  if(f>=92906)assert(!(g.broken&2));
  if(f==next){
   if(a)assert(fwrite(out,2,57600,stdout)==57600);
   n++;next=fnNext(f);assert(next>f);
  }
  fnStep(&g,0,0,0,0,1);
 }
 assert(g.done&&g.broken==13&&g.f==FN_END&&next==FN_END+1);
 if(a){fclose(a);fclose(b);}
 fprintf(stderr,"8157 ticks, %d views and three timed crate breaks. Last source frame %d\n",n,g.f);
 if(argc>1){
  unsigned seed=35;
  for(int i=0;i<7;i++){
   fnReset(&g,i);
   for(int j=0;j<160;j++){
    seed=1664525u*seed+1013904223u;
    fnStep(&g,seed%9-4,(seed>>4)%10-3,seed,seed%17==0?32768:0,0);
    display(&g,out,0);
   }
  }
  fprintf(stderr,"1120 extra live render checks passed\n");
 }
}
