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
static signed char trial[4];
#define TAIL_FIT
#include "last_play.h"
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
static Pixel out[57600];Last g;fnReset(&g,0);
 FILE*ref=fopen(argv[1],"rb");assert(ref);static unsigned char rgb[4*57600*3];
 for(int f=FN_START;f<=93557;f++){
  int hold=f<93498?4:3;
  if(f>=93366&&(f-93366)%hold==0){
   fseek(ref,(f-93366)*172800L,0);assert(fread(rgb,172800,hold,ref)==hold);
   for(int a=0;a<9;a++)for(int b=0;b<3;b++)for(int p=0;p<5;p++)for(int y=0;y<3;y++){
    trial[0]=(a-4)*2;trial[1]=b*6;trial[2]=(p-2)*4;trial[3]=(y-1)*5;
    fnDraw(&g,out,1);
    int score=0,wt=0;
    for(int j=3;j<180;j+=3)for(int i=27;i<304;i+=3){
      int k=j*320+i,w=(i>108&&i<213&&j>40&&j<162)?6:1;
      for(int l=0;l<3;l++){int v=(out[k]>>(11-5*l))&31;for(int t=0;t<hold;t++)score+=w*abs(v*8+v/4-rgb[172800*t+k*3+l]);wt+=w*hold;}
    }
    printf("%d %d %d %d %d %.3f\n",f,a,b,p,y,(double)score/wt);
   }fflush(stdout);
  }fnStep(&g,0,0,0,0,1);
 }
}
