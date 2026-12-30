#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
int main(void){
 static Pixel out[57600];
 FILE *fp=fopen("basin.bin","rb");
 assert(fp);
 int n=fread(hostRoute,2,120864,fp);fclose(fp);
 for(int i=0;i<n;i++)hostRoute[i]=__builtin_bswap16(hostRoute[i]);
 World w;
 int positions[]={0,98,8,172,251,355,414,522,720,803,903,1024,1254,1368,1502,1650};
 for(int i=0;i<16;i++){
  reset(&w,29);
  for(int j=0;j<57600;j++)out[j]=0xf83e;
  w.ticks=i*13;w.z=positions[i];w.x=0;w.swam=basinDepth(w.z)>0;
  w.burst=i==1?13:0;w.face=i==1||i==4||i==11;
  w.dive=i==4||(i>=7&&i<=12)?basinDepth(w.z)-12:0;
  if(i==2){w.called=1;w.look=68;w.pan=184;}
  draw(&w,out,0);
  for(int j=0;j<57600;j++){
   Pixel p=out[j];putchar(p>>8&248);putchar(p>>3&248);putchar(p<<2&248);
  }
 }
}
