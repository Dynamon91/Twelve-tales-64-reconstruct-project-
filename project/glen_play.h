#include "glen.h"
#include "crossing_play.h"
#include "glen_schedule.h"
// In live mode the stick is interpreted relative to the field axes.
// Replay advances every physics tick even on slower video output.
static void glPlay(u32*b,int replay){
 while(AI[3]&0x40000000u){}
 loadPatch(BASE+GLEN_POS,0x80090000u);
 loadPatch(BASE+LINES_POS,0x80060000u);
 blank();u32 now=timer();
 for(int i=0;i<10;i++)blank();
 u32 period=(timer()-now)*6/25;
 u32 prev=0xffff,mark=0,steps=0,carry=0,edge=0;
 Glen g;glReset(&g);
 for(;;){
  *b^=1;
  Pixel *dst=(Pixel*)(0x80000000u+FB(*b)+19200);
  glDraw(&g,dst);
  storyFlush(dst);
  if(replay&&steps){
   while(timer()-mark<period*steps-period/4){}
   mark+=period*steps;
  }
  blank();VI[1]=FB(*b);
  if(!steps)mark=timer();
  u32 packet=buttons(),pad=packet>>16;
  edge|=pad&~prev;prev=pad;
  if((edge&4096)||(replay&&(edge&16384)))return;
  if(g.done){crPlay(b,replay,0,1);return;}
  if(replay){
   steps=glNext(g.f)-g.f;edge=0;
   for(u32 j=0;j<steps;j++)glStep(&g,0,0,0,1);
  }else{
   now=timer();carry+=now-mark;mark=now;
   int x=pad&512?-5:pad&256?5:clamp((signed char)(packet>>8)/14,-6,6);
   int z=pad&1024?-5:pad&2048?5:clamp((signed char)packet/14,-6,6);
   if(x&&z){x=x*4/5;z=z*4/5;}
   if((pad&4)&&(edge&16384)){glReset(&g);edge=0;carry=0;}
   if(carry>12*period)carry=12*period;
   while(carry>=period){glStep(&g,x,z,edge,0);carry-=period;edge=0;}
   steps=1;
  }
 }
}
