#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
int main(void){
 static Pixel out[57600];
 FILE *fp=fopen("lesson3.bin","rb");assert(fp);
 int n=fread(hostRoute,2,120864,fp);fclose(fp);
 for(int i=0;i<n;i++)hostRoute[i]=__builtin_bswap16(hostRoute[i]);
 World w;int errors=0,frames=0;
 for(int z=0;z<=660;z+=2)for(int side=-1;side<=1;side++)for(int depth=0;depth<4;depth++){
  for(int j=0;j<57600;j++)out[j]=0xf83e;
  reset(&w,30);
  w.ticks=z*2%560;w.z=z;w.x=side<0?-188:side*212;
  w.lesson=depth==2?0:depth*68;
  w.launched=depth>1?z%43:0;w.dash=depth>1?z%24:0;
  w.h=depth==1?78:0;
  draw(&w,out,0);frames++;
  int holes=0;
  for(int j=0;j<57600;j++)if(out[j]==0xf83e)holes++;
  if(holes&&errors++<6)printf("Unwritten pixels %d at x=%d z=%d\n",holes,w.x,w.z);
 }
 printf("%d frames tested for complete coverage, %d failed\n",frames,errors);
 return errors!=0;
}
