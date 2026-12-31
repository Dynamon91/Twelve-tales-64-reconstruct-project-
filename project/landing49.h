// Local coordinates are relative to the hip, with positive y up. The hip
// projection, scale and limb positions are estimates from the primary shot.
// Foot keys locate the sole center. Pitch uses the renderer's 64-unit turn.
typedef struct {signed char x,y,pitch;} LoftFoot;
typedef struct {
 short aim,row,size;
 signed char headX,headY;
 signed char path[6];  // Two Bezier handles and an endpoint
 LoftFoot rear,near;
 signed char handX,handY;
 unsigned char lightTip;
} LoftLanding;
// A recorded pose has a base rig and bounded joint and camera corrections.
// Keep the original table accessible to the offline fitters only.
#if defined(LANDING_FIT)
static signed char landingOffsets[22][16];
static const signed char straight[12]={0};
#elif defined(MOTION_FIT)
#include "landing49_track.h"
static signed char motionKeys[68][29];
#else
#include "motion51_track.h"
#endif
static const LoftLanding loftLandings[]={
 {196,122,105,-23,18, {21,-9,45,19,65,27}, {-2,-13,0},{-19,-16,-4},-4,2,0}, // 93490
 {191,121,108,-13,15, {20,19,43,33,66,54}, {-11,-14,1},{-1,-24,2},8,-5,0}, // 93494
 {189,108,113,11,17, {-39,19,-3,49,35,57}, {12,-16,0},{5,-21,-3},-2,-7,1}, // 93498
 {186,111,113,12,23, {-33,11,-52,39,-6,57}, {8,-12,1},{6,-20,0},6,-6,1}, // 93501
 {181,112,112,21,24, {-24,8,-54,20,-42,60}, {14,-10,11},{-17,-9,-14},18,4,1}, // 93504
 {177,115,109,17,21, {-22,18,-48,19,-68,58}, {13,-9,4},{-3,-19,-4},22,6,1}, // 93507
 {178,94,105,19,27, {-23,10,-49,7,-80,13}, {-22,-7,-13},{14,-10,11},-7,-3,0}, // 93510
 {162,46,109,21,25, {-26,6,-55,-16,-82,-36}, {-5,-20,-12},{-11,-18,-12},9,5,1}, // 93513
 {161,37,109,18,28, {-23,1,-57,-24,-82,-40}, {-2,-19,-11},{-9,-22,-11},15,10,1}, // 93516
 {156,50,97,11,26, {-24,6,-54,-16,-81,-32}, {9,-19,-3},{2,-23,-5},11,15,1}, // 93519
 {154,57,90,6,21, {-20,-4,-59,-6,-93,-3}, {6,-16,4},{12,-13,3},18,13,1}, // 93522
 {153,85,86,8,12, {-22,3,-54,27,-85,29}, {3,-12,2},{10,-10,4},17,13,1}, // 93525
 {146,107,74,8,13, {-27,3,-57,34,-81,38}, {4,-11,2},{11,-9,4},18,14,1}, // 93528
 {146,137,62,  1,16, {-8,12,-36,43,-37,74}, {-8,-13,-5},{17,-10,11},17,11,1}, // 93531
 {140,125,57,-19,20, {12,22,  1,47,-18,85}, {-7,-14, 1},{ 7,-16, 5},-16,6,1}, // 93534
 {139,119,55,-16,22, {17,13, 30,39, 43,69}, {11,-13, 5},{-9,-14,-8},-23,9,1}, // 93537
 {140,119,55,-13,24, {19, 5, 47,31, 63,55}, {-12,-12,-8},{15,-10,12},-19,4,1}, // 93540
 {154,125,57,-14,20, {19,-2, 53,12, 86,34}, {-11,-14,-3},{17,-11,11},-17,7,1}, // 93543
 {156,126,56,-17,20, {20, 2, 60, 2, 95,19}, {-14,-10,-9},{-1,-14, 3},-23,4,1}, // 93546
 {161,121,55,-14,22, {25, 4, 58, 9, 91,39}, {-14,-9,-11},{11,-13,10},-17,1,1}, // 93549
 {166,122,56,-14,20, {25,15, 56,19, 80,58}, {-5,-14, 2},{14,-10,12},-19,4,1}, // 93552
 {168,121,56,-15,21, {15,14, 53,39, 70,70}, {10,-13, 6},{-9,-13,-9},-20,8,1} // 93555
};
static int loftPhase(int f){
#ifdef LANDING_FIT
 return f<93498?(f-93490)/4:2+(f-93498)/3;
#else
 return motionKeys[f-93490][28];
#endif
}
static const signed char*loftOffsets(int f){
#ifdef LANDING_FIT
 return landingOffsets[loftPhase(f)];
#else
 return motionKeys[f-93490];
#endif
}
static int loftCurve(const signed char*p,int t){
 int u=8-t;
 return (3*u*u*t*p[0]+3*u*t*t*p[2]+t*t*t*p[4])/512;
}
// Sweep the tail about the tangent, with the body end in front of the tip.
// Normals are estimated by centered differences at each of the nine rings.
static void loftCurl(BrookCam*c,const LoftLanding*k){
 static const int radius[]={4,8,11,14,16,16,14,10,2};
 int x[9],y[9];
 int far=k->size<85;
 for(int j=0;j<=8;j++){
  x[j]=loftCurve(k->path,j); y[j]=loftCurve(k->path+1,j);
 }
 BrookPoint ring[2][5];
 for(int j=8;j>=0;j--){
  int i=j==0?0:j-1,h=j==8?8:j+1;
  int dx=x[h]-x[i],dy=y[h]-y[i],ax=abs_i(dx),ay=abs_i(dy);
  int d=(ax>ay?ax+3*ay/8:ay+3*ax/8);
  if(!d)d=1;
  BrookPoint *a=ring[j&1],*b=ring[(j+1)&1];
  for(int m=0;m<=4;m++){
   int r=far?(j==8?8:radius[j]+(j>2?2:0)):radius[j];
   int q=hiSin(m*8-16)*r/256;
   int z=1406+j*2-hiSin(m*8)*r/256;
   int u=k->lightTip?(j==8?63:8*j):4*j;
   int v=15+hiSin(m*8-16)*(k->path[0]>0?15:-15)/256;
   a[m]=bp(c,x[j]+q*dy/d,y[j]-q*dx/d,z,u,v);
  }
  if(j<8)for(int m=0;m<4;m++)bquad(c,a[m],a[m+1],b[m+1],b[m],coatTail,31,0);
 }
}
// Eight-sided, tapered links. Each end lies on a section normal to the bone.
static void loftLink(BrookCam*c,int x,int y,int X,int Y,int z,int r,int R,const Pixel*tex,int shade){
 int dx=X-x,dy=Y-y,ax=abs_i(dx),ay=abs_i(dy);
 int d=ax>ay?ax+ay*3/8:ay+ax*3/8;
 if(!d)return;
 BrookPoint a[5],b[5];
 for(int m=0;m<=4;m++){
  int s=hiSin(m*8-16),h=hiSin(m*8),u=(s+256)*63/512;
  a[m]=bp(c,x+s*r*dy/(256*d),y-s*r*dx/(256*d),z-h*r/256,u,14);
  b[m]=bp(c,X+s*R*dy/(256*d),Y-s*R*dx/(256*d),z-h*R/256,u,1);
 }
 for(int m=0;m<4;m++)bquad(c,a[m],a[m+1],b[m+1],b[m],tex,15,m==0||shade);
}
static void loftShoe(BrookCam*c,LoftFoot foot,int z,int dark){
 // The sole is pitched about its contact point, independently of the shin.
 int sn=hiSin(foot.pitch),cs=hiSin(foot.pitch+16);
 static const int rx[]={10,10,8,5},rz[]={5,6,6,3},ht[]={0,2,6,8};
 BrookPoint ring[2][9];
 for(int j=0;j<4;j++){
  BrookPoint*a=ring[j&1],*b=ring[(j+1)&1];
  for(int m=0;m<=8;m++){
   int dx=hiSin(m*8-16)*rx[j]/256;
   int x=foot.x+(dx*cs-ht[j]*sn)/256,y=foot.y+(dx*sn+ht[j]*cs)/256;
   a[m]=bp(c,x,y,z-hiSin(m*8)*rz[j]/256,12+m*5,j==0?4:j==1?7:3);
  }
  if(j)for(int m=0;m<8;m++){
   if((a[m].x-b[m].x)*(b[m+1].y-b[m].y)-(a[m].y-b[m].y)*(b[m+1].x-b[m].x)>0)
    bquad(c,b[m],b[m+1],a[m+1],a[m],j==1?loftGlove:loftBlack,j==1?7:3,dark||m==0);
  }
 }
}
static void loftLeg(BrookCam*c,LoftFoot foot,int side,int dir){
 int z=1400+side*7;
 int ax=foot.x-hiSin(foot.pitch)*6/256,ay=foot.y+hiSin(foot.pitch+16)*6/256;
 int kx=ax/2+dir*4,ky=ay/2+1;
 loftLink(c,side*3,0,kx,ky,z,6,5,coatHead,side>0);
 loftLink(c,kx,ky,ax,ay,z,5,4,coatHead,side>0);
 loftShoe(c,foot,z,side>0);
}
static void loftLanding(BrookCam*c,int f){
 int i=loftPhase(f);
 const signed char*o=loftOffsets(f);
#ifdef LANDING_FIT
 const signed char*d=straight;
#else
 const signed char*d=o+16;
#endif
 LoftLanding pose=loftLandings[i];
 pose.aim+=o[9];pose.row+=o[10];pose.size+=o[11];
 pose.path[4]+=o[12];pose.path[5]+=o[13];
 pose.path[0]+=d[1];pose.path[1]+=d[2];
 pose.path[2]+=d[3];pose.path[3]+=d[4];
 pose.handX+=d[5];pose.handY+=d[6];
 pose.near.x+=d[7];pose.near.y+=d[8];pose.near.pitch+=d[9];
 pose.rear.x+=d[10];pose.rear.y+=d[11];
 const LoftLanding*k=&pose;
 c->aim=k->aim;c->pitch=k->row-47;c->y=0;c->z=1400-222*60/k->size;
 int dir=i<2||i>=14?-1:1;
 int x=k->headX+o[14],y=k->headY+o[15],sx=x*2/3,sy=y*2/3;
 if((i>=1&&i<6)||i>=13){
  BrookCam shadow=*c;
  shadow.y=-k->near.y+abs_i(hiSin(k->near.pitch))*10/256;
  l3Shade(&shadow,k->near.x,1393,15);
 }
 loftCurl(c,k);
 loftLeg(c,k->rear,1,dir);
 loftLink(c,sx,sy,sx+dir*11,sy-7,1409,4,3,coatHead,1);
 L3Rig hand=glRig(c,sx+dir*11,sy-10,1409,0,0);
 glOval(&hand,0,7,5,loftGlove,7);
 L3Rig hips=glRig(c,0,-8,1400,landingAngle(i,0),0);
 glOval(&hips,0,17,11,coatHead,15);
 loftLeg(c,k->near,-1,dir);
 loftLink(c,0,1,sx,sy,1400,10,9,GL_BIB,1);
 if((i>=2&&i<10)||i>=13){
  // The yellow patch turns away with the shoulder as the body rolls.
  int w=i<4?4:8;
  int a=dir<0?7-w:-7;
  bquad(c,bp(c,a,4,1389,0,3),bp(c,a+w,4,1388,62,3),
        bp(c,sx+a+dir+w,sy+3,1388,62,0),bp(c,sx+a,sy+3,1389,0,0),loftGold,3,0);
 }
 loftLink(c,sx,sy,x,y,1400,9,7,coatHead,0);
 loftLink(c,sx-3,sy,k->handX,k->handY,1389,5,4,coatHead,0);
 hand=glRig(c,k->handX,k->handY-4,1386,0,0);
 glOval(&hand,0,9,6,loftGlove,7);
 landingHead(c,x,y-12,1396,landingAngle(i,1)+d[0]);
}
