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
#include "tail_track.h"
static Pixel out[57600],base[57600];
static unsigned char rgb[4*57600*3];
static int len,previous[4],bestLoss,bestSum,bestCount;
static signed char best[6];
// Exact channel sums relative to the unadjusted pose. Skip identical pixels.
static void measure(Last*g,int *error){
 fnDraw(g,out,1);
 memset(error,0,4*sizeof(int));
 for(int j=0;j<180;j++)for(int i=26;i<304;i++){
  int k=j*320+i;
  if(out[k]==base[k])continue;
  for(int l=0;l<3;l++){
   int u=(out[k]>>(11-5*l))&31,v=(base[k]>>(11-5*l))&31;
   u=u*8+u/4;v=v*8+v/4;
   for(int t=0;t<len;t++){
    int r=rgb[t*172800+3*k+l];
    error[t]+=abs(u-r)-abs(v-r);
   }
  }
 }
}
static void test(Last*g,int a,int b,int p,int y){
 if(abs(a)>9||b<0||b>14||abs(p)>9||abs(y)>6)return;
 trial[0]=a;trial[1]=b;trial[2]=p;trial[3]=y;
 int e[4],loss=0,sum=0,count=0;
 measure(g,e);
 for(int i=0;i<len;i++){
  if(e[i]>0)return;
  if(e[i]>previous[i]){loss+=e[i]-previous[i];count++;}
  sum+=e[i];
 }
 // Protect each held frame first, then minimize total error and large offsets.
 sum+=150*(a*a+b*b/2+p*p+y*y+2*trial[4]*trial[4]+2*trial[5]*trial[5]);
 if(count<bestCount||(count==bestCount&&(loss<bestLoss||(loss==bestLoss&&sum<bestSum)))){
  bestLoss=loss;bestSum=sum;bestCount=count;memcpy(best,trial,6);
 }
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 Last g;fnReset(&g,0);
 assert(argc==2);FILE*ref=fopen(argv[1],"rb");assert(ref);
 puts("// Tail angle, depth, foot height, stride, horizontal offset and projected height per view.");
 puts("static const signed char contactTrack[][6]={");
 int index=0;
 for(int f=FN_START;f<=93557;f++){
  len=f<93498?4:3;
  if(f>=93366&&(f-93366)%len==0){
   assert(fread(rgb,172800,len,ref)==len);
   memset(trial,0,6);fnDraw(&g,base,1);
   const signed char *old=tailTrack[index++];
   memcpy(trial,old,4);measure(&g,previous);
   bestCount=5;
   test(&g,0,0,0,0);test(&g,old[0],old[1],old[2],old[3]);
   for(int a=-8;a<=8;a+=2)for(int b=0;b<=12;b+=6)
    for(int p=-8;p<=8;p+=4)for(int y=-5;y<=5;y+=5)test(&g,a,b,p,y);
   for(int pass=0;pass<3;pass++){
    signed char center[4];memcpy(center,pass==0?old:best,4);
    int step=pass==1?2:1;
    for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)
     for(int p=-1;p<=1;p++)for(int y=-1;y<=1;y++)
      test(&g,center[0]+a*step,center[1]+b*step,center[2]+p*step,center[3]+y*step);
   }
   // Only expand the search where the two baselines disagree.
   if(bestCount){
    signed char seed[6];memcpy(seed,best,6);
    for(int pass=0;pass<3;pass++){
     signed char center[6]={0};
     if(pass==0)memcpy(center,old,4);
     if(pass==1)memcpy(center,seed,6);
     if(pass==2)memcpy(center,best,6);
     for(int dx=-5;dx<=5;dx++)for(int dh=-4;dh<=4;dh+=2){
      trial[4]=dx;trial[5]=dh;
      for(int dy=-3;dy<=3;dy++)for(int da=-1;da<=1;da++)
       test(&g,center[0]+da,center[1],center[2]+dy,center[3]);
     }
    }
   }
   if(bestCount){
    // Broaden the remaining ambiguous close-ups with reproducible bounded samples.
    unsigned state=(unsigned)f;
    for(int n=0;n<12000;n++){
     int r[6];
     for(int j=0;j<6;j++){state=1664525u*state+1013904223u;r[j]=state>>12;}
     trial[4]=r[4]%21-10;trial[5]=r[5]%17-6;
     test(&g,r[0]%19-9,r[1]%15,r[2]%19-9,r[3]%13-6);
    }
    for(int pass=0;pass<2;pass++){
     signed char c[6];memcpy(c,best,6);
     for(int dx=-2;dx<=2;dx++)for(int dy=-2;dy<=2;dy++)for(int dh=-2;dh<=2;dh++){
      trial[4]=c[4]+dx;trial[5]=c[5]+dh;
      for(int da=-2;da<=2;da++)test(&g,c[0]+da,c[1],c[2]+dy,c[3]);
     }
    }
   }
   printf(" {%d,%d,%d,%d,%d,%d}, // %d\n",best[0],best[1],best[2],best[3],best[4],best[5],f);
   fflush(stdout);
  }
  fnStep(&g,0,0,0,0,1);
 }
 assert(index==53);puts("};");fclose(ref);
}
