#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
#include "glen.h"
static void load(char*path,Pixel*dst,int limit){
 FILE*f=fopen(path,"rb");assert(f);
 int n=fread(dst,2,limit,f);assert(feof(f));fclose(f);
 for(int i=0;i<n;i++)dst[i]=__builtin_bswap16(dst[i]);
}
int main(int argc,char**argv){
 load("glen.bin",hostRoute,120864);load("lines.bin",glText,80896);
 Glen g;glReset(&g);
 static Pixel out[57600];int k=1;
 for(int t=73176;t<=77307;t++){
  assert(t==g.f);
  if(argc==1|| (k<argc&&t==atoi(argv[k]))){
   for(int i=0;i<57600;i++)out[i]=0xf83e;
   glDraw(&g,out);
   if(argc>1){fwrite(out,2,57600,stdout);k++;}
   for(int i=0;i<57600;i++)assert(out[i]!=0xf83e);
  }
  if(!g.done)glStep(&g,0,0,0,1);
 }
 assert(g.done&&g.stage==8&&g.hitCount==7&&g.ammo==4);
 if(argc==1)printf("4132 replay ticks and hill-to-field views covered, 7 contacts, 4 pickups\n");
 return 0;
}
