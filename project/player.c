void *memset(void *dst,int value,__SIZE_TYPE__ n){unsigned char*p=dst;while(n--)*p++=(unsigned char)value;return dst;}
void *memcpy(void *dst,const void *src,__SIZE_TYPE__ n){unsigned char *p=dst;const unsigned char *q=src;while(n--)*p++=*q++;return dst;}
typedef unsigned int u32;
typedef volatile u32 *regs;
#define VI ((regs)0xa4400000)
#define PI ((regs)0xa4600000)
#define AI ((regs)0xa4500000)
#define SI ((regs)0xa4800000)
#define PIF ((regs)0xa03e0000)
#define BASE 0x10100000u
#define IMAGE 115200u
#define PCM 5120u
#include "layout.h"
#define filmIndex ((const u32*)0x80190000u)
#define TOTAL 500
#define STILLS 50
#define FB(b) (0x110000u+0x30000u*(b))
#define AUDIO(b) (0x200000u+0x2000u*(b))
static void read_cart(u32 dst,u32 src,u32 size){
 while(PI[4]&3){}
 PI[0]=dst; PI[1]=src; PI[3]=size-1;
 while(PI[4]&3){}
 PI[4]=2;
}
static void blank(void){
 while(VI[4]>=500){}
 while(VI[4]<500){}
}
static u32 buttons(void){
 while(SI[6]&3){}
 for(int j=0;j<16;j++) PIF[j]=0;
 PIF[0]=0xff010401; PIF[1]=0xffffffff; PIF[2]=0xfe000000; PIF[15]=1;
 SI[0]=0x3e0000;SI[4]=0x1fc007c0;
 while(SI[6]&3){}
 SI[6]=0; SI[0]=0x3e0000; SI[1]=0x1fc007c0;
 while(SI[6]&3){}
 SI[6]=0;
 return (PIF[0]&0xc000)?0:PIF[1];
}
// Each record is independently seekable. No previous sound buffer is required.
static void queue(u32 i){
 u32 dst=AUDIO(i%3),size=soundLength[i];
 read_cart(0x206000,BASE+filmIndex[i+1]-size,size);
 const volatile unsigned char *src=(const volatile unsigned char*)0xa0206000u;
 volatile u32 *out=(volatile u32*)(0xa0000000u+dst);
 u32 sample=0;
 for(int k=0;k<40;k++){
  u32 bits=*src++,mask=(1u<<bits)-1,stream=0,n=0;
  for(int j=0;j<32;j++){
   while(n<bits){stream=(stream<<8)|*src++;n+=8;}
   n-=bits;
   u32 code=(stream>>n)&mask;
   sample=(sample+((code>>1)^(0u-(code&1))))&65535u;
   *out++=sample*65537u;
  }
 }
 AI[0]=dst;AI[1]=PCM;
}
static __attribute__((optimize("O2"))) void unpackAddress(u32 start,u32 size,unsigned char *dst,u32 count);
static void unpack(u32 start,u32 size,unsigned char *dst,u32 count){
 unpackAddress(BASE+start,size,dst,count);
}
static void decodePic(u32 b,u32 start,u32 n){
 unsigned char *dst=(unsigned char*)(0x80000000u+FB(b)+19200);
 unpack(start,n,dst,IMAGE);
 for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"(dst+j):"memory");
}
static void picture(u32 b,u32 i){decodePic(b,filmIndex[i],filmIndex[i+1]-filmIndex[i]-soundLength[i]);}
static void reward(u32 *b){
 for(u32 i=500;i<1010;i++){
  *b^=1;picture(*b,i);
  if(i==500){blank();VI[1]=FB(*b);queue(i);queue(i+1);}
  else{
   while(AI[3]&0x80000000u){}
   if(i+1<1010)queue(i+1);
   blank();VI[1]=FB(*b);
  }
 }
 while(AI[3]&0x40000000u){}
}
#include "field.h"
static u32 timer(void){u32 n;__asm__ volatile("mfc0 %0,$9":"=r"(n));return n;}
static __attribute__((optimize("O2"))) void unpackAddress(u32 start,u32 size,unsigned char *dst,u32 count){
 read_cart(0x40000,start,size);
 for(u32 j=0;j<size;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80040000+j):"memory");
 const unsigned char *in=(const unsigned char*)0x80040000;
 unsigned char *end=dst+count;
 while(dst<end){
  unsigned tag=*in++,n=tag>>4,k;
  if(n==15)do{k=*in++;n+=k;}while(k==255);
  while(n--)*dst++=*in++;
  if(dst==end)break;
  int off=in[0]+256*in[1];in+=2;
  n=4+(tag&15);
  if(n==19)do{k=*in++;n+=k;}while(k==255);
  while(n--){*dst=dst[-off];dst++;}
 }
}
// loadPatch
static void loadPatch(u32 pos,u32 address){
 unsigned char *dst=(unsigned char*)address;
 for(;;){
  read_cart(0x40000,pos,8);
  u32 n=((regs)0xa0040000)[0],size=((regs)0xa0040000)[1];
  if(!n)break;
  unpackAddress(pos+8,size,dst,n);
  dst+=n;pos+=8+size;
 }
 for(u32 j=address;j<(u32)dst;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"(j):"memory");
}
static void gallery(u32 b,u32 i){
 unsigned char *out=(unsigned char*)(0x80000000u+FB(b)+19200);
 unpack(still[i],still[i+1]-still[i],out,IMAGE);
 for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"(out+j):"memory");
}
static void treeView(Pixel *dst,int frame){
 if(frame<0){}
 else if(frame<192)unpack(branches[frame],branches[frame+1]-branches[frame],(unsigned char*)0x80180000,32912);
 else{
  static const u32 js[]={J0_POS,J1_POS,J2_POS,J3_POS,J4_POS,J5_POS,J6_POS,J7_POS,J8_POS,J9_POS};
  loadPatch(BASE+js[frame-192],0x80180000u);
  for(u32 j=0;j<32912;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80180000+j):"memory");
 }
 const Pixel *pal=(const Pixel*)0x80180000;
 const unsigned char *data=(const unsigned char*)(pal+256);
 for(int y=0;y<180;y++){
  const unsigned char *line=data+240*(3*y/4);
  for(int x=0;x<240;x+=3){
   Pixel a=pal[line[x]],b=pal[line[x+1]],c=pal[line[x+2]];
   *dst++=a;*dst++=a;*dst++=b;*dst++=c;
  }
 }
}
static void prizeClip(u32 *buf,int third){
 u32 start=0,period=0,count=third==4?484:third==3?160:third==2?22:third?160:168;
 u32 k=third==2?328:third?168:0,pos=CLIP_POS;
 if(third==4){pos=LESSON_POS;k=0;}
 else if(third==3){pos=ARRIVAL_POS;k=0;}
 else for(u32 j=0;j<k;j++)pos+=clipSize[j];
 for(u32 i=0;i<count;i++,k++){
  u32 size=third==4?lessonSize[k]:third==3?arrivalSize[k]:clipSize[k];
  unpack(pos,size,(unsigned char*)0x80180000,third==4?32912:19648);
  pos+=size;
  const Pixel *pal=(const Pixel*)0x80180000;
  const unsigned char *src=(const unsigned char*)(pal+256);
  *buf^=1;
  Pixel *dst=(Pixel*)(0x80000000u+FB(*buf)+19200);
  if(third==4)treeView(dst,-1);
  else for(int y=0;y<180;y++){
   const unsigned char *row=src+184*(y*104/180);
   for(int x=0,u=0;x<320;x++,u+=23)dst[y*320+x]=pal[row[u/40]];
  }
  for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"((char*)dst+j):"memory");
  if(i)while(timer()-start<i*period-period/14){}
  blank();VI[1]=FB(*buf);
  if(!i){
   start=timer();
   for(int t=0;t<4;t++)blank();
   period=((timer()-start)*(third==3?18u:9u))/5u;
  }
 }
 while(timer()-start<count*period-period/7){}
}
static int field(u32 *buf,u32 barn){
 if(barn==32){
  int pick=0;
  u32 prev=0xffff;
  for(;;){
   *buf^=1;
   loadPatch(BASE+(pick?BOOK2_POS:BOOK_POS),0x80000000u+FB(*buf)+19200);
   blank();VI[1]=FB(*buf);
   u32 pad=buttons()>>16,press=pad&~prev;prev=pad;
   if(press&0x5000)return 0;
   if(press&0x200)pick=0;
   if(press&0x100)pick=1;
   if(press&0x8000){
    if(pick)prizeClip(buf,3);else barn=0;
    break;
   }
  }
 }
 loadPatch(BASE+(barn>=32?BERRI_POS:barn?LOFT_POS:ROUTE_POS),0x80000000u+0x90000);
 for(u32 j=0;j<241728;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80090000u+j):"memory");
 loadPatch(BASE+(barn>=32?BERRI2_POS:barn?BARN_POS:TRAIL_POS),0x80000000u+0x60000);
 for(u32 j=0;j<161792;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80060000u+j):"memory");
 while(AI[3]&0x40000000u){}
 World w;reset(&w,barn>=32?19:barn?16:0);
 if(barn>=48)w.training=barn==48?1:barn==64?2:barn==80?3:barn==96?4:barn==112?5:barn==128?6:barn==144?7:barn==160?8:barn==176?9:barn==192?10:11;
 u32 ridgePeriod=1562500,last=timer(),old=0xffff,elapsed=0,edges=0;
 for(;;){
   u32 packet=buttons(),pad=packet>>16;
   edges|=pad&~old;old=pad;
   if(((edges&0x1000)&&w.level!=30)||((edges&0x2000)&&w.level<19&&!((w.level==3||w.level==16||w.level==17)&&w.h)))break;
   u32 now=timer();elapsed+=now-last;last=now;
   if(elapsed>4687500)elapsed=4687500;
   u32 interval=w.ridgeTime?ridgePeriod:1562500;
   while(elapsed>=interval){
     step(&w,pad,edges,(signed char)(packet>>8),(signed char)packet);
     edges=0;elapsed-=interval;
   }
   if(w.level==30&&w.rest)return 1;
   if(w.training){
    if(w.training>=2){
     if(w.training>=5){
      static const u32 patch[]={SHORE_ROM,STOMP_ROM,DUO_ROM,CANAL_ROM,BROOK_ROM,BASIN_ROM,LESSON3_ROM};
      loadPatch(patch[w.training-5],0x80090000u);
     }
     else loadPatch(BASE+(w.training==2?RIDGE_POS:w.training==3?MILL_POS:POOL_POS),0x80000000u+0x90000);
     reset(&w,19+w.training);w.ridgeTime=w.level>=23?0:1;
     blank();u32 start=timer();for(int j=0;j<10;j++)blank();ridgePeriod=(timer()-start)/5;
    }else{
    prizeClip(buf,4);
    loadPatch(BASE+FARM_POS,0x80000000u+0x90000);
    reset(&w,20);}
    for(u32 j=0;j<241728;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80090000u+j):"memory");
    last=timer();elapsed=edges=0;old=0xffff;
   }
   if(w.door){prizeClip(buf,2);travel(&w,17);last=timer();elapsed=edges=0;old=0xffff;}
   if(w.prize){
     if(w.prize==1&&!w.carpet)w.carpet=1;
     prizeClip(buf,w.prize==2);w.prize=0;w.book=1;last=timer();elapsed=edges=0;old=0xffff;
   }
   if(w.pending){
     reward(buf);w.pending=0;last=timer();elapsed=edges=0;old=0xffff;
   }
   *buf^=1;
   Pixel *dst=(Pixel*)(0x80000000u+FB(*buf)+19200);
   if(w.book&&w.hop){
    loadPatch(BASE+JBOOK_POS,0x80000000u+FB(*buf)+19200);
    blank();VI[1]=FB(*buf);continue;
   }
   if(w.card){
     loadPatch(BASE+(w.card==1?CARD0_POS:w.card==2?CARD1_POS:CARD2_POS),0x80000000u+FB(*buf)+19200);
     blank();VI[1]=FB(*buf);continue;
   }
   if(w.guide){
     loadPatch(BASE+SIGN_POS,0x80000000u+FB(*buf)+19200);
     blank();VI[1]=FB(*buf);continue;
   }
   if(w.level==30&&w.book){
    int k=0;
    while(k+1<PAGE_COUNT&&pageTime[k+1]<=w.wait*5/6)k++;
    unpack(pageOff[k],pageOff[k+1]-pageOff[k],(unsigned char*)0x80180000,32912);
    treeView(dst,-1);
   }else if(w.ridgeTime){
    int k=w.level==23?(w.lesson==0?1417:w.lesson==1?1454:1470)+(w.ridgeTime-1)*5/24:w.level==22?1302+(w.ridgeTime-1)*5/42:1011+ridgeSample(&w);
    unpack(filmIndex[k],filmIndex[k+1]-filmIndex[k],(unsigned char*)0x80180000,32912);
    treeView(dst,-1);
   }else if(w.scene)treeView(dst,191+w.scene);
   else if(w.swing)treeView(dst,treeFrame(&w));
   else draw(&w,dst,(const Pixel*)0x80220000u);
   for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"((char*)dst+j):"memory");
   blank();VI[1]=FB(*buf);
 }
 return 0;
}
// The return to the opening starts 49 pictures before the recording's frame 0.
// Present 49 frames in 118 nominal NTSC intervals. Decode into the back buffer.
static u32 returnLogo(u32 *b){
 u32 mark=0,period=0;
 for(int i=0;i<49;i++){
  *b^=1;
  Pixel *dst=(Pixel*)(0x80000000u+FB(*b)+19200);
  unpackAddress(restartPos[i],restartSize[i],(unsigned char*)0x80180000,32912);
  treeView(dst,-1);
  for(u32 j=0;j<IMAGE;j+=16)__asm__ volatile("cache 0x15,0(%0)"::"r"((char*)dst+j):"memory");
  blank();VI[1]=FB(*b);
  if(!i)mark=timer();
  if(i==10)period=(timer()-mark)/10;
  int delay=((i+1)*12+2)/5-(i*12+2)/5;
  // Expansion and presentation already consume two VI intervals in the test core.
  for(int j=2;j<delay;j++)blank();
 }
 return period;
}
#include "story.h"
void run(void){
 read_cart(0x190000,BASE+INDEX_POS,INDEX_BYTES);
 for(u32 j=0;j<INDEX_BYTES;j+=16)__asm__ volatile("cache 0x11,0(%0)"::"r"(0x80190000u+j):"memory");
 loadPatch(FIELD_ROM,0x80220000u);
 loadPatch(BASE+ACTORS_POS,0x8030d800u);
 loadPatch(BASE+LAKE_POS,0x80000000u+0x220000+1138704);
 loadPatch(BASE+GLADE_POS,0x80000000u+0x1a0000);
 

 loadPatch(BASE+COMBAT_POS,0x80000000u+0xd0000);
 loadPatch(BASE+CBEND_POS,0x80000000u+0xf3000);
 loadPatch(BASE+JUMP_POS,0x80000000u+0x20d000);
 VI[0]=0;
 for(int b=0;b<2;b++)for(int k=0;k<38400;k++) ((regs)(0xa0000000u+FB(b)))[k]=0x00010001;
 picture(1,0);
 VI[1]=FB(1);VI[2]=320;VI[3]=2;VI[4]=0;
 VI[5]=0x03e52239;VI[6]=525;VI[7]=0xc15;VI[8]=0x0c150c15;
 VI[9]=0x006c02ec;VI[10]=0x002501ff;VI[11]=0x000e0204;
 VI[12]=512;VI[13]=1024;VI[0]=0x320e;
 AI[2]=1; AI[4]=1520; AI[5]=15;
 u32 old=0,b=1,i=1,n=0,playing=1,dirty=0;
 queue(0);queue(1);
 for(;;){
   if(playing){
     b^=1;picture(b,i);
     if(!i){blank();VI[1]=FB(b);queue(0);queue(1);}
     else {
       while(AI[3]&0x80000000u){}
       if(i+1<TOTAL)queue(i+1);
       blank();VI[1]=FB(b);
     }
     if(++i==TOTAL){playing=0;dirty=1;n=0;}
   } else if(dirty){
     while(AI[3]&0x40000000u){}
     b^=1;gallery(b,n);
     blank();VI[1]=FB(b);dirty=0;
   } else blank();
   u32 state=buttons()>>16,pressed=state&~old;old=state;
   if((state&0xc000)&&(pressed&0x1000)){
    fnPlay(&b,(state&0x4000)!=0,(state&4)?FZ_ROOM:(state&8)?FZ_HIVE:(state&1)?FZ_LEAVES:0,0,0);
    playing=0;dirty=1;old=0xffff;n=0;
   }else if((state&7)&&(pressed&0x1000)){sqPlay(&b,(state&1)!=0,(state&4)!=0,0,0);playing=0;dirty=1;old=0xffff;n=0;}
   else if((state&0x308)&&(pressed&0x1000)){crPlay(&b,(state&0x100)!=0,(state&8)!=0,0);playing=0;dirty=1;old=0xffff;n=0;}
   else if((state&0xc00)&&(pressed&0x1000)){glPlay(&b,(state&0x400)!=0);playing=0;dirty=1;old=0xffff;n=0;}
   else if((state&48)&&(pressed&0x1000)){returnStory(&b,(state&32)!=0,0);playing=0;dirty=1;old=0xffff;n=0;}
   else if(pressed&0x2000){int restart=field(&b,(state&0x8030)==0x8030?208:(state&0x4030)==0x4030?192:(state&0x34)==0x34?176:(state&0x32)==0x32?160:(state&0x31)==0x31?144:(state&0x38)==0x38?128:(state&0x230)==0x230?112:(state&0x130)==0x130?96:(state&0x830)==0x830?80:(state&0x430)==0x430?64:state&48);old=0xffff;playing=restart;dirty=!restart;n=0;if(restart){u32 rate=returnLogo(&b);returnStory(&b,0,rate);playing=0;dirty=1;old=0xffff;}}
   else if(pressed&0x1000){while(AI[3]&0x40000000u){}playing=1;i=0;dirty=0;}
   else if(pressed&0xc300){
     if(playing){playing=0;n=0;}
     else if(pressed&0x4200)n=n?n-1:STILLS-1;
     else n=(n+1)%STILLS;
     dirty=1;
   }
 }
}
