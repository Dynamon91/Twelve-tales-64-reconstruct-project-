#include "hill.h"
#include "return_alignment.h"
// Count uses modulo 2^32 arithmetic. Calibrate to the video output, then
// schedule against absolute source time. An idle book freezes the clock.
static void storyShow(u32 b,u32 start,u32 period,u32 n){
 if(n)while(timer()-start<n*period-period/4){}
 blank();VI[1]=FB(b);
}
static void storyFlush(Pixel*dst){
 for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"((char*)dst+j):"memory");
}
#include "glen_play.h"
static void storyDecode(u32 b,int k){
 Pixel *dst=(Pixel*)(0x80000000u+FB(b)+19200);
 unpack(storyPos[k],storyPos[k+1]-storyPos[k],(unsigned char*)0x80180000,32912);
 treeView(dst,-1);
 storyFlush(dst);
}
// Alternate choices re-enter the existing Berri route. Its placement in
// the second recording remains unconfirmed.
static int storyPick(u32*b,int k){
 int right=0;
 u32 prev=0x1000;
 for(;;){
  u32 pad=buttons()>>16,press=pad&~prev;prev=pad;
  if(press&0x4000)return -1;
  int pick=pad&0x200?0:pad&0x100?1:right;
  if(pick!=right){
   right=pick;*b^=1;
   if(right)loadPatch(BASE+BOOK2_POS,0x80000000u+FB(*b)+19200);
   else storyDecode(*b,k);
   blank();VI[1]=FB(*b);
  }
  if(press&0x9000)return right;
  blank();
 }
}
static void returnStory(u32 *b,int quick,u32 period){
 while(AI[3]&0x40000000u){}
 u32 now=0,start=0;
 if(!period){
 blank();now=timer();
 for(int j=0;j<10;j++)blank();
 period=(timer()-now)*6/25;
 }
 int fix=0;
 if(!quick)for(int i=0;i<500;i++){
  *b^=1;
  if(fix<NUM_REPAIR&&repairTime[fix]==i)storyDecode(*b,STORY_COUNT+fix++);
  else picture(*b,returning[i]);
  storyShow(*b,start,period,i);
  if(!i)start=timer();
 }
 for(int k=0;k<STORY_COUNT;k++){
  u32 n=storyTime[k];
  if(quick&&n<795)continue;
  *b^=1;storyDecode(*b,k);
  if(quick&&n==795)start=timer()-period*n;
  storyShow(*b,start,period,n);
  if(n==795){
   now=timer();
   int choice=storyPick(b,k);
   if(choice<0)return;
   if(choice){prizeClip(b,3);field(b,33);return;}
   start+=timer()-now;
  }
  // Load during the white page fade.
  if(n==848)loadPatch(BASE+HILL_POS,0x80090000u);
 }
 for(int frame=72668;frame<73176;){
  *b^=1;
  Pixel *dst=(Pixel*)(0x80000000u+FB(*b)+19200);
  hillDraw(dst,frame);
  storyFlush(dst);
  storyShow(*b,start,period,frame-71545);
  frame=nextHillFrame(frame);
 }
 while(timer()-start<1631*period){}
 glPlay(b,0);
}
