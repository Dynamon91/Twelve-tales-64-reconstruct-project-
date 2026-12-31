#include "last.h"
static void fnPageDraw(Pixel*out,int k,const Pixel*pal){
 if(k==-999){
  for(int i=0;i<57600;i++)out[i]=1;
  return;
 }
 const unsigned char*p=(const unsigned char*)(pal+256);
 for(int y=0;y<180;y++){
  const unsigned char*r=p+(y*FN_H/180)*FN_W;
  for(int x=0;x<320;x++)out[y*320+x]=pal[r[x*FN_W/320]];
 }
}
#ifdef __mips__
#define FN_READY ((Pixel*)0x80380000u)
#include "motion51_cache.h"
static void fnPrep(int replay){
 // The replay scratch buffer ends at 0x8039c200. Upload separately from the executable.
 extern unsigned char __loft_start[],__loft_end[];
 u32 bytes=(u32)__loft_end-(u32)__loft_start;
 read_cart(0x3a0000,0x100f4000u,bytes);
 for(u32 j=0;j<bytes;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(__loft_start+j):"memory");
 loadPatch(BASE+LAST_POS,0x8030d800u);
 if(replay){
  Last g;fnReset(&g,0);
  fnDraw(&g,FN_READY,1);
 }
}
static void fnRestore(void){
 loadPatch(BASE+ACTORS_POS,0x8030d800u);
 loadPatch(BASE+LAKE_POS,0x80220000u+1138704);
}
static void fnPlay(u32*b,int replay,int start,u32 inherited,u32 origin){
 u32 now=0,period=inherited;
 while(AI[3]&0x40000000u){}
 if(!inherited){
  loadPatch(BASE+GLEN_POS,0x80090000u);
  loadPatch(BASE+CROSSING_POS,0x80220000u);
  loadPatch(BASIN_ROM,0x801a0000u);
  loadPatch(BASE+SHOAL_POS,0x802bc200u);
  fnPrep(0);
  blank();now=timer();
  for(int i=0;i<10;i++)blank();
  period=(timer()-now)*6/25;
 }
 u32 prev=0xffff,mark=origin,steps=(inherited&&replay),carry=0,edge=0;
 Last g;fnReset(&g,start);
 int layer=0;
 for(;;){
  *b^=1;
  Pixel*dst=(Pixel*)(0x80000000u+FB(*b)+19200);
  if(g.area==FZ_LEAVES){
   int k=fnPage[fnPageAt(g.f)][1];
   if(k<0&&k!=-999)picture(*b,499-k);
   else{
    Pixel*p=(Pixel*)0x80180000u;
    if(k>=0)unpack(lastIndex[k],lastIndex[k+1]-lastIndex[k],(unsigned char*)p,FN_BYTES);
    fnPageDraw(dst,k,p);storyFlush(dst);
   }
  }else{
   // Render the post-impact view into the reusable entry buffer during
   // the apex hold. On the one-frame flash deadline only a copy remains.
   if(replay&&g.f==92680){
    Last ahead=g;
    for(int i=0;i<24;i++)fnStep(&ahead,0,0,0,0,1);
    fnDraw(&ahead,FN_READY,1);
   }
   // Start after the first impact has released FN_READY. No scene banks
   // are reloaded during the rest of the barn sequence.
   // Leave the short display intervals near the crate unobstructed.
   if(replay&&g.f>=92938&&g.f<93201&&g.f!=93089&&g.f!=93101&&layer<49)motionAhead(layer++);
   Pixel*from=0;
   if(replay&&((inherited&&g.f==FN_START)||g.f==92704))from=FN_READY;
   if(replay&&g.f>=93495&&g.f<=93506&&g.f!=93504&&layer==49)
    from=motionBuffer(g.f-93495-(g.f>=93505));
   if(replay&&g.f==93507&&layer==49)motionSplit(dst,0);
   else if(from){
    for(int j=0;j<14400;j++)((unsigned long long*)dst)[j]=((unsigned long long*)from)[j];
   }else fnDraw(&g,dst,replay);
   storyFlush(dst);
  }
  int timed=replay||g.area==FZ_LEAVES;
  if(steps&&timed){
   if(steps>24){
    while((int)(timer()-mark)<(int)(period*(steps-2))){
     blank();u32 p=buttons()>>16;
     if(p&~prev&0x5000)goto exitScene;
     prev=p;
    }
   }
   while((int)(timer()-mark)<(int)(period*steps-period/4)){}
   mark+=period*steps;
  }
  blank();VI[1]=FB(*b);
  if(!steps)mark=timer();
  u32 packet=buttons(),pad=packet>>16;
  edge|=pad&~prev;prev=pad;
  if((edge&4096)||(timed&&(edge&16384)))break;
  if(g.done){
   while(!(edge&0x5000)){blank();pad=buttons()>>16;edge=pad&~prev;prev=pad;}
   break;
  }
  if(timed){
   steps=fnNext(g.f)-g.f;edge=0;
   for(u32 j=0;j<steps;j++)fnStep(&g,0,0,0,0,1);
  }else{
   now=timer();carry+=now-mark;mark=now;
   int x=pad&512?-5:pad&256?5:clamp((signed char)(packet>>8)/14,-6,6);
   int z=pad&1024?-5:pad&2048?5:clamp((signed char)packet/14,-6,6);
   if(x&&z){x=x*4/5;z=z*4/5;}
   if((pad&4)&&(edge&16384)){fnReset(&g,start);carry=edge=0;steps=0;continue;}
   if(carry>12*period)carry=12*period;
   while(carry>=period){
    fnStep(&g,x,z,pad,edge,0);carry-=period;edge=0;
    if(g.area==FZ_LEAVES)break;
   }
   steps=g.area==FZ_LEAVES?0:1;
  }
 }
exitScene:
 if(!inherited){
  fnRestore();
  loadPatch(FIELD_ROM,0x80220000u);
  loadPatch(BASE+GLADE_POS,0x801a0000u);
 }
}
#endif
