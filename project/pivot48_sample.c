// The visible eye in frame 93498, with a one-texel guard for UV rounding.
#include <stdio.h>
#include <assert.h>
int main(void){
 static unsigned char rgb[180][320][3];
 for(int i=0;i<=132;i++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
 puts("static const LOFT_MATERIAL Pixel turnEye[64*32]={");
 for(int y=0;y<20;y++){
  printf(" [%d]=",64*y);
  for(int x=0;x<16;x++){
   unsigned char*p=rgb[59+y][198+x];
   printf("0x%04x,",((p[0]>>3)<<11)|((p[1]>>3)<<6)|((p[2]>>3)<<1)|1);
  }
  puts("");
 }
 puts("};");
}
