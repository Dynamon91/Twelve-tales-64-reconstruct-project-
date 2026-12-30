#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
int main(void){
 static Pixel out[57600];
 FILE *fp=fopen("brook.bin","rb");
 assert(fp);
 int n=fread(hostRoute,2,120864,fp);fclose(fp);
 for(int i=0;i<n;i++)hostRoute[i]=__builtin_bswap16(hostRoute[i]);
 World w;reset(&w,28);
 int positions[]={0,165,305,412,500,554,608,720,840,954,1040,1110,1192,1274,1480,1670};
 for(int i=0;i<16;i++){
  for(int j=0;j<57600;j++)out[j]=0xf83f;
  w.stageTime=332;w.ticks=i*13;w.z=positions[i];w.x=i==0?76:i==1?50:i>13?-30:0;w.idle=i==0;
  w.friendX=w.x-45;w.friendZ=w.z-(i>0?36:0);w.hit=w.z>=608;w.flash=i==6?7:0;
  draw(&w,out,0);
  for(int j=0;j<57600;j++){
   Pixel p=out[j];putchar(p>>8&248);putchar(p>>3&248);putchar(p<<2&248);
  }
 }
}
