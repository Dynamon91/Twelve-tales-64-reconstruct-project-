/* Convert an emulator dump (little-endian uint32 words) to RGB24. */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
static void channel(unsigned c){
 c&=31;putchar((c<<3)|(c>>2));
}
int main(int argc,char **argv){
 if(argc<3)return 1;
 FILE *f=fopen(argv[1],"rb");if(!f)return 2;
 for(int i=2;i<argc;i++){
  if(fseek(f,115200L*atoi(argv[i]),SEEK_SET))return 3;
  for(int j=0;j<28800;j++){
   uint32_t v;if(!fread(&v,4,1,f))return 4;
   for(int a=16;a>=0;a-=16){unsigned c=v>>a;channel(c>>11);channel(c>>6);channel(c>>1);}
  }
 }
 return 0;
}
