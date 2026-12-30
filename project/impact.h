#ifndef IMPACT_FIT
#include "impact_track.h"
#endif
// Frame the feet from the current vertical pose, including the drop on impact.
static void impactCamera(Last*g,int*d,int*h,int*foot,int*yaw){
#ifdef IMPACT_FIT
 const int *a=delta;
#else
 const short *a=impactTrack[(g->f-92577)/4];
#endif
 *d=a[0]; *h=a[1]; *foot=clamp(a[2],g->h>120?111:86,145)+(g->h-g->h*2/3)*222/(*d);
 *yaw=a[3];
}
static int impactWindow(int f){
#ifdef IMPACT_FIT
 return f>=92577&&f<92914;
#else
 return (f>=92609&&f<92649)||(f>=92689&&f<92777);
#endif
}
// The single bright frame lights the floor behind the box and character.
// Preserve the wall above the dust plume and use the underlying grain.
static void impactLight(Pixel*dst){
 for(int y=34;y<180;y++){
  int amount=clamp((y-34)*2,0,124);
  for(int x=0;x<320;x++){
   int a=clamp(amount-abs_i(x-165)/6,0,119);
   Pixel*p=dst+y*320+x;
   unsigned c=*p;
   unsigned rb=(c&0xf83e)* (128-a)+0xf83e*a;
   unsigned green=(c&0x07c0)*(128-a)+0x07c0*a;
   *p=((rb>>7)&0xf83e)|((green>>7)&0x7c0)|1;
  }
 }
}
