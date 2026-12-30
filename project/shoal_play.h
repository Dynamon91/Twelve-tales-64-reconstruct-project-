#include "shoal.h"
#include "last_play.h"
// Keep the first view of the next shot in the gap between the water
// textures and the audio buffers while the previous timed scene plays.
#define SQ_READY ((Pixel*)0x801e0000u)
#define SQ_ART 0x802bc200u
static void sqPrime(int replay){
 fnPrep(replay);
 loadPatch(BASE+SHOAL_POS,SQ_ART);
 if(replay){
  Shoal g;sqReset(&g,0);
  sqDraw(&g,SQ_READY,1);
 }
}
static void sqPlay(u32*b,int replay,int raft,u32 inherited,u32 origin){
 u32 now=0,period=inherited;
 while(AI[3]&0x40000000u){}
 if(!inherited){
  loadPatch(BASE+GLEN_POS,0x80090000u);
  loadPatch(BASE+CROSSING_POS,0x80220000u);
  loadPatch(BASIN_ROM,0x801a0000u);
  loadPatch(BASE+SHOAL_POS,SQ_ART);
  fnPrep(replay);
  blank();now=timer();
  for(int i=0;i<10;i++)blank();
  period=(timer()-now)*6/25;
 }
 u32 prev=0xffff,mark=origin,steps=(inherited&&replay),carry=0,edge=0;
 Shoal g;sqReset(&g,raft);
 for(;;){
  *b^=1;
  Pixel*dst=(Pixel*)(0x80000000u+FB(*b)+19200);
  if(inherited&&replay&&g.f==SQ_FIRST){
   for(int j=0;j<14400;j++)((unsigned long long*)dst)[j]=((unsigned long long*)SQ_READY)[j];
  }else sqDraw(&g,dst,replay);
  storyFlush(dst);
  if(steps&&replay){
   while((int)(timer()-mark)<(int)(period*steps-period/4)){}
   mark+=period*steps;
  }
  blank();VI[1]=FB(*b);
  if(!steps)mark=timer();
  u32 packet=buttons(),pad=packet>>16;
  edge|=pad&~prev;prev=pad;
  if((edge&4096)||(replay&&(edge&16384)))break;
  if(g.done){
   fnPlay(b,replay,0,period,mark);
   break;
  }
  if(replay){
   steps=sqNext(g.f)-g.f;edge=0;
   for(u32 j=0;j<steps;j++)sqStep(&g,0,0,0,0,1);
  }else{
   now=timer();carry+=now-mark;mark=now;
   int x=pad&512?-5:pad&256?5:clamp((signed char)(packet>>8)/14,-6,6);
   int z=pad&1024?-5:pad&2048?5:clamp((signed char)packet/14,-6,6);
   if(x&&z){x=x*4/5;z=z*4/5;}
   if((pad&4)&&(edge&16384)){sqReset(&g,raft);carry=edge=0;steps=0;continue;}
   if(carry>12*period)carry=12*period;
   while(carry>=period){sqStep(&g,x,z,pad,edge,0);carry-=period;edge=0;}
   steps=1;
  }
 }
 fnRestore();
 if(!inherited){
  loadPatch(FIELD_ROM,0x80220000u);
  loadPatch(BASE+GLADE_POS,0x801a0000u);
 }
}
