#include "last_step.h"
#ifdef __mips__
#define FN_BASE ((const Pixel*)0x8030d800u)
#else
static Pixel fnTex[365568];
#define FN_BASE fnTex
#endif
#include "last_assets.h"
#ifdef BARN_CALIBRATION
static void barnCamera(int f,int*d,int*h,int*p,int*y){
 *d=clamp(*d+delta[0],153,375);
 *h=clamp(*h+delta[1],40,266);
 *p=clamp(*p+delta[2],84,174);
 *y+=delta[3];
}
#else
#include "barn_camera.h"
#endif
#include "swim_camera.h"
#include "impact.h"
// Projection uses the same camera and near-plane clipper as the lake.
static void fnCamera(SqView*v,Last*g,Pixel*out,int timed){
 int f=g->f,s=g->area;
 Shoal*w=&g->water;
 if(s==FZ_SWIM){
  sqCam(v,w,out,0);
  if(timed){
   v->yaw=g->yaw;
   swimCamera(v,g);
  }
  v->sky=0;
 }else{
  int back=279,h=135,foot=128;
  if(s==FZ_MEADOW){
   if(g->z>160&&g->z<540){h=70;back=279;}
   if(g->z>1450){back=304;h=151;}
  }
  if(s==FZ_DOOR){back=252;h=g->z>1220?76:103;if(g->z>1220)foot=146;}
  if(s==FZ_HIVE){
   h=g->z>450&&g->z<1350?270:123;
   back=h==270?372:306;
   if(timed&&f>=89095&&f<89180){h=332;back=497;foot=111;}
   if(timed&&f>89179&&f<89310){back=197;h=f>=89234&&f<89270?17:91;}
  }
  if(s==FZ_BRIDGE){h=216;back=328;}
  if(s==FZ_PAD){h=123;back=272;if(g->z>=3420)h=76,back=186;}
  if(s==FZ_ROOM){
   h=137;back=249;
   if(timed&&f>=92130&&f<=92188)h=77,back=212;
   if(timed&&f>=92442&&f<=92562)back=159,h=154;
   if(timed&&((f>=92563&&f<92963)||(f>=93610&&f<=93645)))h=239,back=286;
   if(timed&&f>=93032&&f<93436)back=233,h=72;
   if(timed&&f>=93436&&f<93588)back=194,h=87;
   if(g->special||f>=93920)back=298,h=82,foot=135;
   if(timed&&f>=93646&&f<93665){h=44;back=162;foot=158;}
  }
  if((g->air||g->h>0)&&!(timed&&f>=93646&&f<93665))h+=g->h*3/4;
  if(s==FZ_ROOM&&h>250)h=250;
  int yaw=g->yaw;
  if(s==FZ_ROOM&&timed)barnCamera(f,&back,&h,&foot,&yaw);
  if(s==FZ_ROOM&&timed&&impactWindow(f))impactCamera(g,&back,&h,&foot,&yaw);
  w->x=g->x;w->z=g->z;w->t=g->t;
  int pitch=foot-47-(h-g->h*2/3)*222/back;
  *v=(SqView){.g=w,.c={out,0,h,1400-back,g->t,160,pitch},.dist=back,.yaw=yaw};
 }
 v->sn=hiSin(v->yaw);v->cs=hiSin(v->yaw+16);v->reverse=v->cs<0;
}
static void fnSprite(SqView*v,int x,int y,int z,const Pixel*t,int w,int h,int size,int flip){
 int X=sqX(v,x,z),Z=sqZ(v,x,z),d=Z-v->c.z;
 if(d<97||d>1540||abs_i(X)>d+size)return;
 brookSprite(&v->c,X,y,Z,t,w,h,size,flip);
}
static void fnFloor(SqView*v,const Pixel*t,int mask,const Pixel*sky,int sw,int sh){
 BrookCam c=v->c;
 int line=clamp(47+c.pitch+c.y*222/1260+1,0,180);
 if(line)blit(c.out,sky,sw,sh,0,0,320,line,0);
 c.x=(v->g->x*v->cs-v->g->z*v->sn)/256;
 c.z=2400+(v->g->z*v->cs+v->g->x*v->sn)/256;
 int last=47+c.pitch+c.y*222/46;
 if(last<180)blit(c.out,t,64,mask+1,0,last,320,180-last,0);
 basinPlane(&c,c.z+46,c.z+1260,0,0,t,mask,0);
}
static void fnPost(SqView*v,int x,int z,int w,int h,const Pixel*t){
 if(sqZ(v,x,z)<v->c.z+90)return;
 sqWalls(v,x-w,x+w,z-w,z+w,0,h,t,31,42,h/2);
 if(v->c.y>h)sqTile(v,x-w,x+w,z-w,z+w,h,h,t,31,40,31,0);
}
static void fnPerson(SqView*v,Last*g){
 Glen a={.x=0,.z=1400,.t=g->t,.stride=g->stride,.face=(g->face-v->yaw)&63,.h=g->h,.walk=g->run,.spin=(g->spin*7)&63,.move=g->spin?GSPIN:0};
 glHero(&a,&v->c,-1);
 if((g->run&&!g->h&&g->t%7<4)||g->spin){
  for(int j=0;j<3;j++){
   int u=(g->t+j*3)%11;
   brookSprite(&v->c,hiSin(j*20)*u/75,u,1395-u,GL_DUST,40,32,12+u,0);
  }
 }
}
static void fnTree(SqView*v,int x,int z){
 int X=sqX(v,x,z),Z=sqZ(v,x,z);
 if(Z<v->c.z+164||Z>v->c.z+1180)return;
 L3Rig stem=glRig(&v->c,X,0,Z,0,0);
 glBand(&stem,0,41,57,38,31,17,FN_BARK,31);
 glBand(&stem,41,190,38,44,31,0,FN_BARK,31);
 glBand(&stem,190,203,44,4,30,1,FN_BARK,31);
 brookSprite(&v->c,X,1,Z-26,FN_TRUNK,48,90,116,0);
}
static void fnMill(SqView*v,int x,int z){
 int X=sqX(v,x,z),Z=sqZ(v,x,z);
 if(Z<v->c.z+178||Z>v->c.z+1480)return;
 L3Rig r=glRig(&v->c,X,0,Z,0,0);
 glBand(&r,0,420,163,88,63,0,FN_MILL,63);
 glBand(&r,420,523,115,3,31,1,GL_BARK,31);
 for(int j=0;j<4;j++){
  int a=v->c.t/3+16*j,s=hiSin(a),c=hiSin(a+16);
  BrookPoint q[4];
  for(int k=0;k<4;k++){
   int t=(k==1||k==2)?233:22,w=(k>=2?-1:1)*(t/9+3);
   q[k]=bp(&v->c,X+(s*t+w*c)/256,368+(c*t-s*w)/256,Z-92,k<2?0:63,t>40?0:31);
  }
  bquad(&v->c,q[0],q[1],q[2],q[3],GL_PURPLE,31,0);
 }
}
static void fnMeadow(SqView*v,Last*g){
 int z=g->z;
 fnFloor(v,FN_HEATH,63,z<1590?FN_RIDGE:FN_TWILIGHT,160,z<1590?64:48);
 if(z<280)fnMill(v,-295,357);
 if(z<856){
  sqTile(v,-1190,1190,226,563,0,0,FN_CROP,31,538,73,0);
  for(int k=0;k<21;k++){
   int x=-540+53*k,b=291+k*179%231;
   if(sqZ(v,x,b)<v->c.z+134)continue;
   if(k%3==0)fnSprite(v,x,1,b,GL_PLANT,28,32,42,k&1);
   else{
    int X=sqX(v,x,b),Z=sqZ(v,x,b);
    if(abs_i(X)>Z-v->c.z)continue;
    L3Rig r=glRig(&v->c,X,0,Z,k*5,0);
    glOval(&r,0,30,23,GL_PUMPKIN,31);
    glBand(&r,28,40,5,3,7,0,GL_LEAF,7);
   }
  }
  fnTree(v,168,420);
  if(g->x<125&&g->z<336)fnSprite(v,199,14,286,CR_W(BA_ACORN),40,48,47,0);
 }
 if(z>594){
  sqTile(v,-20,172,1342,2140,0,0,FN_LANE,63,74,222,0);
  fnMill(v,-72,1190);
  fnSprite(v,-4,0,1218,FN_PORCH,132,106,211,0);
  for(int j=0;j<18;j++){
   int x=j&1?-36:194,b=1218+j*51;
   fnSprite(v,x,0,b,FN_BLOOM,44,48,30+j%4*5,j&1);
  }
  fnPost(v,-83,1989,13,195,FN_POST);
  fnSprite(v,-83,105,1984,FN_BOARD,140,38,206,0);
 }
}
static void fnGate(SqView*v,Last*g){
 int z=g->z;
 fnFloor(v,FN_HEATH,63,FN_TWILIGHT,160,48);
 for(int j=0;j<6;j++){
  int a=j*163;
  sqTile(v,-104,116,a,a+163,0,0,FN_ROAD,63,79,63,0);
 }
 for(int j=0;j<10;j++)fnSprite(v,(j&1)?262:-278,0,j*116,FN_GROVE,68,86,147,j&1);
 sqTile(v,-114,114,890,1440,0,0,FN_PAVING,63,128,245,0);
 if(!v->reverse){
  for(int s=-1;s<=1;s+=2){
   sqVertical(v,s*151,875,s*151,1454,0,284,FN_DARK,63,130,96,0);
   sqVertical(v,s*151,875,s*520,875,0,314,FN_DARK,63,145,111,0);
  }
  sqVertical(v,-157,1454,157,1454,0,253,FN_GATE,63,63,63,0);
  if(z>1050)fnSprite(v,0,37,1448,FN_TARGET,128,80,173,0);
 }else{
  for(int j=0;j<9;j++){
   int b=732+j*73;
   fnPost(v,-125,b,16,44,j&1?GL_PURPLE:FN_GOLD);
   fnPost(v,125,b,16,44,j&1?GL_PURPLE:FN_GOLD);
  }
 }
}
static void fnBees(SqView*v,Last*g){
 int z=g->z,t=g->t;
 fnFloor(v,FN_TURF,63,FN_NIGHT,176,32);
 if(z<1310){
  fnTree(v,303,1160);
  sqTile(v,-209,209,538,950,0,0,FN_GOLD,31,63,31,0);
  sqTile(v,-171,171,572,917,1,1,FN_PAD,63,63,63,0);
  sqTile(v,-111,111,628,851,2,2,FN_HEATH,63,63,63,0);
  int X=sqX(v,0,740),Z=sqZ(v,0,740);
  if(Z>v->c.z+158){
   L3Rig r=glRig(&v->c,X,0,Z,0,0);
   for(int j=0;j<4;j++){
    glBand(&r,j*19,j*19+5,61-j*7,66-j*7,30,23,FN_GOLD,31);
    glBand(&r,j*19+5,j*19+19,66-j*7,55-j*7,20,1,FN_GOLD,31);
   }
   glBand(&r,76,87,38,1,15,0,FN_GOLD,31);
  }
  for(int j=0;j<4;j++){
   int x=(j&1)?190:-190,b=(j&2)?928:557;
   if(!fnInside(g->x,z,x,b,63,60))fnSprite(v,x,5,b,CR_W(BA_ACORN),40,48,48,0);
  }
  for(int j=0;j<14;j++){
   int a=5*j+2*t;
   fnSprite(v,hiSin(a)/3,69+hiSin(j*11+t)/10,740+hiSin(a+16)/3,GL_BEE,44,24,17,j&1);
  }
  fnPost(v,-89,1193,7,69,FN_POST);
  fnSprite(v,-89,46,1187,FN_BOARD,140,38,89,0);
 }
 if(z>795){
  sqTile(v,-92,109,1302,2094,0,0,FN_ROAD,63,78,194,0);
  sqTile(v,-1111,1111,1557,1803,-2,-2,FN_RIVER,31,347,70,0);
  for(int j=0;j<6;j++){
   int b=1557+j*41;
   sqTile(v,-66,46,b,b+40,5,5,SQ_PLANK,31,63,31,0);
  }
  for(int j=0;j<12;j++)fnSprite(v,j&1?-126:169,0,1498+j*50,SQ_FROND,36,52,36,j&1);
 }
 if(g->bee)brookSprite(&v->c,0,44+hiSin(t)/22,1368,FN_HORNET,60,30,86,0);
}
static void fnFalls(SqView*v){
 BrookCam*c=&v->c;int a=c->z+964;
 ribbon(c,a,a+8,-236,-2,369,-2,-236,490,369,490,CR_W(BA_FALLING),181,c->t,123+c->t,31,0);
 ribbon(c,a-128,a+9,-287,0,418,0,-236,0,369,0,SQ_FOAM,137,c->t,67+c->t,31,0);
}
static void fnBridge(SqView*v,Last*g){
 fnFloor(v,FN_NIGHTWATER,63,FN_HILL,128,40);
 if(!v->reverse)fnFalls(v);
 else for(int j=0;j<3;j++){
  int z=577-j*264;
  sqTile(v,-567,-370,z,z+133,0,0,SQ_TOP,63,63,63,0);
  sqWalls(v,-567,-370,z,z+133,-26,0,SQ_END,15,63,15);
 }
 sqTile(v,-212,212,829,1165,0,0,SQ_STONE,63,136,99,0);
 if(g->z<730)sqWalls(v,-212,212,829,1165,-81,0,SQ_MOSS,31,103,34);
 for(int i=0;i<5;i++){
  int z=i*166;
  sqTile(v,-86,86,z,z+166,0,0,FN_RAIL,31,61,64,0);
  if(abs_i(g->x)>87)sqWalls(v,-86,86,z,z+166,-120,0,SQ_MOSS,31,64,54);
 }
 if(g->z<410)fnSprite(v,258,8,303,GL_BEE,44,24,47,0);
}
static void fnSwim(SqView*v,Last*g){
 Shoal*w=&g->water;BrookCam*c=&v->c;
 v->warm=1;
 if(v->sub){
  int y=clamp(47+c->pitch,12,168);
  blit(c->out,FN_BLUFF,128,16,0,0,320,y,0);
  blit(c->out,FN_SILT,64,64,0,y,320,180-y,0);
  for(int j=0;j<4;j++){
   int a=c->z+52+231*j;
   basinPlane(c,a,a+231,-186,-186,FN_SILT,63,0);
   basinPlane(c,a,a+231,0,0,FN_STONE,63,-g->t/6);
  }
  sqSubDetails(v);
 }else{
  fnFloor(v,FN_RIPPLE,63,FN_BLUFF,128,16);
  for(int k=1;k<=3;k++){
   const SqDeck*d=sqDeck+k;
   int x=d->w+43+hiSin(g->t+7*k)/47,z=d->d+45;
   sqTile(v,d->x-x,d->x+x,d->z-z,d->z+z,0,0,FN_WASH,31,64,32,0);
  }
  if(v->cs<155||w->z< -235){
   sqTile(v,-1480,1480,-358,-628,0,90,FN_SHORE,31,501,47,0);
   sqTile(v,-1480,1480,-628,-860,90,124,SQ_LIME,63,455,65,0);
   sqTile(v,-1480,1480,-860,-1610,124,165,FN_SHORE,31,453,93,0);
   for(int j=0;j<6;j++)fnSprite(v,-510+j*192,sqBank(-534),-534,SQ_FROND,36,52,36,0);
  }
  if(v->wet)sqWake(v,w->x,w->z,38);
 }
 for(int i=0;i<3;i++)sqRaft(v,v->reverse?i+1:3-i);
 v->low=1;
 sqFigure(v);sqSurface(v);
}
static void fnBarnYard(SqView*v,Last*g){
 int z=g->z;
 fnFloor(v,FN_TURF,63,z<2210?FN_EVENING:SQ_CLIFF,z<2210?128:240,z<2210?32:58);
 if(z<1320)fnMill(v,-270,632);
 if(z>831&&z<2024){
  sqTile(v,-970,970,1238,1394,0,0,FN_RIVER,31,297,31,0);
  sqTile(v,-136,136,1503,1717,0,0,FN_GOLD,31,95,34,0);
  sqTile(v,-115,115,1523,1697,2,2,FN_MAT,31,63,31,0);
  for(int j=0;j<20;j++)fnSprite(v,(j&1)?150+j*5:-150-j*4,0,1086+j*30,GL_FLOWER,20,20,21,0);
 }
 if(z>1181&&z<2920){
  sqTile(v,77,878,1818,2664,0,0,FN_TILLED,31,231,173,0);
  sqTile(v,-109,80,1806,2664,0,0,FN_RIVER,31,76,165,0);
  for(int j=0;j<12;j++){
   int u=g->t+j*29;
   fnSprite(v,129+(j*331)%391,3,1874+j*55,GL_PLANT,28,32,42+(hiSin(u)>>5),j&1);
  }
  fnSprite(v,0,0,2704,FN_CAGE,92,84,284,0);
  fnSprite(v,-103,57,2534,CR_W(BA_ACORN),40,48,59,0);
  fnPost(v,101,2505,6,56,FN_POST);
  fnSprite(v,101,33,2499,FN_BOARD,140,38,78,0);
 }
 if(z<1760)return;
 sqTile(v,-181,181,3006,3590,0,0,FN_RAIL,31,133,173,0);
 for(int j=0;j<9;j++){
  int x=-540+125*j;
  if(x<-160||x>160)fnPost(v,x,3154,8,47,FN_POST);
 }
 sqVertical(v,-600,3526,-93,3526,0,249,FN_PLASTER,63,75,63,0);
 sqVertical(v,93,3526,600,3526,0,249,FN_PLASTER,63,75,63,0);
 sqVertical(v,-98,3527,98,3527,0,248,FN_DARK,63,22,22,1);
 sqVertical(v,-575,3450,575,3450,234,322,FN_THATCH,31,340,31,0);
 int open=clamp((z-3451)*2,0,91);
 if(!open)sqVertical(v,-93,3524,93,3524,0,230,FN_BLUE2,63,63,63,0);
 else for(int j=-1;j<=1;j+=2)sqVertical(v,j*94,3524,j*open,3524+open,0,230,FN_BLUE2,63,32,63,0);
}
static void fnRoomWall(SqView*v,int a,int b,int x,int z,const Pixel*t){
 sqVertical(v,a,b,x,z,0,281,t,63,63,63,0);
 sqVertical(v,a,b,x,z,0,17,FN_TURF,63,212,11,1);
 sqVertical(v,a,b,x,z,245,268,FN_BEAM,31,294,31,0);
}
static void fnCrateDraw(SqView*v,int k){
 int x=fnCrate[k][0],z=fnCrate[k][1];
 if(sqZ(v,x,z)<v->c.z+99)return;
 sqWalls(v,x-61,x+61,z-61,z+61,0,91,FN_CRATE,63,63,63);
 if(v->c.y>91)sqTile(v,x-61,x+61,z-61,z+61,91,91,FN_LID,63,63,63,0);
}
#include "barn_gourd.h"
static void fnBarn(SqView*v,Last*g,int timed){
 int t=g->t,f=g->f;BrookCam*c=&v->c;
 fnFloor(v,FN_EARTH,63,FN_WHITE,64,64);
 const Pixel*paper=(v->cs<0||f>=93920)?FN_SHADE:FN_WHITE;
 // Lay paving in short strips. Projecting the entire floor as one quad
 // stretches the corner of one slab across the foreground at low angles.
 for(int i=0;i<8;i++){
  int z=-460+107*i;
  for(int j=0;j<8;j++){
   if(i>=2&&i<=5&&j>=2&&j<=5)continue;
   int x=-420+105*j;
   sqTile(v,x,x+105,z,z+107,0,0,FN_STONE,63,63,63,0);
  }
 }
 for(int i=0;i<4;i++)sqTile(v,-235,235,-250+i*118,-132+i*118,2,2,FN_EARTH,63,159,43,0);
 if(v->cs> -120)fnRoomWall(v,-412,396,412,396,paper);
 if(v->cs<120){
  fnRoomWall(v,-412,-438,412,-438,FN_SHADE);
  fnSprite(v,0,0,-432,FN_BLUE,128,96,226,0);
 }
 if(v->sn> -120)fnRoomWall(v,412,-438,412,396,paper);
 if(v->sn<120)fnRoomWall(v,-412,-438,-412,396,paper);
 for(int i=0;i<4;i++)fnPost(v,i&1?381:-381,i&2?382:-415,17,287,FN_BEAM);
 if(c->y<264)sqTile(v,-531,531,-486,448,282,282,FN_THATCH,31,224,122,0);
 for(int j=-1;j<=1;j+=2){
  int b=j*231;
  if(sqZ(v,0,b)>c->z+93&&!(timed&&impactWindow(f)&&c->y>192&&sqZ(v,0,b)<1400)){
   sqWalls(v,-400,400,b-12,b+12,198,219,FN_BEAM,31,251,31);
   sqTile(v,-400,400,b-12,b+12,198,198,FN_BEAM,31,252,31,1);
  }
 }
 if(!v->reverse&&f<93920)fnSprite(v,-90,0,354,FN_BAR,84,58,187,0);
 if(timed&&f==92703)impactLight(c->out);
 int order[6],depth[6],n=0;
 for(int k=0;k<6;k++){
  if(g->broken&(1<<k))continue;
  if(timed&&k==1&&f>=92938)continue; // outside this shot after the pan
  if(timed&&f>=93646&&f<93661&&k==2)continue;
  if(k==5&&g->z< -172&&v->cs>0)continue;
  int Z=sqZ(v,fnCrate[k][0],fnCrate[k][1]);
  if(Z<c->z+125)continue;
#ifdef IMPACT_FIT
  // Reproduce the full candidate sweep, including the rejected second jump.
  if(timed&&f>=92780&&f<92914&&k==2&&Z<1460)continue;
#endif
  if(timed&&impactWindow(f)&&Z<1310&&abs_i(sqX(v,fnCrate[k][0],fnCrate[k][1]))<146)continue;
  // Cut away boxes obstructing the follow camera when the player is behind them.
  if(Z<1315&&abs_i(sqX(v,fnCrate[k][0],fnCrate[k][1]))<112&&g->h<76)continue;
  int i=n++;depth[k]=Z;
  while(i>0&&depth[order[i-1]]<depth[k]){order[i]=order[i-1];i--;}
  order[i]=k;
 }
 int drawn=0;
 for(int i=0;i<n;i++){
  int k=order[i];
  if(!drawn&&!(g->special>=16||f>=93936)&&depth[k]<1350&&g->h<76&&g->on!=k+1){
   fnPerson(v,g);drawn=1;
  }
  fnCrateDraw(v,k);
  if(k==5)fnSprite(v,fnCrate[k][0],89,fnCrate[k][1],CR_W(BA_ACORN),40,48,34,0);
 }
 if(!drawn&&!(g->special>=16||f>=93936))fnPerson(v,g);
 if(timed&&f>=92854&&f<=93365)pumpkinReplay(c,f);
 else if(g->broken&1){
  int x=22+hiSin(t/4)/3,z=158+(hiSin(t/6+7)/3),height=abs_i(hiSin(t/2))/5;
  if(timed&&(f>93771||f<92706))height=-100;
  if(timed&&f>93130&&f<93330)height=abs_i(hiSin((f-93130)/2))/2;
  int X=sqX(v,x,z),Z=sqZ(v,x,z);
  if(height>=0&&Z>c->z+148){
   l3Shade(c,X,Z,clamp(28-height/5,12,28));
   pumpkinBody(c,X,height,Z,t/4,hiSin(t)/90,height<6?6:0);
  }
 }
 if(g->burst)for(int j=0;j<14;j++){
  int age=21-g->burst,k=g->which;
  int x=fnCrate[k][0]+age*hiSin(j*11)/41,z=fnCrate[k][1]+age*hiSin(j*11+16)/41;
  int X=sqX(v,x,z),Z=sqZ(v,x,z);
  if(Z<=c->z+135)continue;
  L3Rig r=glRig(c,X,10+age*(23-age)*(j%3+1)/4,Z,j*9+t,j*8+t*4);
  glBand(&r,-13,15,4,5,28,1,FN_BEAM,31);
  if(j<5)brookSprite(c,X,age*2,Z,GL_DUST,40,32,52-age,0);
 }
 if(timed?f>=93920:(g->broken&15)==15){
  int age=timed?f-93920:g->special;
  // The box rises after the fragments. UVs follow the two photographed faces.
  if(age<7)return;
  int slide=clamp(age-7,0,13);
  int x=-48,y=-48+slide*4,z=1312;
  int angle=clamp(11-age/4,0,9),u=hiSin(angle)*47/256,d=hiSin(angle+16)*47/256;
  int x0=x-u-d,x1=x-u+d,x2=x+u+d;
  int z0=z-d+u,z1=z-d-u,z2=z+d-u;
  const Pixel*face=age>=36?FN_PRESENT:FN_RIBBON;
  int top=y+88;
  bquad(c,bp(c,x0,y,z0,0,63),bp(c,x1,y,z1,63,63),bp(c,x1,top,z1,63,0),bp(c,x0,top,z0,0,0),face,63,0);
  if(u>0)bquad(c,bp(c,x1,y,z1,0,63),bp(c,x2,y,z2,63,63),bp(c,x2,top,z2,63,0),bp(c,x1,top,z1,0,0),FN_GIFTBLUE,63,0);
 }
}
#ifndef TURN_SEARCH
#include "turn_track.h"
#endif
#include "turn.h"
#include "corner.h"
#include "rafter.h"
static void fnDraw(Last*g,Pixel*out,int timed){
 SqView view;SqView*v=&view;fnCamera(v,g,out,timed);
 switch(g->area){
  case FZ_MEADOW:fnMeadow(v,g);break;
  case FZ_DOOR:fnGate(v,g);break;
  case FZ_HIVE:fnBees(v,g);break;
  case FZ_BRIDGE:fnBridge(v,g);break;
  case FZ_SWIM:if(timed&&g->f>=91120)turnShot(v,g);else fnSwim(v,g);return;
  case FZ_PAD:fnBarnYard(v,g);break;
  case FZ_ROOM:if(timed&&g->f>=93366&&g->f<93558)loftShot(v,g);else if(timed&&g->f>=92780&&g->f<92938)cornerShot(v,g);else fnBarn(v,g,timed);break;
  default:return;
 }
 if(g->area!=FZ_ROOM)fnPerson(v,g);
 if(timed&&g->f>=92110&&g->f<92147){
  int m=clamp((abs_i(g->f-92123)-7)/4,0,4);
  for(int i=0;i<57600;i++){
   Pixel p=out[i];
   out[i]=!m?1:m==1?((p>>2)&0x39ce)|1:m==2?((p>>1)&0x7bde)|1:p;
  }
 }
 if(timed&&g->f>=93981){
  for(int i=0;i<57600;i++)out[i]=((out[i]>>1)&0x7bde)+0x7bdf;
 }
}
