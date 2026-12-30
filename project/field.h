typedef unsigned short Pixel;
typedef struct {int level,x,z,vx,vz,h,vy,cx,cz,pan,zoom,face,step,idle,collected,nuts,ticks,hit,struck,talk,flash,last,stomp,broken,burst,gift,pending,gate,dive,swam,swing,launched,lesson,book,reply,delay,roof,guide,chase,stage,card,wait,spin,mask,bx,bz,prize,scene,stageTime,hop,carpet,sling,landing,frog,door,heal,defeated,loot,loose,pump,damage,cool,hint,angle,training,dash,dirX,dirZ,rest,target,knock,scored,night,friendX,friendZ,called,look,tilt,wide,ridgeTime,release;} World;
static int clamp(int n,int a,int b){return n<a?a:n>b?b:n;}
static int abs_i(int i){return i<0?-i:i;}
static int approach(int x,int t,int rate){return x+clamp(t-x,-rate,rate);}
static int center(int z){return ((20+((238-124)*11)/10)*z-33792)/300;}
// Ground is piecewise linear along the path. World Y increases upward.
static int terrain(int level,int z){
 if(level==22)return (z-270)/6;
 if(level==11)return clamp((480-z)/5,0,35);
 if(level==13)return clamp((z-290)/4,0,53);
 if(level==9)return clamp((z-292)/3,0,69);
 if(level==10)return clamp((z-426)/4,0,24);
 if(level==0)return clamp((z-292)/8,0,24);
 if(level==1)return clamp((90-abs_i(z-337))/12,0,7);
 return 0;
}
static int deck(int x,int z){return x>=6&&x<=84&&z>=306&&z<=384;}
static int blocked(int x,int z){return x>=-2&&x<=92&&z>=298&&z<=392;}
static int aboard(World *w);
static int bend(int z){int v=clamp(z-295,0,255);return 24-v*v/640;}
static int awning(int x,int z){return z>=385&&x>=-65&&x<=95;}
static const int stepZ[]={342,407,461},stepH[]={28,84,98};
static int stairFloor(int z){return z>=461?98:z>=407?84:z>=342?28:0;}
static int barnDeck(int x,int z){return abs_i(x)>=45&&z>=345&&z<=421;}
static int loftBox(int x,int z){return x>=-57&&x<=-17&&z<=321;}
#include "pumpkin.h"
static int surface(World *w){
 if(w->level==17&&cageTop(w->x,w->z))return 46;
 if(w->level==18)return loftBox(w->x,w->z)?36:0;
 if(w->level==17&&barnBox(w,w->x,w->z))return 36;
 if(w->level==15)return stairFloor(w->z);
 if(w->level==8&&awning(w->x,w->z))return 112;
 if(aboard(w))return 13;
 if(w->level==2&&deck(w->x,w->z))return 36;
 return terrain(w->level,w->z);
}
#include "room.h"
#include "actors.h"
#include "water.h"
#include "glade.h"
static int trailCenter(int level,int z){
 return level==9?clamp((z-403)/3,-41,42):clamp((426-z)/4,-26,34);
}
#include "trail.h"
#include "route.h"
#include "combat.h"
#include "jump.h"
#include "barn.h"
#include "berri.h"
#include "training.h"
#include "ridge.h"
#include "mill.h"
#include "pool.h"
#include "shore.h"
#include "stomp.h"
#include "canal.h"
#include "duo.h"
#include "brook.h"
#include "basin.h"
#include "lesson3.h"
static void reset(World *w,int level){
 w->ridgeTime=w->release=0;
 w->night=w->friendX=w->friendZ=w->called=w->look=w->tilt=w->wide=0;
 w->training=w->dash=w->dirX=w->dirZ=w->rest=w->knock=w->scored=0;w->target=-68;
 w->hint=w->angle=w->pump=w->damage=w->cool=0;
 w->loose=w->door=w->heal=w->defeated=w->loot=0;
 w->level=level;w->z=level==2?345:304;w->x=level==2?-60:level?center(304):-28;
 w->scene=w->stageTime=w->hop=w->carpet=w->sling=w->landing=w->frog=0;
 w->stage=w->card=w->wait=w->spin=w->mask=w->bx=w->bz=w->prize=0;
 w->chase=w->guide=w->reply=w->delay=w->roof=w->book=0;
 w->swing=w->launched=w->lesson=0;
 w->idle=w->collected=w->broken=w->stomp=w->burst=0;
 w->nuts=w->ticks=w->hit=w->struck=w->talk=w->flash=w->last=0;
 w->dive=w->swam=w->gift=w->pending=w->gate=0;
 if(level>=4)w->x=0;
 if(level==20){w->x=52;w->z=357;w->face=3;}
 if(level==18){w->x=94;w->z=451;}
 if(level==7)w->x=bend(w->z);
 if(level==3){w->x=-35;w->z=337;}
 w->vx=w->vz=w->h=w->vy=w->cx=w->cz=w->pan=w->zoom=w->face=w->step=0;
 if(level==20)w->face=3;
 if(level==21)w->z=464;
 if(level==22){w->face=1;w->z=280;}
 if(level==23){w->face=1;w->z=285;w->cx=0;w->cz=20;}
 if(level==24){w->swam=1;w->z=289;w->cz=41;}
 if(level==25)w->z=280;
 if(level==26)w->z=360;
 if(level==27){w->x=55;w->z=280;w->friendX=-1;w->friendZ=310;w->called=1;}
 if(level==28){w->x=76;w->z=0;w->friendX=28;w->friendZ=0;w->idle=w->called=1;}
 if(level==30){w->x=w->z=0;w->target=70577;}
 if(level==29){w->x=w->z=0;w->target=69381;w->idle=1;}
}
static void barnChange(World*w,int level){
 int loot=w->loot,loose=w->loose,pump=w->pump,damage=w->damage;
 reset(w,level);
 w->loot=loot;w->loose=loose;w->pump=pump;w->damage=damage;
}
static void travel(World *w,int level){
 int hop=w->hop,carpet=w->carpet,sling=w->sling,frog=w->frog;
 int stage=w->stage,mask=w->mask;
 int roof=w->roof,lesson=w->lesson,gift=w->gift,nuts=w->nuts,collected=w->collected,struck=w->struck,broken=w->broken;
 reset(w,level);
 w->hop=hop;w->carpet=carpet;w->sling=sling;w->frog=frog;
 w->stage=stage;w->mask=mask;
 if(stage==1)w->stage=2;
 if(stage==3&&mask==3)w->stage=4;
 w->roof=roof;w->lesson=lesson;w->gift=gift;w->nuts=nuts;w->collected=collected;w->struck=struck;w->broken=broken;
}
// Clock in thirtieths. Every 12 ticks cover five packed images.
static int treeFrame(World *w){return (w->swing-1)*5/12;}
static __attribute__((optimize("Os"))) void step(World *w,u32 pad,u32 edge,int sx,int sy){
 if(w->prize||w->training)return;
 if(w->level==30){if(!w->book&&(pad&4)&&(edge&16384))reset(w,30);else lesson3Step(w,pad,edge,sx,sy);return;}
 if(w->level==29&&w->z>=1600&&!w->h&&(edge&32)){w->training=11;return;}
 if(w->level==29){if((pad&4)&&(edge&16384))reset(w,29);else basinStep(w,pad,edge,sx,sy);return;}
 if(w->level==28&&w->z>=1570&&!w->h&&!brookWet(w->x,w->z)&&(edge&32)){w->training=10;return;}
 if(w->level==28){if((pad&4)&&(edge&16384))reset(w,28);else brookStep(w,pad,edge,sx,sy);return;}
 if(w->level==27&&w->x< -148&&!w->h&&(edge&32)){w->training=9;return;}
 if(w->level==26&&w->scored&&(edge&32)){w->training=8;return;}
 if(w->level==26||w->level==27){if((pad&4)&&(edge&16384))reset(w,w->level);else duoStep(w,pad,edge,sx,sy);return;}
 if(w->level==25&&w->scored>=2&&(edge&32)){w->training=7;return;}
 if(w->level==25){if((pad&4)&&(edge&16384))reset(w,25);else patchStep(w,pad,edge,sx,sy);return;}
 if(w->level==24&&w->z>=370&&w->z<470&&!w->h&&(edge&32)){w->training=6;return;}
 if(w->level==24){if((pad&4)&&(edge&16384))reset(w,24);else shoreStep(w,pad,edge,sx,sy);return;}
 if(w->level==23&&w->lesson==3&&w->swam&&!w->dive&&(edge&32)){w->training=5;return;}
 if(w->level==23){if((pad&4)&&(edge&16384))reset(w,23);else poolStep(w,pad,edge,sx,sy);return;}
 if(w->level==22&&!w->ridgeTime&&w->z>=440&&(edge&32)){w->training=4;return;}
 if(w->level==20&&(edge&32)){w->training=2;return;}
 if(w->level==22&&w->ridgeTime){
  if((edge&16)||++w->ridgeTime>958)w->ridgeTime=0;
  return;
 }
 if(w->ridgeTime){ridgeStep(w,edge);return;}
 if(w->level==19){
  if(w->hint==3&&(edge&16)){w->training=1;return;}
  if(!w->hint&&w->z>=362)w->hint=1;
  if(w->hint==1&&(pad&0x6000)==0x6000)w->hint=2;
  if(edge&3){
   w->angle=(w->angle+((edge&1)?1:2))%3;
   if(w->hint==2)w->hint=3;
  }
 }
 if(w->scene){
  if(w->scene==3&&(edge&32))w->sling=1;
  if((edge&0xc000)||(w->scene==3&&(edge&32))||!--w->stageTime){
   w->stageTime=63;
   if(w->scene==2)travel(w,14);
   else if(w->scene==6){w->carpet=2;w->scene=0;}
   else if(w->scene==10){w->frog=1;w->scene=0;}
   else ++w->scene;
  }
  return;
 }
 if(w->landing)--w->landing;
 if(w->card){
  if((edge&0xc000)||!--w->wait){
   if(w->card==1)w->stage=2;
   w->card=0;
  }
  return;
 }
 if(w->guide){
  if((edge&0xc000)||!--w->guide){w->guide=0;w->chase=1;}
  return;
 }
 if(w->book){
  if(edge&0xc008){
   w->book=0;
   if(w->carpet==1){w->scene=1;w->stageTime=63;}
  }
  return;
 }
 if((w->gift||w->stage==5||w->hop)&&!w->swing&&!w->talk&&(edge&8)&&(pad&0x4000)){
  w->book=1;return;
 }
 if(w->chase&&w->chase<54)++w->chase;
 if(w->delay&&!--w->delay)w->reply=0;
 int ride=aboard(w)&&!w->h,prev=raftX(w);
 w->ticks=(w->ticks+1)%240;
 if(ride)w->x=clamp(w->x+raftX(w)-prev,-106,106);
 if(w->level==3)advanceFight(w);
 if(w->card||w->prize||w->door)return;
 if((w->level==3||w->level==16||w->level==17)&&w->h&&(edge&0x2000)){
  w->stomp=1;w->vy=-17;w->vx=w->vz=0;
 }
 pumpkinTick(w);
 if(w->hit)--w->hit;
 if(w->flash)--w->flash;
 if(w->level==14&&(edge&32)){w->sling=!w->sling;return;}
 if(w->level<16&&(edge&0x30)){
  int next=w->level+((edge&16)?1:-1);
  if(next<0)next=10;
  if(next==11&&w->level==10)next=0;
  if(w->level==13&&next==14)next=3;
  if(w->level==3&&w->stage==5&&next==4)next=14;
  if(next==16)next=11;
  travel(w,next);return;
 }
 if((edge&0x4000)&&(pad&4)){reset(w,w->level);return;}
 if(w->swing){
  int frame=treeFrame(w);
  if((edge&0x8000)&&frame>=116){
   w->lesson=1;w->swing=0;w->launched=15;
   w->x=-67;w->z=388;w->h=38;w->vy=11;
   w->vx=8;w->vz=4;w->face=2;return;
  }
  ++w->swing;
  if(treeFrame(w)>=192)w->swing=366;
  return;
 }
 if(w->level==4&&!w->h&&(edge&0x4000)&&nearActor(w,-78,392,126)){
  w->swing=w->lesson?366:1;w->vx=w->vz=0;return;
 }
 if(w->talk){
  if(edge&0xc000){if(w->talk==5)travel(w,3);else ++w->talk;}
  return;
 }
 if(w->level==8&&(edge&0x4000)&&!(pad&8)){
  w->reply=w->reply==1?2:1;w->delay=95;return;
 }
 if(w->level==5){
  if(pad&0x4000)w->swam=1;
  w->dive=approach(w->dive,(pad&0x4000)&&!ride&&!w->h?28:0,2);
 }else if(w->level==3&&w->stage>=2&&(edge&0x4000)){
  int run=(pad&0xf00)||abs_i(sx)>36||abs_i(sy)>36||abs_i(w->vx)+abs_i(w->vz)>=4;
  if(!w->spin&&!w->burst&&((w->stage==2&&w->h&&!w->stomp)||(w->stage==3&&!w->h&&run)))w->spin=12;
 }else if(w->level==20&&w->night&&(pad&8192)&&(edge&16384)){
  w->called=1;w->friendX=w->x>0?-106:106;w->friendZ=450;
  return;
 }else if(edge&0x4000){
  if(!w->level&&nearActor(w,51,354,105)&&!w->h){
   w->talk=1;w->face=2;w->idle=1;w->vx=w->vz=0;
  }else if(w->level==3){
   if(!w->hit&&nearActor(w,28,355,76)&&!w->h){
    w->hit=19;w->face=w->x<28?2:3;w->struck=1;w->idle=1;
    w->vx=w->vz=0;
   }
  }
  return;
 }
 if(w->hit>13){
  w->x=approach(w->x,w->face==2?-9:65,9);
  w->z=approach(w->z,335,12);return;
 }
 if(w->hit>5)return;
 int mx=(pad&0x300)?((pad&256)?6:-6):clamp(sx/12,-6,6);
 int mz=(pad&0xc00)?((pad&2048)?6:-6):clamp(sy/12,-6,6);
 if(abs_i(mx)+abs_i(mz)>8){mx=mx*3/4;mz=mz*3/4;}
 if(w->level==5&&!ride&&!w->h){
  int speed=(pad&0x4000)?5:3;
  mx=clamp(mx,-speed,speed);mz=clamp(mz,-speed,speed);
 }
 if(w->level==19&&w->angle){
  int t=mx;mx=w->angle==1?mz:-mz;mz=w->angle==1?-t:t;
 }
 if(w->level==20){
  if(edge&16){w->night^=1;w->called=0;}
  if(edge&4)w->wide^=1;
  w->look=(pad&8)&&!w->dash&&!w->h;
  if(w->look){
   w->pan=clamp(w->pan+mx,-65,65);
   w->tilt=clamp(w->tilt+mz/2,-14,18);
   mx=mz=w->vx=w->vz=0;edge&=~0x8002;
  }else{
   w->pan=approach(w->pan,0,6);w->tilt=approach(w->tilt,0,3);
   chargeStep(w,pad,edge,&mx,&mz);
  }
  if(w->called){
   w->friendX=approach(w->friendX,w->x+(w->face==2?-83:83),7);
   w->friendZ=approach(w->friendZ,w->z+20,7);
  }
 }
 if(w->launched){
  --w->launched;mx=clamp(mx+8,4,10);mz=clamp(mz+4,-2,7);
 }
 w->vx=approach(w->vx,mx,2);w->vz=approach(w->vz,mz,2);
 int ox=w->x,oz=w->z,oldFloor=surface(w);
 if(!w->dash&&(edge&0x8000)&&!w->h&&!w->dive&&!(w->level==8&&oldFloor==112))w->vy=w->level==8&&w->z>=333&&w->z<385&&w->x>=-65&&w->x<=95?21:13;
 if(w->level==15&&w->vy==13&&!w->h){
  w->vy=oldFloor>=84?9:(w->landing?16:13);w->landing=0;
 }
 int airborne=w->vy||w->h;
 int worldY=oldFloor+w->h+w->vy;
 if(airborne)w->vy-=2;
 int nz=clamp(oz+w->vz,265,w->level==1?400:480);
 int mid=w->level==1?center(nz):0,limit=w->level==1?17:106;
 if(w->level==21){
  limit=43;
  if(oz==265&&mz<0&&airborne){w->training=3;return;}
 }
 if(w->level==22)limit=44;
 if(w->level==10&&nz<=426&&nz>=284){mid=trailCenter(10,nz);limit=52;}
 if(w->level==7){mid=bend(nz);limit=47;}
 if(w->level==15){
  limit=75;
  if(stairFloor(nz)>oldFloor&&worldY<stairFloor(nz)){nz=oz;w->vz=0;}
 }
 int nx=clamp(ox+w->vx,mid-limit,mid+limit);
 if(w->level==20&&abs_i(nx+50)<24&&abs_i(nz-442)<23){
  if(abs_i(ox+50)>=24){nx=ox;w->vx=0;}else{nz=oz;w->vz=0;}
 }
 if(w->level==18&&!oldFloor&&worldY<36&&loftBox(nx,nz)){
  nx=ox;nz=oz;w->vx=w->vz=0;
 }
 if(w->level==17){
  if(!oldFloor&&worldY<36&&barnBox(w,nx,nz)){nx=ox;nz=oz;w->vx=w->vz=0;}
  if(oldFloor<46&&worldY<46&&cageTop(nx,nz)){
   if(oz<=440)nz=440;else nx=ox;
  }
  if(w->stomp&&nx>0&&barnBox(w,nx,nz)&&worldY<=36){
   w->pump=1;w->loot|=2;
  }
 }
 if(w->level==16&&!w->defeated&&abs_i(nx+25)<39&&abs_i(nz-392)<(airborne?42:32)&&worldY<28){
  if(airborne&&w->vy<0)w->defeated=1;
  else if(!airborne){nx=ox;nz=oz;w->vx=w->vz=0;}
 }
 if(w->level==11&&abs_i(nx-43)<14&&abs_i(nz-378)<14){
  if(abs_i(ox-43)>=14){nx=ox;w->vx=0;}else{nz=oz;w->vz=0;}
 }
 if(w->level==8){
  if(awning(nx,nz)&&worldY<112&&oldFloor==0){
   if(oz<385)nz=384;else nx=ox;
  }
 }
 if(w->level==2&&worldY<36&&oldFloor==0){
   if((blocked(nx,oz)&&!blocked(ox,oz))||deck(nx,oz)){nx=ox;w->vx=0;}
   if((blocked(nx,nz)&&!blocked(nx,oz))||deck(nx,nz)){nz=oz;w->vz=0;}
 }
 if(w->level==3&&abs_i(nx-28)<16&&abs_i(nz-355)<16){
  nx=ox;nz=oz;w->vx=w->vz=0;
 }
 if(w->level==4&&abs_i(nx+78)<23&&nz>388){
  if(oz<=388)nz=388;else nx=ox;
 }
 w->x=nx;w->z=nz;
 int floorY=surface(w);
 if(!airborne&&oldFloor-floorY<4)worldY=floorY;
 w->h=worldY-floorY;
 if(w->h<=0){
  if(w->level==15&&airborne)w->landing=6;
  if(w->stomp&&w->struck&&!w->broken&&nearActor(w,-57,337,36)){
   w->broken=1;w->stage=1;scatter(w,-57,337);
  }
  w->h=w->vy=w->stomp=0;
 }
 if(w->level==8&&floorY==112&&!w->h)w->roof=1;
 if(w->level==2&&floorY==36&&w->h<=10&&abs_i(nx-45)<24&&abs_i(nz-345)<24)w->collected=1;
 if(w->level==21&&abs_i(nx-20)<28&&abs_i(nz-303)<28&&w->h<34)w->collected=1;
 gather(w);
 if(w->level==6&&!w->gift&&w->h<34&&nearActor(w,28,430,38)){
  w->gift=w->pending=1;w->vx=w->vz=0;
 }
 if(w->level==13&&!w->chase&&!w->h&&nz>=355){
  w->guide=84;w->vx=w->vz=0;return;
 }
 if(w->level==14&&w->z>=362&&w->carpet<2&&!w->h){
  w->vx=w->vz=0;w->scene=3;w->stageTime=84;return;
 }
 if(w->level==15&&!w->frog){
  w->scene=7;w->stageTime=63;return;
 }
 if(w->level==15&&!w->hop&&w->z>=461&&abs_i(w->x)<34&&w->h<25){
  w->hop=1;w->prize=2;w->vx=w->vz=0;return;
 }
 if(w->level==20&&w->dash&&!w->knock&&abs_i(nx-w->target)<32&&abs_i(nz-357)<26){
  w->knock=32;w->scored=1;
  w->target=clamp(w->target+(w->dirX>0?38:-38),-106,106);
  w->dash=w->vx=w->vz=0;
 }
 int forward=mz>0&&nz==(w->level==1?400:480)&&w->level!=8;
 if(w->level==17&&oldFloor==36&&ox<0&&w->h>=45){
  barnChange(w,18);return;
 }
 if(w->level==18&&!w->h){
  if(abs_i(nx)<75&&nz>321&&nz<423){
   barnChange(w,17);
   w->h=92;w->z=375;return;
  }
  if(nz>=423&&abs_i(nx+55)<17)w->loose|=1;
  if(nz<=321&&abs_i(nx-47)<17)w->loose|=2;
  if(nz<=321&&abs_i(nx-94)<17)w->loose|=4;
 }
 if(w->level==17&&floorY==36&&!w->h&&abs_i(nx)>=64&&abs_i(nz-383)<25)w->loot|=nx<0?1:2;
 if(w->level==16&&!w->h){
  if(w->defeated&&!w->heal&&abs_i(nx+25)<37&&abs_i(nz-392)<27){w->heal=1;w->flash=54;}
  if(w->defeated&&abs_i(nx)<33&&nz>=460)w->door=1;
 }
 if(w->level>=15)forward=0;
 if(w->level==8&&mx>0&&nx==106)forward=1;
 int back=w->level<16&&mz<0&&nz==265&&w->level>0;
 if((forward||back)&&!w->h){
  if(++w->gate>=6){
   int next=w->level+(forward?1:-1);
   if(forward&&w->level==12&&nx>=48)next=8;
   if(w->level==13&&next==14)next=3;
   if(w->level==14&&back)next=3;
   travel(w,next);
   if(back){
    w->z=w->level==1?377:452;
    if(w->level==1)w->x=center(w->z);
    if(w->level==8){w->x=82;w->z=320;}
    if(w->level==7)w->x=bend(w->z);
   }
   return;
  }
 }else w->gate=0;
 if(nx!=ox||nz!=oz){
  w->step=(w->step+abs_i(nx-ox)+abs_i(nz-oz))%60;
  w->face=abs_i(nx-ox)>abs_i(nz-oz)?(nx<ox?3:2):(nz>oz?1:0);
  w->idle=0;
 }else w->idle=(w->idle+1)%140;
 if(w->level!=20){
 w->pan=clamp(w->pan+((pad&1)?3:0)-((pad&2)?3:0),-35,35);
 w->zoom=clamp(w->zoom+((pad&8)?4:0)-((pad&4)?4:0),-28,32);
 }else w->zoom=approach(w->zoom,w->wide?-55:0,5);
 w->cx=approach(w->cx,clamp(w->x/3+(w->level==20?0:w->pan),-36,36),3);
 if(w->x-w->cx>120)w->cx=w->x-120;
 if(w->x-w->cx< -120)w->cx=w->x+120;
 w->cz=approach(w->cz,clamp((w->z-300)/3+w->zoom,-16,78),4);
 if(w->level==22){w->cz=w->z-265;return;}
 if(w->level==4||w->level==8){w->cx=w->cz=0;return;}
 // Keep the near edge in view even after a direction change.
 if(w->cz>w->z-244)w->cz=w->z-244;
}
#define LAKE 569352
static void lake(World *w,Pixel *out,const Pixel *a){
 const Pixel *sky=a+LAKE,*stone=sky+69120;
 int seam=projY(w,0,514);
 for(int y=0;y<180;y++){
  int ripple=y>90?(abs_i((w->ticks+y*3)%24-12)/3-2):0;
  const Pixel *line=sky+(y<83?y*4/3:110+(y-83)*2/3)*384+32+w->cx/2+ripple;
  Pixel *row=out+y*320;
  for(int x=0;x<320;x++)row[x]=line[x];
  if(y<seam)continue;
  int d=24576/(y-71),z=d+w->cz;
  int l=160+(-154-w->cx)*240/d,r=160+(154-w->cx)*240/d;
  int du=256*4096/(r-l),u=l<0?-l*du:0;
  line=stone+clamp((514-z)*96/260,0,95)*256;
  for(int x=l<0?0:l;x<r&&x<320;x++,u+=du)row[x]=line[u>>12];
 }
}
static void present(World *w,Pixel *out,const Pixel *a){
 if(w->gift)return;
 int h=17100/(430-w->cz),width=h*8/7;
 int y=projY(w,0,430)-h-abs_i(w->ticks%30-15)/4;
 blit(out,a+LAKE+93696+((w->ticks/12)&1)*3584,64,56,projX(w,28,430)-width/2,y,width,h,0);
}
static void draw(World *w,Pixel *out,const Pixel *assets){
 if(w->level==30){lesson3View(w,out);return;}
 if(w->level==29){basinView(w,out);return;}
 if(w->level==28){brookView(w,out);return;}
 if(w->level==26||w->level==27){duoView(w,out);return;}
 if(w->level==25){patchView(w,out);return;}
 if(w->level==24){shoreView(w,out);return;}
 if(w->level==23){poolView(w,out);return;}
 if(w->level==22){millView(w,out);return;}
 if(w->level==21){ridgeView(w,out);return;}
 if(w->level==20){trainingView(w,out);return;}
 if(w->level==19){berriView(w,out);return;}
 if(w->book){copyView(out,w->stage==5?FIGHT:PAGE);return;}
 if(w->level==18)loftView(w,out,assets);
 else if(w->level>=16)barnView(w,out,assets);
 else if(w->level>=14)jumpView(w,out,assets);
 else if(w->level>=11)routeView(w,out,assets);
 else if(w->level>=9)trailView(w,out);
 else if(w->level==7)crossing(w,out);
 else if(w->level==8)porch(w,out,assets);
 else if(w->level==4){
  const u32 *view=(const u32*)(assets+819624);
  for(int j=0;j<28800;j++)((u32*)out)[j]=view[j];
 }else if(w->level==5){water(w,out,assets);return;}
 else if(w->level==6){lake(w,out,assets);if(w->z<=430)present(w,out,assets);}
 else if(w->level==3)practiceField(w,out);
 else if(w->level==2){
  room(w,out,assets);
  if(w->z<=384)crate(w,out,assets);
 }else{
 const Pixel *tex=assets+w->level*512*300;
 // Inverse perspective map. The distant vertical plane and ground meet at farZ.
 int farZ=w->level?424:522;
 int z=farZ;
 for(int y=0;y<180;y++){
  // Walk the projected depth profile frontward, sharing heights with collision.
  while(z>190&&projY(w,terrain(w->level,z),z)<y)--z;
  int dv=(z-w->cz)*5120/z;
  int row=clamp(124+((y-71)*dv>>12),0,299);
  int origin=(256+300*w->cx/z)*4096-160*dv;
  origin=clamp(origin,0,511*4096-319*dv);
  const Pixel *line=tex+row*512;
  Pixel *dest=out+y*320;
  for(int x=0;x<320;x+=2){
    unsigned a=line[origin>>12];origin+=dv;
    unsigned b=line[origin>>12];origin+=dv;
    *(u32*)(dest+x)=(a<<16)|b;
  }
 }
 }
 if(w->level==3)fightObjects(w,out,1);
 barnProps(w,out,assets,1);
 pumpkinView(w,out,1);
 drawSign(w,out,1);
 objects(w,out,assets,1);
 int depth=w->z-w->cz,foot=projY(w,surface(w),w->z);
 int px=160+(w->x-w->cx)*240/depth;
 int lift=w->h*240/depth;
 if(w->level==18){px=loftX(w->x);foot=loftY(w->z)-surface(w);depth=310;lift=w->h*240/depth;}
 if(w->level==17&&surface(w)==46)foot=projY(w,0,487)-39;
 int pose=w->face;
 if(w->stomp)pose=1;
 else if(pose>1)pose=w->idle&&!w->h?8:3+w->step/12;
 else if(pose==1&&w->h)pose=2;
 if(w->spin)pose=(w->spin%4==0)?0:(w->spin%4==2)?1:4;
 const Pixel *s=assets+307200+pose*8192;
 if(w->face==0&&!w->h&&w->idle>=64&&w->idle<120){
  int t=(w->idle-64)/7;
  s=assets+453632+(t<4?t:7-t)*8192;
 }
 int ht=15500/depth,wd=ht*2,flip=w->spin?(w->spin%4==3):w->face==3;
 int left=px-(flip?ht/2:ht*3/2);
 // Reduce the silhouette into contiguous shadow spans, one per output row.
 int sh=ht/6;
 for(int k=0;k<sh;k++){
  int l=wd,r=-1;
  for(int y=k*64/sh;y<(k+1)*64/sh;y++){
   for(int x=0;x<128;x++)if(s[128*y+x]){
    int uv=(flip?127-x:x)*wd/128;
    if(uv<l)l=uv;
    if(uv>r)r=uv;
   }
  }
  int row=foot-sh+k+1;
  int off=left+(sh-k)/2+lift/8;
  if((unsigned)row>=180)continue;
  for(int x=l;x<=r;x++){
   if((unsigned)(off+x)>=320)continue;
   Pixel *q=out+320*row+off+x;
   unsigned c=*q;
   // Halve intensity on contact, lighten in the air.
   unsigned half=(c&0xf7bc)>>1;
   *q=(half+(lift>18?((c&0xe738)>>2):0))|1;
  }
 }
 if(w->hit>5&&w->hit<=13){
   int size=ht*11/10;
   blit(out,assets+FIST,64,64,px-size/2,foot-size-(w->hit-5),size,size,w->face==2);
 }else for(int y=0;y<ht;y++){
   int yy=foot-ht+y+1-lift;
   if((unsigned)yy>=180)continue;
   const Pixel *row=s+y*64/ht*128;
   for(int x=0,u=0;x<wd;x++,u+=524288/wd){
    int xx=left+x;if((unsigned)xx>=320)continue;
    int col=u>>12; Pixel p=row[flip?127-col:col];
    if(p)out[yy*320+xx]=p;
   }
 }
 if(w->level==2&&w->z>384)crate(w,out,assets);
 if(w->level==6&&w->z>430)present(w,out,assets);
 if(w->level==3)fightObjects(w,out,0);
 barnProps(w,out,assets,0);
 pumpkinView(w,out,0);
 drawSign(w,out,0);
 objects(w,out,assets,0);
 dialogue(w,out,assets);
 if(w->level==3&&!w->burst&&(w->stage==2||w->stage==3))
  blit(out,w->stage==2?FLICK_HINT:SPIN_HINT,96,48,112,4,96,48,0);
}
