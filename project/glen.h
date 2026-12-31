#include "glen_assets.h"
#include "glen_step.h"
// Positions are in local map units. Height zero is the tilled field.
static int glFloor(int z){
 if(z<112)return 72;
 if(z<357)return 72-(z-112)*126/245;
 if(z<447)return -54;
 if(z<630)return -54+(z-447)*84/183;
 if(z<890)return 30-(z-630)*30/260;
 return 0;
}
// Match the interpolated channel mesh for foot contacts and shadows.
static int glHeight(int x,int z){
 int delta=glBankDelta(x);
 if(z<244||z>=535)return glFloor(z);
 if(z<357+delta)return glFloor(244)+(z-244)*(-54-glFloor(244))/(113+delta);
 if(z<447+delta)return -54;
 return -54+(z-447-delta)*(glFloor(535)+54)/(88-delta);
}
static L3Rig glRig(BrookCam*c,int x,int y,int z,int yaw,int tilt){
 return (L3Rig){c,hiSin(tilt),hiSin(tilt+16),y-71,hiSin(yaw+16),hiSin(yaw),x,z};
}
static void glBand(L3Rig*r,int y,int h,int radius,int upper,int v,int V,const Pixel *tex,int mask){
 l3Ring(r,71+y,71+h,radius,upper,v,V,tex,mask);
}
static void glOval(L3Rig*r,int y,int h,int radius,const Pixel*tex,int mask){
 glBand(r,y,y+h/3,1,radius,mask,mask*2/3,tex,mask);
 glBand(r,y+h/3,y+2*h/3,radius,radius,mask*2/3,mask/3,tex,mask);
 glBand(r,y+2*h/3,y+h,radius,1,mask/3,1,tex,mask);
}
static void glShadow(BrookCam*c,int x,int z,int radius){
 if(z-c->z<104)return;
 BrookCam s=*c;s.y-=glHeight(x,z);
 l3Shade(&s,x,z,radius);
}
static void glTail(BrookCam*c,int x,int y,int z,int yaw,int tilt){
 L3Rig r=glRig(c,x+hiSin(yaw)*8/256,y+20,z+hiSin(yaw+16)*8/256,yaw,tilt);
 glBand(&r,0,19,4,11,15,10,GL_FUR,15);
 glBand(&r,19,41,11,15,10,5,GL_FUR,15);
 glBand(&r,41,53,15,12,5,0,GL_FUR,15);
 glBand(&r,53,68,12,1,15,0,GL_TIP,15);
}
// Shoulder, hip, jaw and tail pivots move independently of heading.
#include "profile_tail.h"
#include "profile_face.h"
#include "pivot48_head.h"
static void glHeroPose(Glen*g,BrookCam*c,int bow,int sweep,int lift,int airborne,int flex,const signed char *motion){
 int t=g->t,x=g->x,z=g->z,y=glHeight(x,z)+g->h;
 int yaw=bow>=0?1:(g->face+g->spin)&63;
 int turning=lift&&g->f>=93490&&g->f<=93530;
 if(turning)yaw=landingAngle(g->f,0);
 int cs=hiSin(yaw+16),sn=hiSin(yaw);
 int walk=g->walk&&bow<0&&!g->h&&!flex;
 int gait=walk?hiSin(g->stride)/32:g->h?5:0;
 int tilt=bow>0?bow:0;
 if(lift&&g->f>=93474&&g->f<=93557){tilt=flex; gait=airborne?9:hiSin((g->f-93474)*5)/27;}
 int tail=bow>=0?clamp(10-bow/2,2,12):g->h?14:walk?12+hiSin(t*2)/100:6+hiSin(t)/90;
 if(motion)gait+=motion[3];
 if(!airborne)glShadow(c,x,z,23);
 if(lift)profileTail(c,x,y,z,sweep<0?1:-1,lift+(motion?motion[0]:0),motion?motion[1]:0,g->f>=93478&&g->f<93495);else if(cs>=0)glTail(c,x,y,z,bow>=0?-13:yaw,tail);
 if(walk)y+=abs_i(gait)/3;
 for(int k=-1;k<=1;k+=2){
  int d=sn<0?k:-k;
  int off=d*gait;
  int tuck=lift&&airborne&&g->f>=93474&&g->f<93496;
  L3Rig q=glRig(c,x+(d*cs*6+off*sn)/256-(tuck?10:0),y+(off>0?off/2:0)+(tuck?6:0),z+(-d*sn*6+off*cs)/256,yaw,off/2);
  glBand(&q,3,21,4,5,15,1,GL_FUR,15);
  if(turning){
   q.cx+=sn*5/256;q.cz-=cs*3/256;
   glBand(&q,0,6,8,6,7,0,GL_SHOES,7);
   glBand(&q,0,2,7,8,15,1,GL_TIP,15);
   continue;
  }
  glBand(&q,0,6,6,5,7,0,GL_SHOES,7);
  glBand(&q,0,2,5,6,15,1,GL_TIP,15);
 }
 L3Rig body=glRig(c,x,y+17,z,yaw,-tilt/3);
 glBand(&body,-3,6,6,12,15,1,GL_FUR,15);
 glBand(&body,6,19,12,9,15,0,GL_BIB,15);
 glBand(&body,19,22,9,5,8,2,GL_BIB,15);
 for(int k=-1;k<=1;k+=2){
  int punch=g->move==GPUNCH&&k>0;
  int spread=g->move==GSPIN||g->move==GFLICK;
  int dx=k*(spread?19:12),dz=-k*gait/2;
  int sx=x+(dx*cs+dz*sn)/256,sz=z+(dz*cs-dx*sn)/256;
  L3Rig q=glRig(c,sx,y+34,sz,yaw,punch?16:spread?9:-k*gait);
  glBand(&q,punch?-24:-12,0,3,4,15,1,GL_FUR,15);
  glOval(&q,punch?-32:-18,punch?13:8,punch?7:4,GL_TIP,15);
 }
 int shift=tilt*3/4;
 int hy=y+37-tilt;
 L3Rig head=glRig(c,x+shift*sn/256,hy,z-shift*cs/256,yaw,-tilt/2);
 if(turning){
  landingHead(c,head.cx+(g->f>=93498&&g->f<93501?6:0),hy,head.cz,landingAngle(g->f,1));
  return;
 }
 int front=cs>=-40;
 if(lift)profileFace(&head,sweep<0?-1:1);else{
 const Pixel*face=front?GL_FACE:GL_FUR;
 glBand(&head,0,6,6,14,front?46:15,front?35:11,face,front?63:15);
 glBand(&head,6,20,14,13,front?35:11,front?9:5,face,front?63:15);
 glBand(&head,20,24,13,5,front?9:5,1,face,front?63:15);
 }
 for(int k=-1;k<=1;k+=2){
  L3Rig ear=glRig(c,head.cx+11*k*cs/256,hy+18,head.cz-11*k*sn/256,yaw,0);
  glBand(&ear,0,7,5,2,12,1,GL_FUR,15);
 }
 if(!lift&&cs<0)glTail(c,x,y,z,yaw+(yaw>32?9:-9),tail);
}
static void glHero(Glen*g,BrookCam*c,int bow){glHeroPose(g,c,bow,0,0,0,0,0);}
static void glTeacher(Glen*g,BrookCam*c,int x,int z){
 if(z-c->z<135)return;
 glShadow(c,x,z,36);
 int f=g->f,turn=hiSin(g->t/2)/50,bow=0,lift=0,tilt=0;
 if(f>=73495&&f<73524)bow=16-abs_i(73509-f);
 if(f>=77178&&f<=77208)bow=16-abs_i(77193-f);
 if(f>=77243&&f<77270)turn=(f-77243)*3;
 if(f>73906&&f<73964)turn=29;
 if(f>74310&&f<74518)turn=32;
 if(g->flip){tilt=(25-g->flip)*64/25;lift=g->flip*(25-g->flip)/2;}
 if(g->stage==2&&f<73768)lift+=abs_i(hiSin(g->t*2))/4;
 L3Rig r=glRig(c,x,71+lift,z,turn,tilt);
 glBand(&r,-71,-22,4,3,7,0,GL_WOOD,7);
 glBand(&r,16,33,4,4,7,0,GL_WOOD,7);
 int rise=hiSin(g->t*2)/37+bow/2;
 for(int k=-1;k<=1;k+=2){
  l3Arm(&r,k,48,74,4,4,rise,GL_BARK);
  l3Arm(&r,k,7,58,4,11,rise,GL_PURPLE);
 }
 glBand(&r,-32,18,24,12,31,1,GL_COAT,31);
 glBand(&r,18,20,12,1,15,0,GL_PURPLE,15);
 if(bow>0){
  r=glRig(c,x,99-bow*2,z-bow*2,turn,-bow);
  r.lift-=28;
 }
 const Pixel*face=r.turn<0||bow>7?GL_BACK:GL_HEAD;
 int m=face==GL_HEAD?63:31;
 glBand(&r,24,34,6,23,face==GL_HEAD?46:31,face==GL_HEAD?36:24,face,m);
 glBand(&r,34,48,23,27,face==GL_HEAD?36:24,face==GL_HEAD?19:13,face,m);
 glBand(&r,48,62,27,18,face==GL_HEAD?19:13,6,face,m);
 glBand(&r,62,66,18,3,6,1,face,m);
 glBand(&r,66,76,5,2,7,0,GL_LEAF,7);
}
static void glBox(BrookCam*c,int x,int y,int z,int r,const Pixel *tex){
 if(z-c->z<96)return;
 int h=y+2*r;
 bquad(c,bp(c,x-r,y,z-r,0,31),bp(c,x+r,y,z-r,63,31),bp(c,x+r,h,z-r,63,0),bp(c,x-r,h,z-r,0,0),tex,31,0);
 int side=x<c->x?r:-r;
 ribbon(c,z-r,z+r,x+side,y,x+side,h,x+side,y,x+side,h,tex,64,0,31,31,1);
 if(c->y>h)ribbon(c,z-r,z+r,x-r,h,x+r,h,x-r,h,x+r,h,tex,64,31,0,31,0);
}
static void glFruit(BrookCam*c,int x,int y,int z,int tt){
 if(z-c->z<105)return;
 glShadow(c,x,z,26);
 L3Rig r=glRig(c,x,y,z,tt/3,0);
 glOval(&r,0,41,27,tt?GL_GRIN:GL_PUMPKIN,31);
 glBand(&r,40,52,5,3,7,0,GL_LEAF,7);
}
static void glSlope(BrookCam*c,int a,int b,int x,int X,const Pixel*t,int mask,int scroll){
 int near=clamp(a,c->z+70,3000);
 if(b<=near||a>c->z+1350)return;
 int u=(X-x)/2,v=(b-near)/2;
 ribbon(c,near,b,x,glFloor(near),X,glFloor(near),x,glFloor(b),X,glFloor(b),t,u,scroll,scroll+v,mask,0);
}
// Two separate shorelines swing toward the left side of the approach.
// Maintain the same bank height at each shared vertex.
static int glShift(int x,int z){
 int strength=z==357||z==447?100:0;
 return glBankDelta(x)*strength/100;
}
static void glShore(BrookCam*c,int z,int Z,const Pixel*t,int scroll){
 for(int i=-5;i<5;i++){
  int x=i*150,X=x+150;
  int p=z+glShift(x,z),q=z+glShift(X,z),r=Z+glShift(X,Z),s=Z+glShift(x,Z);
  int near=c->z+52;
  if(r<=near&&s<=near)continue;
  p=clamp(p,near,2600);q=clamp(q,near,2600);r=clamp(r,near,2600);s=clamp(s,near,2600);
  bquad(c,bp(c,x,glFloor(z),p,0,scroll),bp(c,X,glFloor(z),q,64,scroll),
    bp(c,X,glFloor(Z),r,64,scroll+48),bp(c,x,glFloor(Z),s,0,scroll+48),t,63,0);
 }
}
static void glField(Glen*g,BrookCam*c){
 int f=g->f;
 Pixel *o=c->out;
 int wall=g->stage==1||g->stage==8||g->stage==4||g->stage==5||(!g->stage&&g->z>540);
 if(wall){
  blit(o,GL_WALL,64,64,0,0,320,180,0);
  if(g->stage!=4)blit(o,GL_HEDGE,160,32,0,-13,320,g->stage==5?36:62,0);
 }else{
  int dawn=!g->stage;
  blit(o,dawn?GL_DALE:GL_HIGH,192,dawn?56:48,0,0,320,117,0);
  blit(o,GL_GREEN,64,64,0,110,320,70,0);
 }
 if(f>=73524&&f<73566)blit(o,GL_STREAM,96,64,0,0,320,175,0);
 if(g->stage==1||g->stage==8){
  int reaction=f>=73524&&f<73566;
  int back=c->z+(reaction?265:370);
  int front=c->z+81;
  ribbon(c,front,back,-570,0,570,0,-570,0,570,0,GL_DIRT,320,68,0,63,0);
  return;
 }
 if(g->stage==7||g->stage==6)blit(o,GL_STREAM,96,64,0,0,320,95,0);
 
 if(f>=73801&&f<74810){
  L3Rig q=glRig(c,110,0,1990,0,0);
  glBand(&q,-5,366,162,100,31,1,GL_WHITE,31);
  glBand(&q,366,433,117,6,31,1,GL_BARK,31);
 }
 static const int depth[]={-505,112,244,357,447,535,630,769,890,1040,1190,1360,1510,1660,1850,2100,2600,3200};
 for(int i=16;i>=0;i--){
  int z=depth[i],Z=depth[i+1];
  if(Z<=c->z+70||(!g->stage&&z>g->z+466))continue;
  const Pixel *tex=i==3?GL_RIVER:i<8?GL_GRASS:i<11?GL_DIRT:GL_RED;
  if(!g->stage&&i>=1&&i<=5)glShore(c,z,Z,tex,i==3?g->t%64:0);
  else glSlope(c,z,Z,-1600,1600,tex,63,0);
  if(i==0){
   glSlope(c,z,Z,-46,3,GL_PATH,31,0);
   glSlope(c,z,Z,86,139,GL_STONE,31,0);
  }else if(i>8&&i<16){
   int edge=i>=12?274:396;
   glSlope(c,z,Z,edge,1600,GL_GREEN,63,0);
   glSlope(c,z,Z,-1600,-435,GL_GREEN,63,0);
  }
 }
}
static void glDetails(Glen*g,BrookCam*c){
 int f=g->f;
 if(g->stage==0){
  if(g->z<284)brookSprite(c,224,28,318,GL_BARN,112,44,266,0);
  if(g->z<127){
   L3Rig r=glRig(c,-87,72,101,0,0);
   glBand(&r,0,74,34,25,31,0,GL_BARK,31);
   glBand(&r,74,76,25,1,31,0,GL_BARK,31);
   facade(c,116,7,23,72,72,123,GL_POST,15);
   brookSprite(c,32,148,114,GL_MILL,64,20,60,0);
   brookSprite(c,-23,167,114,GL_LEFT,48,20,49,0);
  }
  for(int i=20;i>=0;i--){
   int z=i*37,x=hiSin(i*13)/3+(i%2?108:-108);
   if((z-glBankDelta(x)>345&&z-glBankDelta(x)<463)||z+90<g->z||z>g->z+326)continue;
   brookSprite(c,x,glHeight(x,z),z,GL_FLOWER,20,20,16,0);
  }
 }
 if(g->stage!=1&&g->stage!=8&&(g->stage>0||g->z>598)){
  if(1364-c->z>120&&abs_i(c->x+338)<690){
   L3Rig r=glRig(c,-338,0,1364,0,0);
   glShadow(c,-338,1364,42);
   glBand(&r,0,27,43,26,31,0,GL_BARK,31);
   glBand(&r,27,85,26,21,31,0,GL_BARK,31);
   glBand(&r,85,130,21,25,31,0,GL_EYES,31);
   glBand(&r,130,132,25,1,31,0,GL_BARK,31);
   r.lift=27;
   l3Arm(&r,1,17,70,6,3,7,GL_BARK);
  }
  for(int j=5;j>=0;j--)for(int k=0;k<6;k++){
   int z=1160+j*118+k*7,x=-391+134*k+hiSin(j*7+k*3)/8;
   if(z>c->z+116&&abs_i(z-g->z)>35)brookSprite(c,x,0,z,GL_PLANT,28,32,28,k&1);
  }
 }
 if((f<73524||f>=73566)&&(g->stage==1||g->stage==8||g->stage==5||g->stage==7||(!g->stage&&g->z>785))){
  for(int i=0;i<8;i++){
   int t=(g->t*3+i*53)%415,y=73+hiSin(t+i*4)/5-i;
   if(f<73433)y=106+i%4*4;
   int size=9+(i*19+g->t/6)%21;
   if((g->t/6+i)&1)blit(c->out,GL_WINGS,48,32,t-52,y,size,size*2/3,i&1);
   else blit(c->out,GL_RAVEN,40,56,t-52,y,size*2/3,size,i&1);
  }
 }
}
static void glBurst(Glen*g,BrookCam*c){
 int t=20-g->burst;
 if(!g->burst)return;
 for(int k=0;k<7;k++){
  int x=g->bx+hiSin(k*9)*t/62,z=g->bz+hiSin(k*9+16)*t/71,y=g->bh+21+t*(20-t)/2;
  if(z-c->z<98)continue;
  L3Rig r=glRig(c,x,y-3*k,z,k*7+t*2,t*3);
  glBand(&r,-6,5,5,9,24,1,g->broken==7?GL_BOX:GL_PUMPKIN,31);
  if(k<4)brookSprite(c,x,4+t,z,GL_DUST,40,32,39-t,0);
 }
}
static void glDraw(Glen*g,Pixel*out){
 int f=g->f,a=g->stage,tx=glTeachers[a][0],tz=glTeachers[a][1];
 int x=g->x,z=g->z;
 int teacher=a!=0||z>=514;
 int returning=f>=73524&&f<73566;
 int close=a==1||a==8;
 if(a==2&&f<73855){
  int t=clamp(f-73621,0,178);
  tx=-160*t/178;tz=1120+330*t/178;
 }
 // Avoid placing the scarecrow on top of the player in a close shot.
 if(!close&&a>1&&abs_i(tx-x)<50&&abs_i(tz-z)<133)
  tx+=tx<x?-51:51;
 int i=g->broken;
 int useObjective=a>=2&&a<=6&&(g->visit||a==6);
 int ox=useObjective?glTargetX(g,i):tx,oz=useObjective?glTargetZ(g,i):tz;
 if(g->burst>4){ox=g->bx;oz=g->bz;}
 int dx=abs_i(ox-x),dz=abs_i(oz-z);
 BrookCam cam={out,x,glHeight(x,z)+110,z-303,g->t,160,-3};
 BrookCam *c=&cam;
 if(!a){
  int fly=clamp(73207-f,0,31);
  c->z-=fly*8;c->y+=fly*2;
  c->x+=hiSin((f-73176)/3)*clamp(z/2,0,83)/256;
  if(z>180&&z<640){int t=clamp(200-abs_i(z-406),0,148);c->y+=t;c->pitch-=t*2/3;}
 }else if(close){
  c->x=0;c->z=tz-315;c->y=146;c->pitch=10;
  if(returning){c->x=x;c->y=69;c->z=z-150;c->pitch=-10;}
  else if(f>=77178&&f<=77210)c->z+=clamp((77210-f)*3,0,93);
  else if(f>=77257)c->x=44;
  if(f>=77302){c->x=0;c->z=760;c->y=154;}
 }else{
  int back=clamp(231+dx*3/4+dz/5,226,618);
  c->x=(x+ox)/2;c->z=(z<oz?z:oz)-back;c->y=back/3+22+clamp(dz/5,0,92);
  if(a==3||a==4){c->y+=33;c->pitch-=16;}
  if(a==5||a==6||a==7){c->y+=49;c->pitch-=27;}
  if(g->h>42)c->y+=(g->h-42)/2;
  if(a==4||a==5){c->pitch+=18;c->y-=17;}
  if(a==7&&f>77034){c->pitch+=11;c->y-=21;}
  if((a==3||a==4||a==5)&&dx<198&&dz<180&&g->visit){
   c->z-=50;c->y+=21;c->pitch+=4;
  }
 }
 glField(g,c);
 if(!close)for(int j=0;j<16;j++){
  int px=g->tracks[j][0],pz=g->tracks[j][1];
  if(pz&&pz>c->z+94)glShadow(c,px,pz,6);
 }
 glDetails(g,c);
 if(a>=2&&a<=6&&useObjective&&g->burst<=4){
  if(i==6){glShadow(c,ox,oz,34);glBox(c,ox,0,oz,23,GL_BOX);}
  else{
   int y=glObjectives[i][2]+(i==2?hiSin(g->t)/25:0);
   if(a==5)for(int k=5;k>i;k--)glFruit(c,glTargetX(g,k),0,glTargetZ(g,k),g->t);
   glFruit(c,ox,y,oz,i>=3?g->t:0);
  }
 }
 if(a==7)for(int k=0;k<5;k++)if(!(g->taken&(1<<k))){
  int age=clamp(f-76806,0,28);
  int bx=120+(glDrops[k][0]-120)*age/28,bz=1220+(glDrops[k][1]-1220)*age/28;
  brookSprite(c,bx,5+age*(28-age)/3,bz,GL_AMMO,32,16,28,0);
 }
 if(teacher&&!returning&&tz>=z)glTeacher(g,c,tx,tz);
 if(!close||returning||f>=77302){
  if(g->wet||g->land)brookSprite(c,x,glHeight(x,z)+3,z,GL_DUST,40,32,g->wet?46:23,0);
  glHero(g,c,returning?clamp(14-abs_i(f-73549),0,14):-1);
 }
 if(teacher&&!returning&&tz<z&&tz>c->z+175)glTeacher(g,c,tx,tz);
 if(a==8&&f>=77244){
  if(f<77283)for(int j=0;j<9;j++){
   int k=g->t*3+j*7;
   brookSprite(c,(f>77262?78:0)+hiSin(k)/3,93+hiSin(k+16)/9+f-77244,1064,GL_SPARK,24,24,24,0);
  }
  if(f>=77270)glBox(c,85,clamp((77295-f)*3,0,80),1080,26,GL_GIFT);
 }
 glBurst(g,c);
 if(!close&&f<77210){
  int d=clamp(73320-f,0,144),bx=clamp(185+hiSin(g->t/2)/4-d/3,25,287);
  int sz=a==2&&f<73955?49:29;
  int by=38+hiSin(g->t*2)/27;
  if(a>1){bx=72+hiSin(g->t/3)/8;by+=30;}
  if((g->t/3)&1)blit(out,GL_FLY,64,40,bx,by,sz,sz*5/8,0);
  else blit(out,GL_BEE,44,24,bx,by,sz,sz/2,0);
 }
 int line=glLine(g);
 if(line>=0){
  int bx=line==1?34:line>=8&&line<=10?48:line==16?26:line>=11&&line<=13?149:86;
  int by=line==1?45:line<=2?14:line>=15?10:4;
  if(line==5||line==6)bx=15;
  int width=line==1||line==3||line==4?105:145;
  blit(out,GL_TEXT+line*4320,108,40,bx,by,width,line==11?61:46,0);
 }
 if(a==7&&g->ammo&&f<77012&&g->ammo<=4){
  blit(out,GL_TEXT+73440+clamp(g->ammo-1,0,3)*960,40,24,260,8,40,24,0);
  blit(out,GL_AMMO,32,16,264,36,32,16,0);
 }
}
