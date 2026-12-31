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
static signed char trial[6];
#define CONTACT_FIT
#define TAIL_FIT
#include "last_play.h"
#include <string.h>
#include "coat_track.h"
static Pixel out[57600],base[57600];
static unsigned char rgb[4*57600*3];
static int len,score;
static signed char best[6];
static void compare(Last*g,const signed char*old,const signed char*center,int a,int b,int y,int x,int h){
 int delta[]={a,b,y,0,x,h},penalty=0;
 for(int k=0;k<6;k++){
  int v=center[k]+delta[k],d=v-old[k];
  trial[k]=v;penalty+=d*d;
 }
 if(trial[1]<0||trial[1]>16||abs(trial[5])>16)return;
 fnDraw(g,out,1);
 int err[4]={0};
 for(int j=0;j<180;j++)for(int i=26;i<304;i++){
  int k=j*320+i;
  if(out[k]==base[k])continue;
  for(int l=0;l<3;l++){
   int u=(out[k]>>(11-5*l))&31,v=(base[k]>>(11-5*l))&31;
   u=u*8+u/4;v=v*8+v/4;
   for(int t=0;t<len;t++){
    int r=rgb[t*172800+3*k+l];
    err[t]+=abs(u-r)-abs(v-r);
   }
  }
 }
 int total=penalty*85;
 for(int i=0;i<len;i++)total+=err[i]*(err[i]>0?4:1);
 if(total<score){score=total;memcpy(best,trial,6);}
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 Last g;fnReset(&g,0);
 assert(argc==2);FILE*ref=fopen(argv[1],"rb");assert(ref);
 puts("// Tail angle, depth, foot height, stride, horizontal offset and projected height per view.");
 puts("static const signed char turnTrack[][6]={");
 int index=0;
 for(int f=FN_START;f<=93557;f++){
  len=f<93498?4:3;
  if(f>=93366&&(f-93366)%len==0){
   assert(fread(rgb,172800,len,ref)==len);
   const signed char *old=coatTrack[index++];
   memcpy(trial,old,6);fnDraw(&g,base,1);
   memcpy(best,old,6);score=0;
   for(int step=(f>=93490&&f<=93530)?4:0;step>=1;step/=2){
    signed char center[6];memcpy(center,best,6);
    for(int a=-2;a<=2;a++)for(int b=-1;b<=1;b++)
     for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)for(int h=-1;h<=1;h++)
      compare(&g,old,center,a*step,b*step,y*step,x*step,h*step);
   }
   printf(" {%d,%d,%d,%d,%d,%d}, // %d\n",best[0],best[1],best[2],best[3],best[4],best[5],f);
   fflush(stdout);
  }
  fnStep(&g,0,0,0,0,1);
 }
 assert(index==53);puts("};");fclose(ref);
}
