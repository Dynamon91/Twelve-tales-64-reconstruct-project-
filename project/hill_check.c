#include <stdio.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#include "field.h"
#include "hill.h"
int main(int argc,char **argv){
 static Pixel out[57600];
 FILE *fp=fopen("hill.bin","rb");assert(fp);
 int n=fread(hostRoute,2,120864,fp);fclose(fp);
 for(int i=0;i<n;i++)hostRoute[i]=__builtin_bswap16(hostRoute[i]);
 int cues[5]={0};
 for(int frame=72668;frame<73176;frame++){
  for(int i=0;i<57600;i++)out[i]=0xf83e;
  hillDraw(out,frame);
  for(int i=0;i<57600;i++)assert(out[i]!=0xf83e);
  if(hiCue(frame)>=0)cues[hiCue(frame)]++;
  if(argc>1)fwrite(out,2,57600,stdout);
 }
 for(int i=0;i<5;i++)assert(cues[i]>0);
 if(argc==1)printf("508 hill views checked, all pixels covered, 5 dialogue cues\n");
 if(argc>1)for(int t=72668;t<73176;t=nextHillFrame(t))fprintf(stderr,"%d\n",t);
 return !argv;
}
