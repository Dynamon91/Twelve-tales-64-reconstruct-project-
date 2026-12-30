#include "crossing.h"
#include "shoal_play.h"
// Decode an earlier visual record only. Do not queue any of its PCM.
static void crRecord(u32 b,int frame){
 int k=crRepeat[frame-CR_FIRST];
 if(frame<77693){picture(b,500+k);return;}
 u32 pos=CLIP_POS;
 for(int i=0;i<k;i++)pos+=clipSize[i];
 unpack(pos,clipSize[k],(unsigned char*)0x80180000,19648);
 const Pixel*pal=(const Pixel*)0x80180000;
 const unsigned char*src=(const unsigned char*)(pal+256);
 Pixel*dst=(Pixel*)(0x80000000u+FB(b)+19200);
 for(int y=0;y<180;y++){
  const unsigned char*row=src+184*(y*104/180);
  for(int x=0;x<320;x++)dst[y*320+x]=pal[row[x*23/40]];
 }
 storyFlush(dst);
}
static void crPlay(u32*b,int replay,int pier,int connected){
 while(AI[3]&0x40000000u){}
 if(!connected)loadPatch(BASE+GLEN_POS,0x80090000u);
 loadPatch(BASE+CROSSING_POS,0x80220000u);
 loadPatch(BASIN_ROM,0x801a0000u);
 sqPrime(replay);
 blank();u32 now=timer();
 for(int i=0;i<10;i++)blank();
 u32 period=(timer()-now)*6/25;
 u32 prev=0xffff,mark=0,steps=0,carry=0,edge=0;
 int continued=0;
 Crossing g;crReset(&g,pier);
 // A 115,200 byte scratch image in the unused end of the field overlay.
 // Render from a private copy of the scheduled state during the long hold.
 // Live play draws directly from the current input and never uses this cache.
 Pixel *ahead=(Pixel*)0x802a0000;
 int ready=0;
 for(;;){
  *b^=1;
  if(g.f<CR_BOOK)crRecord(*b,g.f);
  else{
   Pixel*dst=(Pixel*)(0x80000000u+FB(*b)+19200);
   if(replay&&g.f==79366&&ready){
    for(int j=0;j<14400;j++)((unsigned long long*)dst)[j]=((unsigned long long*)ahead)[j];
   }else crDraw(&g,dst);
   storyFlush(dst);
   if(replay&&g.f==77832){
    Crossing later=g;
    for(int i=g.f;i<79366;i++)crStep(&later,0,0,0,0,1);
    if(later.f==79366){crDraw(&later,ahead);ready=1;}
   }
  }
  if(steps&&(replay||g.f<=CR_MOVE)){
   while((int)(timer()-mark)<(int)(period*steps-period/4)){}
   mark+=period*steps;
  }
  blank();VI[1]=FB(*b);
  if(!steps)mark=timer();
  u32 packet=buttons(),pad=packet>>16;
  edge|=pad&~prev;prev=pad;
  if((edge&4096)||(replay&&(edge&16384)))break;
  if(g.f==CR_LAST){continued=1;sqPlay(b,replay,0,period,mark);break;}
  if(replay||g.f<CR_MOVE){
   steps=crNext(g.f)-g.f;edge=0;
   for(u32 j=0;j<steps;j++)crStep(&g,0,0,0,0,1);
  }else{
   now=timer();carry+=now-mark;mark=now;
   int x=pad&512?-5:pad&256?5:clamp((signed char)(packet>>8)/14,-6,6);
   int z=pad&1024?-5:pad&2048?5:clamp((signed char)packet/14,-6,6);
   if(x&&z){x=x*4/5;z=z*4/5;}
   if((pad&4)&&(edge&16384)){crReset(&g,pier);carry=edge=0;steps=0;continue;}
   if(carry>12*period)carry=12*period;
   while(carry>=period){crStep(&g,x,z,pad,edge,0);carry-=period;edge=0;}
   steps=1;
  }
 }
 if(!continued)fnRestore();
 loadPatch(FIELD_ROM,0x80220000u);
 loadPatch(BASE+GLADE_POS,0x801a0000u);
}
