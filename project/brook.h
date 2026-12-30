#include "brook_assets.h"
#include "brook_mesh.h"
// World units are estimates. One continuous stream, no inferred level exit.
enum {STONE_IN=512,STONE_OUT=704,WOOD_IN=1088,WOOD_OUT=1152,BROOK_END=1696};
static int streamX(int z){
 return -clamp(352-z,0,256)/3+clamp(z-1216,0,448)/3;
}
static int bankRise(int z,int side){
 int a=clamp((z-160)/2,0,116);
 if(side<0&&z<STONE_IN)a=104;
 if(z>=WOOD_OUT)a-=clamp((z-WOOD_OUT)/2,0,side>0?60:108);
 return a;
}
static int brookFloor(int x,int z){
 int delta=x-streamX(z);
 return clamp(abs_i(delta)-73,0,174)*bankRise(z,delta)/174;
}
static int brookBound(int z,int side){
 if(z>=STONE_IN-16&&z<=STONE_OUT+16)return 54;
 if(z<256&&side>0)return 132-streamX(z);
 if(z<STONE_IN)return side>0?clamp(54+(STONE_IN-16-z)/2,54,228):176;
 if(z<WOOD_OUT+8)return clamp(54+(z-STONE_OUT-16)/2,54,124);
 return side<0?235:168;
}
static int guideBrook(int x,int z){
 int center=streamX(z);
 return clamp(x,center-brookBound(z,-1),center+brookBound(z,1));
}
static int brookWet(int x,int z){return abs_i(x-streamX(z))<74;}
static void brookStep(World*w,u32 p,u32 e,int sx,int sy){
 w->ticks=(w->ticks+1)%240;
 if(w->flash)w->flash--;
 if(w->z==0&&w->idle&&w->stageTime<332)w->stageTime++;
 else w->stageTime=332;
 if(w->burst)w->burst--;
 int water=brookWet(w->x,w->z),speed=water&&!w->h?4:6;
 int dx=p&256?speed:p&512?-speed:clamp(sx/14,-speed,speed);
 int dz=p&2048?speed:p&1024?-speed:clamp(sy/14,-speed,speed);
 if(w->stomp){
  if(!--w->stomp){w->flash=12;w->burst=12;}
  return;
 }
 if((p&8196)==8196&&(e&8196)&&!w->h){w->stomp=24;return;}
 if(!w->h&&(e&32768))w->vy=13;
 int air=w->h||w->vy;
 if(air){
  w->h+=w->vy;w->vy-=2;
  if(w->h<=0)w->vy=w->h=0;
 }
 w->idle=!(dx||dz);
 if(dx||dz){w->face=dx?dx<0?1:2:0;w->step=(w->step+1)%192;}
 int z=clamp(w->z+dz,0,BROOK_END);
 int x=w->x+dx;
 // A pier is solid even on a diagonal approach.
 if(z>=STONE_IN-16&&z<=STONE_OUT+16&&abs_i(x)>54&&
     (w->z<STONE_IN-16||w->z>STONE_OUT+16))z=w->z;
 w->z=z;w->x=guideBrook(x,z);
 if(brookWet(w->x,z)&&!w->h&&(!water||air))w->burst=14;
 if(!w->hit&&abs_i(w->x)<22&&abs_i(z-608)<24&&w->h<23){
  w->hit=1;w->flash=16;
 }
 w->friendZ=approach(w->friendZ,clamp(z-36,0,BROOK_END),6);
 int side=w->face==1?1:-1;
 if(w->x< -12)side=1;
 w->friendX=guideBrook(approach(w->friendX,w->x+side*48,6),w->friendZ);
}
static void streamWall(BrookCam*c,int z,int far,int x,int low,int high,const Pixel*tex,int mask){
 bquad(c,bp(c,x,low,z,z/2,mask),bp(c,x,high,z,z/2,0),
       bp(c,x,high,far,far/2,0),bp(c,x,low,far,far/2,mask),tex,mask,0);
}
static void brookLand(BrookCam*c,int z,int far){
 int x=streamX(z),X=streamX(far);
 int tunnel=z>=STONE_IN&&z<STONE_OUT;
 int dark=tunnel||(z>=WOOD_IN&&z<WOOD_OUT);
 int f=c->t/2;
 int sun=clamp(4-abs_i(288-z)/64,0,3)+clamp(3-abs_i(1248-z)/64,0,3);
 const Pixel*water=BR_WATER+sun*4096;
 ribbon(c,z,far,x-74,0,x+74,0,X-74,0,X+74,0,water,64,(z+f)/2,(far+f)/2,63,dark);
 for(int side=-1;side<=1;side+=2){
  int i=x+side*73,j=X+side*73,l=i+side*174,r=j+side*174;
  int h=bankRise(z,side),H=bankRise(far,side);
  const Pixel *tex=h<40?BR_GRASS:side>0&&z>=1216?BR_ROCK:BR_GREEN;
  if(!tunnel){
   ribbon(c,z,far,i,0,l,h,j,0,r,H,tex,64,z/3,far/3,63,0);
   ribbon(c,z,far,l,h,l+side*390,h+40,r,H,r+side*390,H+40,BR_GREEN,128,z/3,far/3,63,0);
  }
  if(side>0&&z<256){
   streamWall(c,z,far,149,0,36,BR_STONE,31);
   streamWall(c,z,far,149,36,53,BR_CAP,15);
   if(z==64){
    facade(c,z,164,188,53,53,41,BR_BARK,15);
    streamWall(c,z+9,z+25,155,53,94,BR_BARK,15);
    bquad(c,bp(c,155,53,z+9,0,15),bp(c,155,94,z+9,0,0),bp(c,164,94,z,17,0),bp(c,164,53,z,17,15),BR_BARK,15,1);
   }
  }
 }
}
static void brookArch(BrookCam*c,int z,int far){
 // Paired piers carry a five-sided vault. Longitudinal faces darken inside.
 static const int x[]={-74,-74,-51,-23,23,51,74,74},y[]={0,77,107,119,119,107,77,0};
 for(int m=0;m<7;m++){
  int i=x[m],j=x[m+1],a=y[m],b=y[m+1];
  ribbon(c,z,far,i,a,j,b,i,a,j,b,BR_STONE,m==0||m==6?63:36,z/2,far/2,31,1);
 }
 if(z==STONE_IN){
  for(int m=1;m<=5;m++){
   int i=x[m],j=x[m+1],a=y[m],b=y[m+1];
   facade(c,z,i,j,a,b,16,BR_CAP,15);
   bquad(c,bp(c,i,a+16,z,0,31),bp(c,j,b+16,z,j-i,31),
         bp(c,j,150,z,j-i,0),bp(c,i,150,z,0,0),BR_STONE,31,0);
  }
  for(int s=-1;s<=1;s+=2){
   for(int k=0;k<4;k++)facade(c,z,s*74,s*91,k*24,k*24,24,BR_CAP,15);
   for(int k=0;k<3;k++)facade(c,z,s*91,s*265,k*50,k*50,50,BR_STONE,31);
   facade(c,z,s*74,s*91,96,96,54,BR_STONE,31);
  }
  facade(c,z,-265,265,150,150,17,BR_CAP,15);
 }
}
static void brookBridge(BrookCam*c,int z,int far){
 ribbon(c,z,far,-240,102,240,102,-240,102,240,102,BR_UNDER,256,z/2,far/2,31,0);
 if(z==WOOD_IN)facade(c,z,-240,240,102,102,19,BR_BOARD,15);
}
static void brookDetail(BrookCam*c,World*w,int z,int far){
 static const short obj[][3]={
  {114,440,0},{118,480,0},{0,608,1},{126,802,0},{-161,887,0},
  {-132,943,0},{39,1114,1},{-113,1240,0},{-167,1400,2},
  {-76,1512,3},{-42,1517,3},{-59,1549,3},{244,1552,1},
  {-66,1668,2},{-33,1671,3}
 };
 for(unsigned k=0;k<sizeof(obj)/sizeof(*obj);k++){
  int x=obj[k][0],d=obj[k][1],type=obj[k][2];
  if(d<z||d>=far)continue;
  int h=brookFloor(x,d);
  if(type==0)brookSprite(c,x,h,d,BR_WEED,32,40,32,0);
  if(type==1&&!(d==608&&w->hit)){
   brookSprite(c,x,h,d,BR_SHADOW,36,16,21,0);
   brookSprite(c,x,h+10+abs_i(c->t%24-12)/3,d,BR_ACORN,40,48,25,0);
  }
  if(type==2)brookSprite(c,x,h,d,BR_BLOOM,32,24,42,0);
  if(type==3)brookSprite(c,x,h,d,BR_DAISY,20,24,16,0);
 }
}
static void brookPerson(BrookCam*c,World*w,int pal){
 int x=pal?w->friendX:w->x,z=pal?w->friendZ:w->z;
 int ground=brookFloor(x,z),water=brookWet(x,z),t=c->t;
 int rise=w->stomp*(24-w->stomp)/2;
 if(z>=STONE_IN-20&&z<WOOD_OUT+16)rise=rise*2/3;
 int jump=pal?rise*2/3:rise+w->h;
 if(pal&&w->stageTime<332&&!w->step){
  int t=w->stageTime;
  // Companion moves in and out of the camera view while Berri waits.
  int phase=t<142?abs_i(t-92):t<220?abs_i(t-197):abs_i(t-254);
  jump=clamp(phase-14,0,23)*6;
  if(jump>108)return;
  x=w->x-16-clamp(28-phase,0,28);
  z=38;
 }
 int h=ground+jump;
 int stride=w->idle?0:abs_i(w->step%10-5)/2;
 if(!water&&jump<70)brookSprite(c,x,ground-1,z,BR_SHADOW,36,16,pal?27:33,0);
 else if(!jump)brookSprite(c,x,-4,z,BR_WAKE,92,28,54+t%12,t%24<12);
 if(pal){
  if(w->face||w->idle)brookSprite(c,x,h+stride,z,BR_PAL,48,52,40,x<w->x);
  else brookSprite(c,x,h+stride,z,BR_BACK,52,76,31,0);
 }else if(jump)brookSprite(c,x,h,z,BR_AIR,40,56,35,w->face==1);
 else if(water&&w->face)brookSprite(c,x+(w->face==2?-16:16),h,z,BR_WADE,96,48,77,w->face==2);
 else if(w->idle&&!water&&!(w->stageTime>23&&w->stageTime<68)&&!(w->stageTime>121&&w->stageTime<171))brookSprite(c,x,h,z,BR_TURN,64,48,60,w->face==2);
 else if(w->face)brookSprite(c,x,h+stride,z,BR_RUN,76,44,68,w->face==2);
 else brookSprite(c,x,h+stride,z,BR_BERRI,52,48,47,0);
 if(water&&!jump&&(!w->idle||w->burst)){
  brookSprite(c,x,-4,z,BR_SPRAY,64,24,36,t%10<5);
  BrookPoint p=bp(c,x,0,z,0,0);
  for(int j=0;j<(w->burst?24:7);j++){
   int a=(t+j*13)%20;
   int u=p.x+(j&1?1:-1)*(a+11+j%8),v=p.y-((w->burst?6:2)*a*(20-a))/10+j%5;
   if((unsigned)u<319&&(unsigned)v<179){
    Pixel *q=c->out+320*v+u;
    q[0]=q[1]=q[320]=q[321]=65535;
   }
  }
 }
 if(!pal&&w->flash)brookSprite(c,x,ground+7,z,BR_FLARE,40,44,28+abs_i(w->flash-8)*3,0);
}
static void brookView(World*w,Pixel*out){
 int x=w->x,z=w->z;
 int pan=clamp(234-2*z,0,234);
 BrookCam c={out,x-pan,76+brookFloor(x,z),z-208,w->ticks,160-pan*222/208,0};
 if(c.z>=STONE_IN-32&&c.z<=STONE_OUT)c.x=clamp(x,-39,39);
 if(pan>120)blit(out,BR_GROVE,200,32,-28,0,388,97,0);
 else blit(out,BR_HILL,232,60,clamp(-46-x/4,-95,0),0,416,93,0);
 // Waterfall stays in the distance until the bend opens up.
 int wide=clamp(z/2,402,570),ht=wide*2/5;
 int offset=clamp(236-z/6,0,115);
 blit(out,BR_FALL,240,96,clamp((320-wide)/2-offset-x/6,320-wide,0),clamp(88-z/12,-44,88),wide,ht,0);
 int start=c.z+64;
 int end=((c.z+1024)/64)*64;
 if(end>1824)end=1824;
 for(int far=end;far>start;){
  int near=(far-1)&~63;
  if(near<start)near=start;
  brookLand(&c,near,far);
  if(near>=STONE_IN&&near<STONE_OUT)brookArch(&c,near,far);
  if(near>=WOOD_IN&&near<WOOD_OUT)brookBridge(&c,near,far);
  brookDetail(&c,w,near,far);
  int b=z>=near&&z<far,p=w->friendZ>=near&&w->friendZ<far;
  if(p&&w->friendZ>=z)brookPerson(&c,w,1);
  if(b)brookPerson(&c,w,0);
  if(p&&w->friendZ<z)brookPerson(&c,w,1);
  far=near;
 }
 if(w->stomp>18)blit(out,BR_STOMP,56,20,208,15,56,20,0);
}
