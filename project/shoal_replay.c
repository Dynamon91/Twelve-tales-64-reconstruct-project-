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
static void raster(Shoal*g,Pixel*out,int timed){
 for(int i=0;i<57600;i++)out[i]=0xf83e;
 sqDraw(g,out,timed);
 for(int i=0;i<57600;i++)if(out[i]==0xf83e){
  fprintf(stderr,"Gap at frame %d pixel %d,%d\n",g->f,i%320,i/320);abort();
 }
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 Shoal g;sqReset(&g,0);
 static Pixel out[57600];int next=g.f,n=0;
 FILE*a=argc==1?fopen("shoal_schedule.csv","w"):NULL,*b=argc==1?fopen("shoal_motion.csv","w"):NULL;
 const char*cols="frame,x,z,y,heading,mode,deck,items,line,stage,display\n";
 if(a){fputs(cols,a);fputs(cols,b);}
 int last=0;
 for(int f=SQ_FIRST;f<=SQ_LAST;f++){
  assert(g.f==f);
  if(last!=g.flags){fprintf(stderr,"Pickup mask %d at %d\n",g.flags,f);last=g.flags;}
  if(a){
   for(int j=0;j<1+(f==next);j++)
    fprintf(j?a:b,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",f,g.x,g.z,g.y,g.face,g.mode,g.on,g.flags,sqLine(f),g.stage,f==next);
  }
  if(f==next||argc>1)raster(&g,out,1);
  if(f==next){
   if(a)assert(fwrite(out,2,57600,stdout)==57600);
   n++;next=sqNext(f);
  }
  sqStep(&g,0,0,0,0,1);
 }
 if(a){fclose(a);fclose(b);}
 assert(g.f==SQ_LAST&&g.flags==3&&g.done&&g.on==6);
 fprintf(stderr,"%d ticks, %d rendered views, two acorns, clamber and bank exit checked\n",SQ_LAST-SQ_FIRST+1,n);
 if(argc>1){
  for(int j=0;j<2;j++){
   sqReset(&g,j);
   for(int i=0;i<875;i++){
    sqStep(&g,i<64?-4:0,i<64?0:4,i%119<58?8192:32768,i%44==0?32768:0,0);
    if(i%3==0)raster(&g,out,0);
   }
  }
  fprintf(stderr,"584 additional live camera raster checks passed\n");
 }
}
