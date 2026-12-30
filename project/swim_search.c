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
static int delta[4];
#define SWIM_CALIBRATION
#include "last_play.h"
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
static Pixel out[57600];Last g;fnReset(&g,0);
 FILE*ref=fopen(argv[1],"rb");assert(ref);static unsigned char rgb[57600*3];
 for(int f=FN_START;f<=91218;f++){
  if(f>=90173&&(f-90173)%10==0){
   fseek(ref,(f-90173)*172800L,0);assert(fread(rgb,1,172800,ref)==172800);
   for(int a=-2;a<=2;a++)for(int b=-2;b<=2;b++)for(int p=-2;p<=2;p++)for(int y=-4;y<=4;y++){
    delta[0]=a*38;delta[1]=b*36;delta[2]=p*19;delta[3]=y*2;
    fnDraw(&g,out,1);
    int score=0,wt=0;
    for(int j=3;j<180;j+=6)for(int i=27;i<304;i+=6){
      int k=j*320+i,w=(i>108&&i<213&&j>40&&j<162)?2:1;
      for(int l=0;l<3;l++){int v=(out[k]>>(11-5*l))&31;score+=w*abs(v*8+v/4-rgb[k*3+l]);wt+=w;}
    }
    printf("%d %d %d %d %d %.3f\n",f,a,b,p,y,(double)score/wt);
   }fflush(stdout);
  }fnStep(&g,0,0,0,0,1);
 }
}
