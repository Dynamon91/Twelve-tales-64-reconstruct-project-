#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <stdlib.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
#include "crossing.h"
static void load(char*path,Pixel*dst,int limit){
 FILE*f=fopen(path,"rb");assert(f);
 int n=fread(dst,2,limit,f);assert(feof(f));fclose(f);
 for(int i=0;i<n;i++)dst[i]=__builtin_bswap16(dst[i]);
}
static void crOld(Pixel*out,int f){
 int k=crRepeat[f-CR_FIRST];
 int first=f<77693;
 FILE*in=fopen(first?"reward.bin":"combat.bin","rb");assert(in);
 fseek(in,first?k*120320:485088+k*19648,SEEK_SET);
 if(first){
  assert(fread(out,2,57600,in)==57600);
  for(int j=0;j<57600;j++)out[j]=__builtin_bswap16(out[j]);
 }else{
  Pixel pal[256];unsigned char b[184*104];
  assert(fread(pal,2,256,in)==256);assert(fread(b,1,sizeof b,in)==sizeof b);
  for(int j=0;j<180;j++)for(int x=0;x<320;x++)out[j*320+x]=__builtin_bswap16(pal[b[j*104/180*184+x*23/40]]);
 }
 fclose(in);
}
static void raster(Crossing*g,Pixel*out){
 for(int i=0;i<57600;i++)out[i]=0xf83e;
 if(g->f<CR_BOOK)crOld(out,g->f);else crDraw(g,out);
 for(int i=0;i<57600;i++)if(out[i]==0xf83e){
  fprintf(stderr,"Gap at frame %d pixel %d,%d\n",g->f,i%320,i/320);abort();
 }
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);load("crossing.bin",crAtlas,486400);
 Crossing g;crReset(&g,0);
 static Pixel out[57600];int next=g.f,n=0;
 FILE*a=argc==1?fopen("crossing_schedule.csv","w"):NULL,*b=argc==1?fopen("crossing_motion.csv","w"):NULL;
 const char*cols="frame,x,z,h,depth,heading,stage,gift,stolen,line,display\n";
 if(a){fputs(cols,a);fputs(cols,b);}
 for(int f=CR_FIRST;f<=CR_LAST;f++){
  assert(g.f==f);
  if(a){
   for(int j=0;j<1+(f==next);j++)
    fprintf(j?a:b,"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",f,g.x,g.z,g.h,g.depth,g.face,g.stage,g.gift,g.stolen,crSay(f),f==next);
  }
  if(f==next||argc>1)raster(&g,out);
  if(f==next){
   if(a)assert(fwrite(out,2,57600,stdout)==57600);
   n++;next=crNext(f);
  }
  crStep(&g,0,0,0,0,1);
 }
 if(a){fclose(a);fclose(b);}
 assert(g.f==CR_LAST&&g.stage==7&&g.gift&&g.lesson&&g.wet&&g.stolen);
 fprintf(stderr,"%d ticks, %d scheduled views, gift, two conversations, pier, dive and pursuit checked\n",CR_LAST-CR_FIRST+1,n);
}
