#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
int main(void){
 static Pixel out[57600];
 FILE *fp=fopen("brook.bin","rb");assert(fp);
 int n=fread(hostRoute,2,120864,fp);fclose(fp);
 for(int i=0;i<n;i++)hostRoute[i]=__builtin_bswap16(hostRoute[i]);
 World w;int errors=0,frames=0;
 for(int z=0;z<=BROOK_END;z+=2)for(int side=-1;side<=1;side++){
  for(int j=0;j<57600;j++)out[j]=0xf83e;
  reset(&w,28);
  w.stageTime=332;w.ticks=z%240;w.z=z;w.x=guideBrook(side*600,z);
  w.friendX=guideBrook(w.x-48,z);w.friendZ=z-36;
  draw(&w,out,0);frames++;
  int holes=0;
  for(int j=0;j<57600;j++)if(out[j]==0xf83e)holes++;
  if(holes&&errors++<6)printf("Unwritten pixels %d at x=%d z=%d\n",holes,w.x,w.z);
 }
 printf("%d frames tested for complete coverage, %d failed\n",frames,errors);
 return errors!=0;
}
