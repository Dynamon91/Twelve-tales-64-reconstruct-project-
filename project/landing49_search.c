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
#define LANDING_FIT
#include "last_play.h"
#include <string.h>
#include "follow50_seed.h"
// Fit bounded offsets to each view, including every source frame that
// shares that view. Preserve authored keys when the score is tied.
static Pixel out[57600];
static unsigned char rgb[4][57600][3];
static int len;
static int cost(Last*g,const signed char*o){
 fnDraw(g,out,1);
 int s[4]={0},face=0;
 int close=g->f==93498||g->f==93501;
 int left=g->f==93498?180:172,top=g->f==93498?34:25;
 for(int y=0;y<180;y++)for(int x=26;x<304;x++){
  int i=y*320+x;
  for(int j=0;j<3;j++){
   int c=(out[i]>>(11-5*j))&31;
   c=8*c+c/4;
   for(int t=0;t<len;t++){
    int delta=abs(c-rgb[t][i][j]);
    s[t]+=delta;
    if(close&&x>=left&&x<left+66&&y>=top&&y<top+60)face+=delta*(t?1:2);
   }
  }
 }
 int total=0,worst=0;
 for(int i=0;i<len;i++){total+=s[i];if(s[i]>worst)worst=s[i];}
 int loss=0;
 for(int i=0;i<16;i++)loss+=o[i]*o[i]*(i>=9?120:8);
 // Preserve contact points in the source view at the start of each hold.
 int anchor=0;
 if(close){
  int i=loftPhase(g->f);
  const LoftLanding*k=&loftLandings[i];
  int x=k->aim+o[9]+(k->headX+o[14])*(k->size+o[11])/60;
  int y=k->row+o[10]-(k->headY+o[15])*(k->size+o[11])/60;
  int dx=x-(i==2?211:201),dy=y-(i==2?68:56);
  anchor=(dx*dx+dy*dy)*3200;
 }
 return total+worst/4+loss*2+anchor+face;
}
int main(int argc,char**argv){
 assert(argc==2);
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 Last g;fnReset(&g,0);
 FILE*ref=fopen(argv[1],"rb");assert(ref);
 assert(!fseek(ref,124L*172800,SEEK_SET));
 puts("// Wall, seam, crate x/base/width/yaw, roof, pillar, prop group, hip x/y, scale, tail tip x/y and head x/y.");
 puts("static const signed char landingOffsets[22][16]={");
 int index=0;
 for(int f=FN_START;f<=93557;f++){
  len=f<93498?4:3;
  if(f>=93490&&(f-(f<93498?93490:93498))%len==0){
   assert(fread(rgb,172800,len,ref)==len);
   signed char*o=landingOffsets[index];
   int best=cost(&g,o);
   // Test the preceding build as a second starting point. Keep the two
   // searches independent to avoid jumps between near-equal fits.
   signed char choice[16]={0};
   for(int start=0;start<(index<13?2:1);start++){
    if(start)memcpy(o,initialLanding[index],16);
    int local=cost(&g,o);
    const int limits[]={24,48,48,20,28,2,14,32,30,12,10,10,11,10,6,6};
    for(int stage=0;stage<3;stage++){
     for(int k=0;k<16;k++){
      if((k==6&&!loftViews[index].overhead)||(k==8&&index>6))continue;
      int current=o[k],winner=current,step=stage==2?1:stage==1?3:6;
      if(!stage&&limits[k]<16)step=3;
      if(k==5)step=1;
      int bound=stage?3:limits[k]/step;
      for(int j=-bound;j<=bound;j++){
       int v=current+j*step;
       if(j==0||abs(v)>limits[k])continue;
       o[k]=v;
       int q=cost(&g,o);
       if(q<local){local=q;winner=v;}
      }
      o[k]=winner;
     }
    }
    if(local<best){memcpy(choice,o,16);best=local;}
   }
   memcpy(o,choice,16);
   printf(" {");for(int k=0;k<16;k++)printf("%s%d",k?",":"",o[k]);
   printf("}, // %d\n",f);fflush(stdout);index++;
  }
  fnStep(&g,0,0,0,0,1);
 }
 puts("};");assert(index==22);fclose(ref);
}
