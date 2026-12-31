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
#define MOTION_FIT
#include "last_play.h"
#include <string.h>
// Minimize the active-picture error. For the two close-ups measure a
// second, fixed window around the face. Keep the previous pose available.
static Pixel out[57600];
static unsigned char rgb[4][57600][3];
typedef struct {int full,face,err[4];} Error;
static int closeup,left,top,count;
static Error ceiling;
static Error evaluate(Last*g,int stride){
 fnDraw(g,out,1);
 Error e={0};
 for(int y=0;y<180;y+=stride)for(int x=26;x<304;x+=stride){
  int i=y*320+x;
  for(int l=0;l<count;l++){
  int t=0;
  for(int j=0;j<3;j++){
   int c=(out[i]>>(11-5*j))&31;
   t+=abs((8*c+c/4)-rgb[l][i][j]);
  }
  e.full+=t;e.err[l]+=t;
  if(closeup&&x>=left&&x<left+66&&y>=top&&y<top+60)e.face+=t;
  }
 }
 return e;
}
static int score(Error e,const signed char*o){
 int p=0;
 for(int k=9;k<28;k++){
  int t=k<16?o[k]-landingOffsets[(int)o[28]][k]:o[k];
  p+=(k>=14?35:6)*t*t;
 }
 int loss=e.full+2*e.face+p;
 if(count>1)for(int j=0;j<count;j++){
  int excess=e.err[j]-ceiling.err[j];
  if(excess>0)loss+=excess*10;
 }
 return loss;
}
static void search(Last*g,signed char*o,int stride,int radius){
 static const int bound[]={28,52,52,23,30,2,16,36,36,18,24,16,17,18,8,8,7,10,12,16,18,10,10,9,7,8,8,7};
 static const int order[]={0,7,6,8,1,2,3,4,5,9,10,11,14,15,16,12,13,19,20,17,18,21,22,23,24,25,26,27};
 int base=o[28];
 int best=score(evaluate(g,stride),o);
 for(int n=0;n<28;n++){
  int k=order[n];
  if((k==6&&!loftViews[base].overhead)||((k==8||k==1)&&base>6)||
     (k==0&&base>=9&&base<13)||(k>=2&&k<=5&&loftViews[base].bottom>250))continue;
  int original=o[k],winner=original;
  int step=radius;
  if(bound[k]<16&&step>2)step=2;
  if(k==5)step=1;
  int limit=radius==1?2:3;
  for(int j=-limit;j<=limit;j++){
   int a=original+j*step;
   if(!j||abs(a)>bound[k])continue;
   if(k==16&&g->f>=93494&&g->f<93507)continue;
   o[k]=a;
   int t=score(evaluate(g,stride),o);
   if(t<best){best=t;winner=a;}
  }
  o[k]=winner;
 }
}
int main(int argc,char**argv){
 assert(argc==2);
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 Last g;fnReset(&g,0);
 FILE*ref=fopen(argv[1],"rb");assert(ref);
 assert(!fseek(ref,124L*172800,SEEK_SET));
 puts("// Room and hip, tail tip, head position and yaw, tail handles, hand, near and rear foot, rig index.");
 puts("static const signed char motionKeys[68][29]={");
 for(int f=FN_START;f<=93557;f++){
  if(f>=93490){
   int i=f<93498?(f-93490)/4:2+(f-93498)/3;
   closeup=f>=93498&&f<=93503;
   left=f<93501?180:172;top=f<93501?34:25;
   count=fnNext(f)-f;assert(count>=1&&count<=4);
   assert(fread(rgb,sizeof rgb[0],count,ref)==count);
   signed char*o=motionKeys[f-93490],choice[29];
   memcpy(o,landingOffsets[i],16);o[28]=i;
   memcpy(choice,o,29);
   Error original=evaluate(&g,1);
   ceiling=original;
   int best=score(original,o);
   for(int base=i;base<=i+1&&base<22;base++){
    memset(o,0,29);memcpy(o,landingOffsets[base],16);o[28]=base;
    if(f>=93494&&f<93507){
     // The face turns down, then right. Keep the visible eye in profile.
     static const signed char yaw[]={-18,-14,-13,-6,3,10,12,13,14,14,14,15,15};
     o[16]=yaw[f-93494]-landingAngle(base,1);
    }
    if(count==1){search(&g,o,2,6);search(&g,o,2,3);}
    search(&g,o,1,2);search(&g,o,1,1);
    Error e=evaluate(&g,1);
    int q=score(e,o);
    int improve=e.face<=original.face;
    for(int j=0;j<count;j++)if(e.err[j]>original.err[j])improve=0;
    if(improve&&q<best){
     memcpy(choice,o,29);best=q;
    }
   }
   for(int l=0;l<count;l++){
   memcpy(o+l*29,choice,29);
   printf(" {");for(int k=0;k<29;k++)printf("%s%d",k?",":"",o[k]);
   printf("}, // %d\n",f+l);fflush(stdout);
   }
  }
  if(f>=93490){for(int l=1;l<count;l++){fnStep(&g,0,0,0,0,1);f++;}}
  fnStep(&g,0,0,0,0,1);
 }
 puts("};");fclose(ref);
}
