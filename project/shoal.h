#include "shoal_step.h"
#ifdef __mips__
#define SQ_BASE ((const Pixel*)0x802bc200u)
#else
static Pixel sqTex[224256];
#define SQ_BASE sqTex
#endif
#include "shoal_assets.h"
typedef struct {int x,y,z,u,v;} SqV;
typedef struct {BrookCam c;Shoal*g;int yaw,sn,cs,sub,wet,high,low,sky,dist,reverse,warm;} SqView;
static int sqX(SqView*v,int x,int z){
 return ((x-v->g->x)*v->cs-(z-v->g->z)*v->sn)/256;
}
static int sqZ(SqView*v,int x,int z){
 return 1400+((z-v->g->z)*v->cs+(x-v->g->x)*v->sn)/256;
}
static SqV sqP(SqView*v,int x,int y,int z,int u,int w){
 return (SqV){sqX(v,x,z),y,sqZ(v,x,z),u,w};
}
// Clip textured faces before projection. Preserve UVs along the near plane.
static void sqQuad(SqView*v,SqV a,SqV b,SqV c,SqV d,const Pixel*image,int mask,int shade){
 SqV in[4]={a,b,c,d};BrookPoint q[6];int n=0,near=v->c.z+62;
 for(int k=0;k<4;k++){
  SqV p=in[k],r=in[(k+1)%4];
  if(p.z>=near)q[n++]=bp(&v->c,p.x,p.y,p.z,p.u,p.v);
  if((p.z>=near)!=(r.z>=near)){
   int y=near-p.z,w=r.z-p.z;
   q[n++]=bp(&v->c,p.x+(r.x-p.x)*y/w,p.y+(r.y-p.y)*y/w,near,
          p.u+(r.u-p.u)*y/w,p.v+(r.v-p.v)*y/w);
  }
 }
 if(n<3)return;
 bquad(&v->c,q[0],q[1],q[2],q[n>3?3:2],image,mask,shade);
 if(n==5)bquad(&v->c,q[0],q[3],q[4],q[4],image,mask,shade);
}
static void sqTile(SqView*v,int x,int X,int z,int Z,int y,int Y,const Pixel*t,int mask,int u,int w,int shade){
 sqQuad(v,sqP(v,x,y,z,0,0),sqP(v,X,y,z,u,0),sqP(v,X,Y,Z,u,w),sqP(v,x,Y,Z,0,w),t,mask,shade);
}
static void sqVertical(SqView*v,int x,int z,int X,int Z,int y,int Y,const Pixel*t,int mask,int u,int w,int shade){
 sqQuad(v,sqP(v,x,y,z,0,w),sqP(v,X,y,Z,u,w),sqP(v,X,Y,Z,u,0),sqP(v,x,Y,z,0,0),t,mask,shade);
}
static void sqWalls(SqView*v,int x,int X,int z,int Z,int base,int top,const Pixel*t,int mask,int width,int h){
 int px=v->g->x-v->dist*v->sn/256,pz=v->g->z-v->dist*v->cs/256;
 if(px<x||px>X){
  int i=px<x?x:X;
  sqVertical(v,i,z,i,Z,base,top,t,mask,width,h,1);
 }
 if(pz<z||pz>Z){
  int k=pz<z?z:Z;
  sqVertical(v,x,k,X,k,base,top,t,mask,width,h,0);
 }
}
static void sqCam(SqView*v,Shoal*g,Pixel*out,int timed){
 int f=g->f,mode=g->mode;
 int sub=mode==SQ_WATER&&g->y<=-41;
 int deck=mode==SQ_HANG||mode==SQ_PULL||(g->on>0&&g->on<6);
 int side=g->z< -283&&g->stage>=6;
 int yaw=0;
 if(timed){
  static const short keys[][2]={
   {0,15},{98,12},{286,20},{362,7},{511,0},{602,-7},{751,6},{903,12},
   {968,19},{1080,26},{1185,22},{1344,12},{1451,15},{1585,14},{1770,25},{1903,32},
   {1972,31},{2030,11},{2124,2},{2241,-5},{2304,-9},{2381,0},{2500,0},{2573,4},
   {2616,9},{2700,17},{2820,28},{2918,34},{3018,16},{3115,4},{3205,19},{3322,26},
   {3432,29},{3586,32},{3640,35},{3720,26},{3790,19},{3835,5},{3868,-7},{3951,0},
   {4050,0},{4164,10},{4350,21},{4500,28},{4598,19},{4666,10},{4742,16},{4818,-5},
   {4940,0},{5070,0},{5177,-5},{5238,-3},{5311,-6},{5406,-3},{5485,4},{5510,6},{5540,-1},
   {5588,-4},{5652,-6},{5703,-3},{5758,24},{5826,31},{5936,32},{6012,32},{6158,31},{6321,29},
   {6508,32},{6640,29},{6810,32},{6950,32},{7025,34},{7154,32}};
  int a=f-SQ_FIRST,i=1;
  while(keys[i][0]<a)i++;
  yaw=crNearest(keys[i-1][1],keys[i][1],keys[i-1][0],keys[i][0],a);
 }else if(g->stage>=6)yaw=32;
 else if(!g->stage&&g->x>125)yaw=-9;
 int t=g->t;
 int close=mode==SQ_WATER&&!sub;
 int back=sub?212:close?222:deck?308:331;
 int h=sub?g->y+14:close?41:201;
 if(sub)h=clamp(h,-168,-18);
 if(deck)h=g->on==5&&mode==SQ_RUN?365:195+(g->on>=4?87:0);
 if(mode==SQ_HANG)h=145+sqTop(g->on,t);
 if(mode==SQ_AIR)h=162+clamp(g->y,0,169)/2;
 if(side||g->on==6)h=126+sqBank(g->z);
 if(timed&&f>=86047&&f<86304)back=362;
 if(deck)h-=40;
 if(g->on==5&&mode==SQ_RUN)h-=39;
 int pitch=sub?49:close?12:75-(h-clamp(g->y,0,145))*222/back;
 int edge=timed&&((f>=82527&&f<82647)||(f>=86324&&f<86401)||(f>=86711&&f<87276));
 if(timed&&f>=86304&&f<86337){h=277;back=376;pitch=-21;}
 if(edge&&!sub){h=250;back=296;pitch=-117;}
 if(sub&&timed&&g->x>140&&g->x<325&&yaw>0&&yaw<24)yaw=2-yaw/2;
 if(sub&&timed){
  pitch+=hiSin(t/4)/23;
  if(f>82657&&f<82788)pitch-=23;
  if(f>=84044&&f<84233)pitch+=27;
 }
 if(mode==SQ_HANG||mode==SQ_PULL)pitch=57-(h-sqTop(g->on,t))*222/back;
 v->c=(BrookCam){out,0,h,1400-back,t,160,pitch};
 v->g=g;v->yaw=yaw;v->cs=hiSin(yaw+16);v->sn=hiSin(yaw);
 v->warm=0;v->sub=sub;v->wet=close;v->high=deck;v->low=edge;v->dist=back;v->reverse=v->cs<0;
 v->sky=(f>=87103)||(g->stage>=7);
}
static void sqWake(SqView*v,int x,int z,int size){
 BrookCam*c=&v->c;int X=sqX(v,x,z),Z=sqZ(v,x,z),d=Z-c->z;
 if(d<100)return;
 BrookPoint b=bp(c,X,1,Z,0,0);
 int rx=size*222/d;
 if(!rx)return;
 for(int k=0;k<2;k++){
  int r=rx*(13+((c->t+7*k)%16))/25;
  for(int j=0;j<64;j++){
   int u=b.x+hiSin(j)*r/256,y=b.y+hiSin(j+16)*r/1024;
   if((unsigned)u>=319||(unsigned)y>=180||(j+c->t%3)%7==1)continue;
   Pixel*p=c->out+320*y+u;
   *p=(((*p>>1)&0x7bde)+0x7bdf);p[1]=*p;
  }
 }
}
static void sqMill(SqView*v,int x,int z){
 BrookCam*c=&v->c;
 L3Rig tower=glRig(c,x,53,z,0,0);
 glBand(&tower,0,333,92,42,31,0,SQ_TOWER,31);
 glBand(&tower,333,402,57,1,31,1,GL_BARK,31);
 L3Rig axle=glRig(c,x,344,z-61,0,0);
 glOval(&axle,-14,28,16,GL_WOOD,7);
 for(int k=0;k<4;k++){
  int a=v->g->t/2+16*k,s=hiSin(a),b=hiSin(a+16);
  BrookPoint q[4];
  for(int j=0;j<4;j++){
   int r=j==1||j==2?198:16,h=(j<2?1:-1)*(r/8+3);
   q[j]=bp(c,x+(s*r+b*h)/256,344+(b*r-s*h)/256,z-64,j<2?0:63,r==198?0:31);
  }
  bquad(c,q[0],q[1],q[2],q[3],GL_PURPLE,31,0);
 }
}
// Only fill the scanlines left uncovered by the projected planes. Preserve
// the full-screen texture coordinates in each band.
static void sqBand(Pixel*out,const Pixel*tex,int y0,int y1,int origin,int h){
 for(int i=clamp(y0,0,180);i<clamp(y1,0,180);i++){
  const Pixel*r=tex+(i-origin)*h/(180-origin)*64;
  Pixel*d=out+i*320;
  for(int j=0;j<320;j++)d[j]=r[(j*819)>>12];
 }
}
static void sqScenery(SqView*v){
 Pixel*out=v->c.out;
 BrookCam*c=&v->c;Shoal*g=v->g;int t=g->t;
 int hz=47+c->pitch;
 if(v->sub){
  sqBand(out,CR_DEEP,0,hz+c->y*222/57,0,32);
  sqBand(out,CR_DEEP,hz+c->y*222/1065,hz+(c->y+212)*222/1065,0,32);
  sqBand(out,CR_DEEP,hz+(c->y+212)*222/57,180,0,32);
  for(int k=5;k>=0;k--){
   int a=c->z+57+168*k,b=a+168;
   const Pixel*floor=(g->f<81102||(g->f>=81370&&g->f<81502)||(g->f>86352&&g->f<86521))?SQ_PINK:
     (g->f>82432&&g->f<82797)||g->f>=83320?SQ_LIGHT:SQ_GREEN;
   basinPlane(c,a,b,-212,-212,floor,63,0);
   basinPlane(c,a,b,0,0,CR_W(BA_SKY),31,-t/4);
  }
  if(g->f>=81351&&g->f<81510){
   int o=c->z+885;
   ribbon(c,o,o+30,-565,-212,-190,-212,-565,25,-190,25,CR_W(BA_FALLING),74,t,t+100,31,0);
  }
  return;
 }
 int cut=clamp(hz+24,0,155);
 if(g->f>=80654&&g->f<80922)blit(out,SQ_CLEAR,224,56,0,0,320,clamp(cut,1,170),0);
 else if((g->f>=81587&&g->f<81734)||(g->f>=82624&&g->f<=82960)||(g->f>=86586&&g->f<87103))blit(out,SQ_SHELF,224,64,0,0,320,clamp(cut,1,170),0);
 else if(v->sky)blit(out,SQ_SUN,176,44,0,0,320,clamp(cut,1,170),0);
 else if(v->reverse&&g->z>-140)blit(out,SQ_CLOUD,176,48,0,0,320,clamp(cut,1,170),0);
 else blit(out,SQ_CLIFF,240,58,0,0,320,clamp(cut,1,170),0);
 if(cut>0){
  if(v->reverse&&g->f>81733){
   blit(out,SQ_HILL,184,48,0,cut-24,320,37,0);
   if(g->z> -245)sqMill(v,-356+g->x/2,c->z+801);
  }else if(g->z<635&&g->f>=82960&&g->f<86338){
   int Z=c->z+1075;
   int x=(g->z>780?265:-680)-9*v->yaw;
   ribbon(c,Z,Z+10,x,-5,x+403,-5,x,474,x+403,474,CR_W(BA_FALLING),121,t,125+t,31,0);
  }
 }
 const Pixel *tex=g->f>=86590?(g->z< -205?SQ_BAY:SQ_SHALLOW):
  g->z> -84&&g->z<919&&g->f>82962?SQ_DEEP:g->z< -205?SQ_BAY:SQ_WAVE;
 sqBand(out,tex,cut,hz+c->y*222/1010,cut,64);
 int last=hz+c->y*222/50;
 sqBand(out,tex,last<cut?cut:last,180,cut,64);
 for(int k=5;k>=0;k--){
  int a=c->z+50+160*k,b=a+160;
  basinPlane(c,a,b,0,0,tex,63,t/5);
 }
 if(g->z>630&&v->cs>180&&!v->sub){
  sqTile(v,-1450,1510,1460,1710,0,154,SQ_SAND,31,535,41,0);
  sqTile(v,-1450,1510,1710,1860,154,213,SQ_LIME,63,587,41,0);
  int Z=c->z+989;
  int L=160+clamp((g->f-85912)/2,0,156),R=L+356;
  ribbon(c,Z,Z+10,L,-78,R,-78,L,502,R,502,CR_W(BA_FALLING),104,t,t+162,31,0);
  ribbon(c,Z-145,Z+10,L-100,-81,R+74,-81,L,-52,R,-52,SQ_FOAM,137,t/3,47+t/3,31,0);
 }
 if(g->z<385&&v->reverse&&g->f>81733){
  sqTile(v,-1080,1080,-358,-602,0,81,SQ_SAND,31,310,49,0);
  sqTile(v,-1080,1080,-602,-1130,81,138,SQ_LIME,63,378,112,0);
  if(g->z<=-245)sqMill(v,-229+g->x/2,c->z+clamp(1150+g->z,441,890));
  for(int j=0;j<14;j++){
   int x=(j*109)%978-460,z=-415-(j*97)%109;
   int X=sqX(v,x,z),Z=sqZ(v,x,z);
   if(Z>c->z+118)brookSprite(c,X,sqBank(z),Z,SQ_FROND,36,52,46,j&1);
  }
 }
}
static void sqRaft(SqView*v,int k){
 const SqDeck*d=sqDeck+k;
 int x=d->x-d->w,X=d->x+d->w,z=d->z-d->d,Z=d->z+d->d;
 int y=sqTop(k,v->g->t);
 if(sqZ(v,d->x,d->z)<v->c.z-120)return;
 if(v->sub||v->c.y<y){
  sqTile(v,x,X,z,Z,y-21,y-21,SQ_TOP,63,63,63,1);
 }else{
  int tilt=hiSin(v->g->t+21*k)/83;
  for(int j=0;j<3;j++){
   int a=z+(Z-z)*j/3,b=z+(Z-z)*(j+1)/3;
   sqTile(v,x,X,a,b,y-tilt+j*tilt*2/3,y-tilt+(j+1)*tilt*2/3,SQ_PLANK,31,63,31,0);
   for(int side=0;side<2;side++){
    int u=side?X-12:x+12;
    int m=(a+b)/2;
    int upper=y+2-tilt+(2*j+1)*tilt/3;
    int xx=sqX(v,u,m),zz=sqZ(v,u,m);
    if(zz>v->c.z+138)brookSprite(&v->c,xx,upper,zz,SQ_METAL,16,12,11,side);
   }
  }
 }
 sqWalls(v,x,X,z,Z,y-21,y,SQ_END,15,63,15);
}
static void sqStone(SqView*v,int k){
 const SqDeck*d=sqDeck+k;
 int x=d->x-d->w,X=d->x+d->w,z=d->z-d->d,Z=d->z+d->d;
 int h=d->h;
 if(v->c.y>h){
  for(int j=0;j<3;j++){
   int a=z+(Z-z)*j/3,b=z+(Z-z)*(j+1)/3;
   sqTile(v,x,X,a,b,h,h,SQ_STONE,63,157,k==4?14:48,0);
  }
 }
 sqWalls(v,x,X,z,Z,-228,h,v->sub?SQ_PIER:SQ_MOSS,v->sub?63:31,142,121);
}
static void sqBridge(SqView*v){
 const Pixel*face=v->sub?SQ_PIER:SQ_WALL;
 int m=v->sub?63:31;
 for(int k=0;k<2;k++){
  int z=k?100:-310,Z=k?907:-95;
  if(k&&v->g->z<10)Z=612;
  if(v->g->x<325&&v->g->x>125&&(v->sn< -100||(v->sub&&v->sn>28)))continue;
  sqWalls(v,325,492,z,Z,-218,103,face,m,144,135);
 }
 if(v->sub||(v->g->x<325&&v->sn< -100&&v->g->x>125))return;
 sqWalls(v,314,503,-315,914,75,120,face,m,324,31);
 if(v->c.y>120)sqTile(v,314,503,-315,914,120,120,CR_PAVER,31,86,418,0);
 else if(v->g->x>250)sqTile(v,314,503,-95,100,75,75,face,m,81,62,1);
}
static void sqSubDetails(SqView*v){
 Shoal*g=v->g;
 BrookCam*c=&v->c;
 for(int k=0;k<24;k++){
  int sign=k<12?-1:1;
  int x=sign<0?-317+(k%4)*19:145+(k%4)*21;
  int z=(sign<0?252:681)+(k%12)/4*26;
  int X=sqX(v,x,z),Z=sqZ(v,x,z);
  if(Z<c->z+109||abs_i(X)>Z-c->z||Z>c->z+911)continue;
  int h=71+hiSin(k*11)/8;
  L3Rig r=glRig(c,X,-211,Z,3*k,0);
  glBand(&r,0,h,12,10,31,0,CR_W(BA_CORAL),31);
  glBand(&r,h,h+7,10,1,16,0,CR_W(BA_CORAL),31);
 }
 for(int k=0;k<(v->warm?11:21);k++){
  int u=k*49+g->t/2;
  int X=sqX(v,(k*133)%816-383+hiSin(u)/3,(k*217)%1316-241);
  int Z=sqZ(v,(k*133)%816-383+hiSin(u)/3,(k*217)%1316-241);
  if(Z<c->z+119||Z>c->z+790||abs_i(X)>Z-c->z)continue;
  int y=-47-k*11%119+hiSin(u/2)/21;
  int w=34+k%5*4;
  if(k&1)brookSprite(c,X,y,Z,CR_W(BA_GOLD),56,40,w,hiSin(u+16)>0);
  else brookSprite(c,X,y,Z,CR_W(BA_STRIPE),60,48,w,hiSin(u+16)<0);
 }
}
static void sqSwimmer(SqView*v){
 Shoal*g=v->g;BrookCam*c=&v->c;
 int t=g->t,turn=(g->face-v->yaw)&63;
 int cs=hiSin(turn+16),sn=hiSin(turn),f=g->f;
 int stand=!v->sub&&(!g->walk||f<80750);
 int y=g->y+hiSin(t)/63;
 int kick=hiSin(3*t)/36;
 int down=g->y< -85?4:0;
 int tilt=stand?0:14+down;
 int headY=y+(stand?26:5-down*2);
 int tx=sn*26/256,tz=1400+cs*26/256;
 int hx=-sn*17/256,hz=1400-cs*17/256;
 if(stand){tx=sn*16/256;tz=1400+cs*16/256;hx=0;hz=1400;}
 const Pixel*coat=v->sub&&!v->warm?SQ_SKIN:GL_FUR;
 int mask=v->sub&&!v->warm?31:15;
 for(int j=0;j<3;j++){
  if(j==(cs<0?2:0)){
   L3Rig r=glRig(c,tx,y+1,tz,turn,stand?8:-10+kick/4);
   glBand(&r,-13,4,4,9,mask,mask/2,coat,mask);
   glBand(&r,4,26,9,16,mask,1,coat,mask);
   glBand(&r,26,40,16,11,mask,0,coat,mask);
   glBand(&r,40,52,11,1,15,0,v->sub&&!v->warm?SQ_TIPS:GL_TIP,15);
  }else if(j==1){
   L3Rig b=glRig(c,0,y,1400,turn,tilt);
   glBand(&b,-13,0,6,12,mask,1,coat,mask);
   glBand(&b,0,13,12,7,15,0,GL_BIB,15);
   for(int k=-1;k<=1;k+=2){
    int step=k*kick;
    L3Rig foot=glRig(c,(k*6*cs+sn*17)/256,y+(stand?-13:step),1400+(cs*17-k*sn*6)/256,turn,tilt);
    glBand(&foot,-12,5,4,5,mask,1,coat,mask);
    glBand(&foot,-17,-10,5,6,15,0,SQ_SHOES,15);
    L3Rig arm=glRig(c,(12*k*cs-6*sn)/256,y+step/3,1400+(-12*k*sn-6*cs)/256,turn,step-7);
    glBand(&arm,-14,0,3,4,mask,0,coat,mask);
    glOval(&arm,-18,8,4,GL_TIP,15);
   }
  }else{
   L3Rig head=glRig(c,hx,headY,hz,turn,0);
   if(cs>0){
    glBand(&head,-12,-6,4,14,46,34,GL_FACE,63);
    glBand(&head,-6,9,14,13,34,9,GL_FACE,63);
    glBand(&head,9,12,13,4,9,1,GL_FACE,63);
   }else glOval(&head,-11,25,14,coat,mask);
   for(int k=-1;k<=1;k+=2){
    L3Rig ear=glRig(c,hx+k*10*cs/256,headY+9,hz-k*10*sn/256,turn,0);
    glBand(&ear,0,8,5,2,mask,0,coat,mask);
   }
  }
 }
}
static void sqFigure(SqView*v){
 Shoal*g=v->g;BrookCam*c=&v->c;
 if(g->mode==SQ_WATER){sqSwimmer(v);return;}
 int atEdge=g->mode==SQ_HANG||g->mode==SQ_PULL;
 int turn=(g->face-v->yaw)&63;
 int ground=atEdge?g->y:g->on&&g->on<6?sqTop(g->on,g->t):g->on==6?sqBank(g->z):0;
 Glen actor={.f=g->f,.t=g->t,.stride=g->stride,.face=turn,.x=0,.z=1400,.h=g->y-ground,.walk=g->walk};
 BrookCam player=*c;player.y-=ground;
 glHero(&actor,&player,-1);
 if(atEdge){
  int y=sqTop(g->on,g->t);
  int grab=clamp(y-g->y-20,6,30);
  for(int k=-1;k<=1;k+=2){
   L3Rig arm=glRig(c,k*12*v->cs/256,g->y+21,1400+k*12*v->sn/256,turn,-3);
   glBand(&arm,0,grab,4,3,15,0,GL_FUR,15);
   glOval(&arm,grab,9,6,GL_TIP,15);
  }
 }
}
static void sqPickups(SqView*v,int deck){
 Shoal*g=v->g;BrookCam*c=&v->c;
 for(int i=0;i<2;i++){
  if(v->sub||deck!=sqNuts[i][2]||(g->flags&(1<<i)))continue;
  int X=sqX(v,sqNuts[i][0],sqNuts[i][1]),Z=sqZ(v,sqNuts[i][0],sqNuts[i][1]);
  if(Z<c->z+100)continue;
  int y=sqTop(deck,g->t)+hiSin(g->t)/96+5;
  brookSprite(c,X,y,Z,CR_W(BA_ACORN),40,48,39,0);
 }
}
static void sqSurface(SqView*v){
 Shoal*g=v->g;BrookCam*c=&v->c;
 int cy=47+c->pitch+c->y*222/v->dist;
 int t=g->t;
 if(v->wet&&!v->low){
  for(int y=clamp(cy-2,0,180);y<180;y++){
   Pixel*row=c->out+320*y;
   const Pixel*surface=g->f>=86590?SQ_SHALLOW:g->f>=80778&&g->f<80817?SQ_LIGHT:SQ_WAVE;
   const Pixel *tex=surface+64*((y+t/3)&63);
   int u=hiSin(t+y)/48;
   for(int j=0;j<320;j++){
    Pixel q=tex[(j+u)&63],r=row[j];
    row[j]=((q>>1)&0x7bde)+((r>>1)&0x7bde)+1;
   }
  }
  sqWake(v,g->x,g->z,38);
 }
 if(g->splash){
  for(int i=0;i<18;i++){
   int q=(i*17+2*t)%24;
   crBubble(c,hiSin(9*i)*q/130,g->y+q*(23-q)/3,1400+hiSin(i*13)/9,8+i%6);
  }
  for(int j=0;j<4;j++)brookSprite(c,hiSin(t+15*j)/12,3+j*5,1400-j*9,CR_W(BA_SPRAY),64,24,32,0);
 }
 if(v->sub)for(int j=0;j<6;j++){
  int age=(t+j*13)%62;
  if(g->y+age*2<0)crBubble(c,hiSin(t/2+j*13)/15,g->y+age*2,1390,6+age/3);
 }
}
static void sqDraw(Shoal*g,Pixel*out,int timed){
 SqView view;SqView*v=&view;sqCam(v,g,out,timed);
 BrookCam*c=&v->c;
 int f=g->f,t=g->t;
 sqScenery(v);
 int fish=(f<=80653||(f>=81213&&f<81860)||(f>=83280&&f<83759)||(f>=86147&&f<86414));
 int fishX=(f<80654?-100:hiSin(t/3)*86/256),fishZ=1444+hiSin(t/4)/3;
 if(fishX<42&&fishX>-42)fishX=fishX<0?-42:42;
 if(f>=86147&&f<86386)fishX=clamp(122-(f-86325),68,130);
 int fishY=v->sub?clamp(g->y+30,-158,-24):-20;
 if(v->sub){
  sqSubDetails(v);
  BrookCam shadow=*c;shadow.y+=211;
  l3Shade(&shadow,0,1400,21);
 }
 if(!v->sub&&g->z>-140&&g->z<1040){
  for(int i=0;i<9;i++){
   int u=g->t/2+13*i;
   int x=hiSin(u)*(266+i*7)/256,z=1400+hiSin(u+16)*3/4;
   if(z-c->z<182||abs_i(x)*2>z-c->z)continue;
   brookSprite(c,x,-34-i*9,z,CR_W(BA_STRIPE),60,48,32,hiSin(u+16)<0);
  }
 }
 int order[6],depth[7]={0},n=0;
 for(int k=1;k<=6;k++){
  int z=k==6?sqZ(v,401,clamp(g->z,-210,790)):sqZ(v,sqDeck[k].x,sqDeck[k].z);
  if(k==6&&(abs_i(401-g->x)>835||f>=86585||g->z>790))continue;
  if((f>=80654&&f<80919)||(f>=81587&&f<81722)||(f>=83443&&f<83498)){
   if(k==6||k<=3)continue;
  }
  if(v->sub&&f>=81355&&f<=81588&&k>=4)continue;
  if(k==6&&f>=83280&&f<83755&&g->x<289)continue;
  if(k!=6&&(z<c->z-145||z>c->z+1390))continue;
  int i=n++;
  while(i&&depth[order[i-1]]<z){order[i]=order[i-1];i--;}
  order[i]=k;depth[k]=z;
 }
 for(int i=0;i<n;i++){
  int k=order[i];
  if(k==6)sqBridge(v);else if(k<=3)sqRaft(v,k);else sqStone(v,k);
  sqPickups(v,k);
 }
 // Low camera looking across the bridge corner. The acorn silhouette
 // passes overhead. The shot does not establish a third pickup here.
 if(f>=80654&&f<80919){
  int w=clamp(55+abs_i(f-80798)*2,0,232);
  if(f>80776&&f<80844)w=clamp(2*abs_i(f-80809)-36,0,54);
  if(w>12){
   int base=c->y+(c->pitch+47-146)*208/222;
   ribbon(c,c->z+208,c->z+210,-248,base,w-195,base+11,-248,base+216,w-174,base+216,SQ_WALL,81,69,0,31,0);
  }
  if(f<80789){
   int x=39-(f-80722)*2/3;
   int y=c->y+(47+c->pitch-29-clamp(28-abs_i(f-80756)*2,0,28))*190/222;
   brookSprite(c,x,y,c->z+190,CR_W(BA_ACORN),40,48,50,0);
  }
 }
 if(fish&&fishZ>1400)crFish(c,fishX,fishY,fishZ,(t/48&1)?2:29,39,1);
 sqFigure(v);
 if(fish&&fishZ<=1400)crFish(c,fishX,fishY,fishZ,(t/48&1)?2:29,38,1);
 sqSurface(v);
 if(g->spark)for(int k=0;k<6;k++){
  int h=16-g->spark;
  brookSprite(c,hiSin(k*11)*h/99,g->y+18+h*2+hiSin(k*12+16)/18,1382,SQ_GLINT,40,40,25-h,0);
 }
 if(sqLine(f)==1)blit(out,SQ_TALK,132,38,f<82000?104:24,f<82000?46:17,132,38,0);
 if(sqLine(f)==2)blit(out,SQ_SECOND,104,56,f<81000?4:95,f<81000?118:18,104,56,0);
}
static int sqNext(int frame){
 static const int landmark[]={80634,80654,80722,80756,80909,80928,80946,81104,81240,81511,81590,
 81606,81734,81767,82070,82135,82242,82404,82624,82647,82793,82861,82889,82904,82960,
 83034,83059,83112,83127,83152,83160,83180,83205,83256,83512,83606,83807,84044,84119,84236,
 84352,84404,84429,84584,84669,84698,84722,84922,85045,85273,85424,85453,85564,85593,
 85656,85674,85718,85744,85808,85825,85892,85918,85980,86031,86047,86058,86070,86220,86304,
 86337,86340,86401,86470,86634,86874,87103,87284,87410,87589,87653,87733,SQ_LAST};
 if(frame>=SQ_LAST)return SQ_LAST+1;
 int i=1;
 while(landmark[i]<=frame)i++;
 int gap=landmark[i]-frame,n=gap/4;
 return frame+(n>1?gap/n:gap);
}
