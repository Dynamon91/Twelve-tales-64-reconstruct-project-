#include "crossing_step.h"
#ifdef __mips__
#define CR_BASE ((const Pixel*)0x80220000u)
#define CR_WATER ((const Pixel*)0x801a0000u)
#else
static Pixel crAtlas[486400],crWater[120864];
#define CR_BASE crAtlas
#define CR_WATER crWater
#endif
#include "crossing_assets.h"
#define CR_W(a) (CR_WATER+((a)-ROUTE))
// This mesh is projected in camera coordinates after rotating the local map.
static int crViewX(int x,int z,int yaw){return (x*hiSin(yaw+16)-z*hiSin(yaw))/256;}
static int crViewZ(int x,int z,int yaw){return (z*hiSin(yaw+16)+x*hiSin(yaw))/256;}
static int crYaw(Crossing*g){
 int f=g->f;
 if(g->stage==1){
  if(g->z>1400)return 0;
  if(f<78339)return 32-clamp(f-78270,0,66)*12/66;
  return clamp(78436-f,0,97)*20/97;
 }
 if(g->stage==3&&g->z<1630){
  if(f<78653)return 0;
  if(f<78735)return -clamp(f-78653,0,80)*14/80;
  if(f<78935)return -14;
  return -clamp(79002-f,0,67)*14/67;
 }
 return 0;
}
// The book page and glove are sampled from the same first recording as the field.
static void crPage(Pixel*out,int f){
 if(f<78169){
  int tap=clamp(f-78126,0,43);
  blit(out,CR_PAGE,320,180,-tap/5,0,320+tap/5,180,0);
  if(f>=78128){
   int dy=clamp(abs_i(f-78144)-9,0,16)*5;
   blit(out,CR_GLOVE,112,144,167+dy,-1+dy,140,183,0);
  }else if(f>=78094){
   int t=clamp(f-78112,0,16);
   blit(out,CR_TIP,48,104,300-5*t,86-5*t,63,135,0);
  }
  return;
 }
 int z=clamp(f-78208,0,8);
 if(z<5)blit(out,CR_COLOR,256,144,-z*84,-z*37,320+z*167,180+z*91,0);
 else blit(out,CR_VIGNETTE,152,96,0,0,320,180,0);
}
static void crTalk(Pixel*out,int f){
 int i=crSay(f);
 if(i<0)return;
 static const short pos[][4]={{172,109,138,59},{158,96,152,71},{34,31,154,56},{34,31,154,60},{90,14,140,44},{24,50,146,69}};
 const short *p=pos[i];
 blit(out,CR_SAY0+i*6656,128,52,p[0],p[1],p[2],p[3],0);
}
static void crField(Crossing*g,Pixel*out){
 int f=g->f,t=g->t,yaw=crYaw(g),z=g->z;
 int intro=clamp(78304-f,0,52);
 int far=g->stage==2,wall=(yaw<0||yaw>8),turf=z>2040;
 int back=far?272:intro?354+intro*4:292;
 int y=far?93:intro?120+intro*2:102;
 int lift=g->h>38?(g->h-38)/2:0;
 BrookCam c={out,0,y+lift,-back,t,far?176:160,far?2:intro?-11:-1};
 if(intro)blit(out,CR_REACH,192,62,0,0,320,102,0);
 else if(wall){
  blit(out,GL_WALL,64,64,0,0,320,94,0);
  blit(out,GL_HEDGE,160,32,0,-13+lift/2,320,46,0);
 }else{
  blit(out,CR_DUSK,176,60,0,0,320,115,0);
  if(turf||far)blit(out,CR_SHORE,160,48,0,0,320,89,0);
 }
 int horizon=clamp(47+c.pitch+c.y*222/1300,0,165);
 blit(out,z<1910?GL_DIRT:CR_TURF,64,64,0,horizon,320,180-horizon,0);
 if(!intro){
  c.x=g->x;c.z=z-back;
  for(int i=5;i>=0;i--){
   int a=i*210+60,b=a+210;
   const Pixel *tex=c.z+a>=2140?CR_TURF:c.z+a>=1530?GL_RED:GL_DIRT;
   if(wall)tex=GL_DIRT;else if(z>2080)tex=CR_TURF;
   basinPlane(&c,c.z+a,c.z+b,0,0,tex,63,0);
  }
  c.x=0;c.z=-back;
 }else{
  int p=clamp(101-intro/4,71,104);
  ribbon(&c,c.z+75,c.z+222*c.y/(p-47-c.pitch),-840,0,840,0,-840,0,840,0,GL_DIRT,412,t/3,63+t/3,63,0);
 }
 if(!wall&&!intro&&z<2110){
  int d=1660-z;
  ribbon(&c,910,966,-275,0,-51,0,-275,209,-51,209,CR_W(BA_FALLING),65,t,61+t,31,0);
  if(d>c.z+130){
   L3Rig r=glRig(&c,48-g->x,0,d,0,0);
   glBand(&r,0,106,28,21,31,1,GL_BARK,31);
   glBand(&r,92,139,22,25,31,1,GL_EYES,31);
   r.lift=27;l3Arm(&r,1,19,68,6,3,7,GL_BARK);
  }
 }
 if(z>2370){
  int farZ=3080-z;
  if(farZ>c.z+90){
   ribbon(&c,farZ,farZ+400,-g->x-93,0,93-g->x,0,-g->x-93,0,93-g->x,0,CR_PAVER,128,0,134,31,0);
   glBox(&c,-g->x,42,farZ+340,29,CR_PLANK);
  }
 }
 int dz=1434-z,dx=-73-g->x,tx=crViewX(dx,dz,yaw),tz=crViewZ(dx,dz,yaw);
 if(intro){tx=56;tz=52;}
 if(far){tx=-99;tz=20;}
 Glen hero={.t=t,.f=f,.x=0,.z=1200,.walk=g->walking,.stride=g->stride,
 .face=(g->face-yaw)&63,.spin=g->spin*5,.h=g->h,.stage=8};
 if(intro)hero.face=48;
 if(far)hero.face=2;
 int show=z<1810&&tz>c.z+155;
 for(int k=0;k<16;k++){
  if(!g->tracks[k][1])continue;
  int x=g->tracks[k][0]-g->x,zz=g->tracks[k][1]-z;
  int X=crViewX(x,zz,yaw),Z=crViewZ(x,zz,yaw);
  if(Z>c.z+100)l3Shade(&c,X,Z,6);
 }
 if(!intro&&z<2100)for(int j=4;j>=0;j--)for(int k=0;k<5;k++){
  int x=k*196-342-g->x,zz=1590+116*j-z;
  int X=crViewX(x,zz,yaw),Z=crViewZ(x,zz,yaw);
  if(Z>c.z+145&&abs_i(X)>48)brookSprite(&c,X,0,Z,GL_PLANT,28,32,29,k&1);
 }
 if(turf){
  for(int j=0;j<20;j++)brookSprite(&c,(71*j)%691-319-g->x,1,2225+j*38-z,GL_FLOWER,20,20,11,j&1);
  if(z>2170&&z<2690)for(int k=0;k<11;k++){
   int u=t*2+k*135;
   brookSprite(&c,(67*k)%523-183+hiSin(u/4)/3,71+hiSin(u)/6,2510-z+(k*81)%265,CR_WING,48,24,51-abs_i(hiSin(u))/12,k&1);
  }
 }
 c.z+=1200;
 if(show&&tz>=0)glTeacher(&hero,&c,tx,tz+1200);
 if(f<78259)glBox(&c,-18,0,1270,46,CR_PLANK);
 if(f>=78259)glHero(&hero,&c,-1);
 if(show&&tz<0)glTeacher(&hero,&c,tx,tz+1200);
 if(f>=78253&&z<1915)for(int k=0;k<7;k++){
  int x=(k*53+t*4)%440-83,y=25+((k*95)%96)+hiSin(t+15*k)/14;
  if(far&&k>0)break;
  int size=17+(k*13)%26;
  if((t/5+k)&1)blit(out,GL_WINGS,48,32,x,y,size,size*2/3,k&1);
  else blit(out,GL_RAVEN,40,56,x,y,size*2/3,size,k&1);
 }
 crTalk(out,f);
}
// Elliptical sections form a fish body with a separate flapping tail,
// dorsal and ventral fins. Transform each section before projection.
static BrookPoint crP(BrookCam*c,int x,int y,int z,int a,int X,int Y,int Z,int u,int v){
 return bp(c,x+crViewX(X,Z,a),y+Y,z+crViewZ(X,Z,a),u,v);
}
static void crFish(BrookCam*c,int x,int y,int z,int a,int s,int blue){
 if(z<c->z+s*3+12)return;
 int t=c->t,tail=hiSin(3*t)*s/970;
 const Pixel*skin=blue?CR_BACK:CR_FIN;
 #define FP(X,Y,Z,U,V) crP(c,x,y,z,a,(X)*s/24,(Y)*s/24,(Z)*s/24,U,V)
 // Tail joints pivot behind the last body section.
 bquad(c,FP(-19,4,0,63,17),FP(-40,25,tail*24/s,0,0),FP(-40,-20,tail*24/s,0,63),FP(-19,-3,0,63,41),CR_TAIL,63,0);
 bquad(c,FP(-12,10,0,0,34),FP(-20,37,0,0,0),FP(2,27,0,33,1),FP(14,11,0,60,31),skin,63,0);
 bquad(c,FP(-12,-8,0,0,34),FP(-19,-26,0,0,0),FP(1,-21,0,33,1),FP(13,-9,0,60,31),skin,63,1);
 static const signed char sections[][2]={{-25,3},{-16,14},{-2,20},{11,17},{21,10},{25,3}};
 for(int j=0;j<5;j++){
  int i=hiSin(a)>0?4-j:j;
  int X=sections[i][0],D=sections[i][1],Y=sections[i+1][0],E=sections[i+1][1];
  for(int k=0;k<8;k++){
   int l=hiSin(8*k),m=hiSin(8*k+16),n=hiSin(8*k+8),o=hiSin(8*k+24);
   int u=(X+25)*63/50,U=(Y+25)*63/50,v=(256-l)*63/512,V=(256-n)*63/512;
   BrookPoint b=FP(X,l*D/256,m*D/436,u,v),p=FP(Y,l*E/256,m*E/436,U,v);
   BrookPoint q=FP(Y,n*E/256,o*E/436,U,V),r=FP(X,n*D/256,o*D/436,u,V);
   if((p.x-b.x)*(r.y-b.y)-(p.y-b.y)*(r.x-b.x)>0)bquad(c,b,p,q,r,skin,63,k==5);
  }
 }
 if(abs_i(hiSin(a))<106){
  int direction=hiSin(a+16)<0?-1:1;
  int r=s*6/24;
  L3Rig eyes=glRig(c,x+direction*s*16/24,y+s/4,z-s/3,0,0);
  glOval(&eyes,-r,r*2,r,GL_TIP,15);
  eyes.cx+=direction*r/3;eyes.cz-=r;
  glOval(&eyes,-r/2,r,r/2,GL_SHOES,7);
  L3Rig jaw=glRig(c,x+direction*s,y-s/5,z-s/6,0,0);
  glOval(&jaw,-r/3,r,r*2/3,CR_MOUTH,31);
 }
 if(hiSin(a)<-160){
  L3Rig r=glRig(c,x,y,z-s/2,0,0);
  glOval(&r,-s*3/4,s*3/2,s*2/3,(t/4)&1?CR_FISH:CR_MOUTH,31);
 }
 #undef FP
}
// Source side profile projected over two depths of a moving mesh. The fin
// tip rotates around the tail hinge. Each row gives x, upper y and lower y.
static void crLeap(BrookCam*c,int f){
 static const short rows[][3]={
  {80,34,35},{94,44,55},{110,55,81},{117,60,101},
  {112,101,156},{132,91,133},{155,84,114},{168,63,122},{180,42,133},
  {196,37,137},{215,35,135},{232,46,130},{243,63,125},{258,77,114},{272,95,108},
  {164,7,8},{180,12,51},{196,17,50},{215,26,54},{173,123,164},{198,122,153},{230,115,131}};
 static const unsigned char strips[][2]={{0,1},{1,2},{2,3},{4,5},{5,6},{3,6},
 {15,16},{16,17},{17,18},{18,11},{19,20},{20,21},
 {6,7},{7,8},{8,9},{9,10},{10,11},{11,12},{12,13},{13,14}};
 int shift=(f-79366)*49;
 for(unsigned i=0;i<sizeof strips/sizeof *strips;i++){
  BrookPoint q[4];
  for(int j=0;j<4;j++){
   int k=strips[i][j==1||j==2];
   int x=rows[k][0],y=rows[k][j<2?1:2];
   int z=3534-clamp((88-abs_i(x-203))/3,0,23);
   if(x<151)z+=hiSin(f*5)*(151-x)/800;
   q[j]=bp(c,shift+(x-160)*9/10,76+(39-y)*9/10,z,(x-78)*63/200,(y-6)*63/160);
  }
  bquad(c,q[0],q[1],q[2],q[3],CR_LEAP,63,0);
 }
}
static void crFalls(BrookCam*c){
 blit(c->out,CR_WATERWALL,104,32,0,0,320,94,0);
 int z=c->z+1300;
 ribbon(c,z,z+170,-353,0,321,0,-353,539,321,539,CR_W(BA_FALLING),127,c->t,125+c->t,31,0);
}
static void crBubble(BrookCam*c,int x,int y,int z,int size);
static void crPier(Crossing*g,Pixel*out){
 int f=g->f,t=g->t;
 BrookCam c={out,g->x,161,g->z-341,t,160,-8};
 int theft=f>=CR_PIER&&f<CR_RELEASE;
 if(theft&&f>=79398){
  blit(out,CR_SWELL,64,64,0,0,320,180,0);
  for(int k=0;k<4;k++)brookSprite(&c,c.x+102+k*34,12,c.z+412+k*34,CR_W(BA_CORAL),64,32,35,k&1);
  c.pitch=40;
  crFish(&c,4,144+hiSin(t)/58,c.z+217,-16,30,0);
  blit(out,(t/4)&1?CR_CLOSE:CR_OPEN,40,56,140,75+hiSin(t)/58,40,56,0);
  crTalk(out,f);return;
 }
 if(theft){c.x=0;c.z=3312;c.y=76;c.pitch=-8;}
 if(g->wet){
  int age=clamp(f-CR_WET,0,40);
  c.pitch=-62;c.y=183;c.z+=24;
  blit(out,CR_SEA,64,64,0,0,320,180,0);
  if(age<16){
   int edge=g->x>0?75-age*5:245+age*5;
   int left=g->x>0?edge-180:edge,right=left+180;
   bquad(&c,(BrookPoint){left,0,0,0},(BrookPoint){right,0,63,0},(BrookPoint){right+39,180,63,63},(BrookPoint){left+39,180,0,63},CR_PAVER,31,0);
  }
  for(int j=0;j<5;j++){
   int px=30+j*59,py=57+hiSin(j*21)/10-age;
   blit(out,CR_W(BA_CORAL),64,32,px,py,11,21,0);
  }
  L3Rig a=glRig(&c,g->x,-12-g->depth,g->z,0,0);
  glOval(&a,0,21,15,GL_FACE,63);
  for(int k=0;k<14;k++){
   int q=(g->t+k*7)%29;
   int x=g->x+hiSin(k*11)*q/130,y=-24-g->depth+q*2;
   if(age<15)brookSprite(&c,x,y,g->z,CR_W(BA_SPRAY),64,24,17+q/2,k&1);
   crBubble(&c,x,y,g->z,7+q/2);
  }
  return;
 }
 crFalls(&c);
 blit(out,CR_SWELL,64,64,0,64,320,116,0);
 basinPlane(&c,c.z+69,c.z+1350,-28,-28,CR_SWELL,63,t/4);
 for(int j=0;j<3;j++){
  int z=3587+j*143;
  brookSprite(&c,-277,-23,z,CR_W(BA_RAFT),52,20,110,0);
 }
 for(int z=3700;z>2400;z-=100){
  int near=z-100;
  if(z<c.z+100)break;
  if(near<c.z+80)near=c.z+80;
  int w=z>3490?161:104;
  for(int s=-1;s<=1;s+=2){
   ribbon(&c,near,z,w*s,-33,w*s,0,w*s,-33,w*s,0,CR_BRICK,54,0,30,31,1);
   ribbon(&c,near,z,(w-10)*s,0,w*s,0,(w-10)*s,0,w*s,0,GL_GREEN,26,0,47,63,1);
  }
  ribbon(&c,near,z,10-w,0,w-10,0,10-w,0,w-10,0,CR_PAVER,100,0,31,31,0);
 }
 if(!g->stolen){
  int h=theft?clamp((79360-f)*3,0,27):47+hiSin(t)/25;
  glBox(&c,0,h,3500,33,CR_PLANK);
  brookSprite(&c,17,64+h,3464,GL_SPARK,24,24,17,0);
 }
 if(theft){
  if(f>=79361&&f<=79371)crLeap(&c,f);
  if(f>79366&&f<79387)for(int k=0;k<5;k++)
   brookSprite(&c,15*(f-79367)+hiSin(t+k*9)/5,57+hiSin(t+4*k)/9,3522,GL_SPARK,24,24,13,0);
 }else{
  Glen h={.x=g->x,.z=g->z,.t=t,.h=g->h,.stride=g->stride,.face=g->face,.walk=g->walking,.spin=5*g->spin};
  glHero(&h,&c,-1);
 }
}
static void crBubble(BrookCam*c,int x,int y,int z,int size){
 int d=z-c->z;if(d<80)return;
 BrookPoint p=bp(c,x,y,z,0,0);
 int w=size*222/d;
 if(!w)return;
 int du=131072/w;
 for(int j=0;j<w;j++){
  int yy=p.y+j-w/2;
  if((unsigned)yy>=180)continue;
  const Pixel *src=CR_W(BA_BUBBLE)+32*(j*32/w);
  Pixel *dst=c->out+320*yy;
  Pixel ref[100];
  if(w>96)return;
  for(int i=-2;i<w+2;i++)ref[i+2]=dst[clamp(p.x-w/2+i,0,319)];
  for(int i=0,u=0;i<w;i++,u+=du){
   int xx=p.x+i-w/2;
   if(xx<2||xx>=318)continue;
   Pixel q=src[u>>12];if(!q)continue;
   Pixel r=ref[i+2+(i<w/2?-2:2)];
   Pixel l=((q>>1)&0x7bde)+((r>>1)&0x7bde)+1;
   dst[xx]=q>=0xd800?q:((l>>1)&0x7bde)+((r>>1)&0x7bde)+1;
  }
 }
}
static void crSwimmer(BrookCam*c,Crossing*g){
 int x=g->x,z=g->z,y=-g->depth,t=g->t;
 int yaw=g->f>=80560?13:g->face,cs=hiSin(yaw+16),sn=hiSin(yaw);
 int fin=hiSin(t*3)/42;
 L3Rig tail=glRig(c,x+sn*31/256,y+6,z+cs*31/256,yaw,-11);
 glBand(&tail,-13,13,4,14,15,0,CR_HELM,15);
 glBand(&tail,13,32,14,15,15,0,CR_HELM,15);
 glBand(&tail,32,48,15,1,15,0,CR_TAILTIP,15);
 L3Rig trunk=glRig(c,x,y,z,yaw,14);
 glOval(&trunk,-13,30,12,GL_BIB,15);
 for(int k=-1;k<=1;k+=2){
  L3Rig arm=glRig(c,x+k*cs*11/256,y-4,z-k*sn*11/256,yaw,13+k*fin);
  glBand(&arm,-14,5,4,3,15,0,CR_HELM,15);
  glOval(&arm,-15,6,4,GL_TIP,15);
  L3Rig boot=glRig(c,x+(k*cs*7+sn*21)/256,y+k*fin,z+(cs*21-k*sn*7)/256,yaw,9);
  glBand(&boot,-6,9,5,4,7,0,GL_SHOES,7);
 }
 int hx=x-sn*17/256,hz=z-cs*17/256;
 L3Rig face=glRig(c,hx,y+5,hz,yaw,0);
 glOval(&face,-12,25,14,cs>=0?GL_FACE:CR_BACK,63);
 for(int k=-1;k<=1;k+=2){
  L3Rig ear=glRig(c,hx+k*10,y+16,hz,0,0);glBand(&ear,0,7,5,1,30,0,CR_BACK,63);
 }
}
static void crDeep(Crossing*g,Pixel*out){
 int f=g->f,t=g->t,x=g->x,z=g->z,d=g->depth;
 int tilt=clamp(109-d,-38,55)+hiSin(t/4)/21;
 if(f<79636)tilt=-25;
 int back=219+hiSin(t/4)/10;
 BrookCam c={out,x+hiSin(t/5)/6,clamp(-d+15,-184,-9),z-back,t,158,54+tilt/2};
 blit(out,CR_DEEP,64,32,0,0,320,180,0);
 for(int k=4;k>=0;k--){
  int near=c.z+47+k*175,far=near+175;
  basinPlane(&c,near,far,-216,-216,CR_CAUSTIC,63,0);
  basinPlane(&c,near,far,0,0,CR_W(BA_SKY),31,-t/4);
  if(k>=0){
   ribbon(&c,near,far,-478,-216,-507,0,-478,-216,-507,0,CR_W(BA_REEF),64,near/3,far/3,63,0);
   ribbon(&c,near,far,478,-216,507,0,478,-216,507,0,CR_W(BA_REEF),64,near/3,far/3,63,0);
  }
 }
 if(z>3930){
  int w=c.z+670;
  ribbon(&c,w,w+12,-355,-206,-82,-206,-355,10,-82,10,CR_W(BA_FALLING),94,t,t+79,31,0);
 }
 int p=clamp(c.z+75,3628,3888);
 if(p<3888){
  for(int s=-1;s<=1;s+=2){
   int a=79*s;
   ribbon(&c,p,3888,a,-219,a,0,a,-219,a,0,CR_BRICK,64,p/3,3888/3,31,1);
   facade(&c,3888,a-17,a+17,-219,-219,219,CR_BRICK,31);
  }
  ribbon(&c,p,3888,-104,-24,104,-24,-104,-24,104,-24,CR_BRICK,64,0,63,31,1);
 }
 for(int j=0;j<20;j++){
  int X=j<10?-186:298,Z=(j<10?3340:3700)+j%10*20;
  if(Z>c.z+105){
   int h=62+hiSin(j*13)/9;
   L3Rig r=glRig(&c,X,-215,Z,3,0);
   glBand(&r,0,h,12,12,31,0,CR_W(BA_CORAL),31);
   glBand(&r,h,h+5,12,2,31,0,CR_W(BA_CORAL),31);
  }
 }
 for(int k=0;k<16;k++){
  int X=hiSin(t/2+k*43)*4/5+118,Z=3275+k*85;
  int Y=-80-((k*43)%96)+hiSin(t+5*k)/13;
  if(Z<c.z+175||Z>c.z+810||abs_i(Z-z)<80)continue;
  if(k&1)brookSprite(&c,X,Y,Z,CR_W(BA_STRIPE),60,48,42,hiSin(t/2+k*43+16)<0);
  else brookSprite(&c,X,Y,Z,CR_W(BA_GOLD),56,40,35,hiSin(t/2+k*43+16)>0);
 }
 int fishX=x+hiSin(t/3)*2/5,fishZ=z+80+hiSin(t/4)/2;
 int fishY=clamp(-d+33+hiSin(t/2)/6,-183,-28);
 int a=hiSin(t/3+16)>0?4:28;
 if(f>=80587){fishX=x-142;fishY=-81;fishZ=z-22;a=-16;}
 if(f>=80560){
  int q=clamp(f-80560,0,56);
  int front=c.z+125;
  ribbon(&c,front,front+226,-242,-186,292,-186,-242,-186,292,-186,CR_BRICK,128,0,58,31,1);
  facade(&c,front+226,-244,285,-186,-186,182,CR_BRICK,31);
  c.pitch=32+q/5;c.x=x-32;
 }
 
 if(fishZ>=z)crFish(&c,fishX,fishY,fishZ,a,32,1);
 crSwimmer(&c,g);
 if(fishZ<z)crFish(&c,fishX,fishY,fishZ,a,32,1);
 for(int k=0;k<8;k++){
  int age=(t+11*k)%71;
  int Y=-d+age*2;
  if(Y<0)crBubble(&c,x+hiSin(t/2+k*34)/12,Y,z-30,7+age/4);
 }
 crTalk(out,f);
}
static void crDraw(Crossing*g,Pixel*out){
 int f=g->f;
 if(f<CR_IN)crPage(out,f);
 else if(g->z<2740)crField(g,out);
 else if(g->stage<7)crPier(g,out);
 else crDeep(g,out);
}
static int crNext(int f){
 static const int cue[]={77802,77832,77932,78094,78111,78122,78128,78136,78145,78160,
 78169,78189,78208,78213,78216,78237,78258,78317,78432,78471,78534,78612,78782,78826,
 79008,79166,79213,79298,79331,79353,79360,79364,79366,79370,79375,79398,79401,79444,79481,
 79532,79559,79594,79600,79684,79748,79844,80010,80040,80175,80261,80349,80488,80587,80633};
 if(f>=77529&&f<77573)return clamp(f+2,77529,77573);
 if(f==77677||f==77691||f==77693||f==77765)return f+2;
 if(f<77693){
  int i=f+1;
  while(i<77693&&crRepeat[i-CR_FIRST]==crRepeat[f-CR_FIRST])i++;
  return i;
 }
 if(f<CR_BOOK){
  int i=f+1;
  while(i<CR_BOOK&&crRepeat[i-CR_FIRST]==crRepeat[f-CR_FIRST])i++;
  return i;
 }
 if(f>=CR_LAST)return CR_LAST+1;
 int i=1;while(cue[i]<=f)i++;
 int gap=cue[i]-f;
 int period=f<78094?36:f<CR_IN?2:f<79398?4:f<79481?3:f<79600?4:5;
 int n=gap/period;return n>1?f+gap/n:f+gap;
}
