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
#ifdef LANDING_FIT
static signed char landingOffsets[13][14];
#else
#include "landing49_track.h"
#endif
static const LoftLanding loftLandings[]={
 {196,122,105,-23,18, {21,-9,45,19,65,27}, {-2,-13,0},{-19,-16,-4},-4,2,0}, // 93490
 {191,121,108,-17,16, {20,19,43,33,66,54}, {-11,-14,1},{-1,-24,2},8,-5,0}, // 93494
 {189,108,113,13,21, {-39,19,-3,49,35,57}, {12,-16,0},{5,-21,-3},-2,-7,1}, // 93498
 {186,111,113,8,26, {-33,11,-52,39,-6,57}, {8,-12,1},{6,-20,0},6,-6,1}, // 93501
 {181,112,112,19,26, {-24,8,-54,20,-42,60}, {14,-10,11},{-17,-9,-14},18,4,1}, // 93504
 {177,115,109,17,23, {-22,18,-48,19,-68,58}, {13,-9,4},{-3,-19,-4},22,6,1}, // 93507
 {178,94,105,19,27, {-23,10,-49,7,-80,13}, {-22,-7,-13},{14,-10,11},-7,-3,0}, // 93510
 {162,46,109,21,25, {-26,6,-55,-16,-82,-36}, {-5,-20,-12},{-11,-18,-12},9,5,1}, // 93513
 {161,37,109,18,28, {-23,1,-57,-24,-82,-40}, {-2,-19,-11},{-9,-22,-11},15,10,1}, // 93516
 {156,50,97,11,26, {-24,6,-54,-16,-81,-32}, {9,-19,-3},{2,-23,-5},11,15,1}, // 93519
 {154,57,90,6,21, {-20,-4,-59,-6,-93,-3}, {6,-16,4},{12,-13,3},18,13,1}, // 93522
 {153,85,86,8,12, {-22,3,-54,27,-85,29}, {3,-12,2},{10,-10,4},17,13,1}, // 93525
 {146,107,74,8,13, {-27,3,-57,34,-81,38}, {4,-11,2},{11,-9,4},18,14,1} // 93528
};
static int loftPhase(int f){return f<93498?(f-93490)/4:2+(f-93498)/3;}
static int loftCurve(const signed char*p,int t){
 int u=8-t;
 return (3*u*u*t*p[0]+3*u*t*t*p[2]+t*t*t*p[4])/512;
}
// Sweep the tail about the tangent, with the body end in front of the tip.
// Normals are estimated by centered differences at each of the nine rings.
static void loftCurl(BrookCam*c,const LoftLanding*k){
 static const int radius[]={4,8,11,14,16,16,14,10,2};
 int x[9],y[9];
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
   int q=hiSin(m*8-16)*radius[j]/256;
   int z=1406+j*2-hiSin(m*8)*radius[j]/256;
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
 const signed char*o=landingOffsets[i];
 LoftLanding pose=loftLandings[i];
 pose.aim+=o[9];pose.row+=o[10];pose.size+=o[11];
 pose.path[4]+=o[12];pose.path[5]+=o[13];
 const LoftLanding*k=&pose;
 c->aim=k->aim;c->pitch=k->row-47;c->y=0;c->z=1400-222*60/k->size;
 int dir=f<93498?-1:1;
 int x=k->headX,y=k->headY,sx=x*2/3,sy=y*2/3;
 if(f>=93494&&f<93510){
  BrookCam shadow=*c;
  shadow.y=-k->near.y+abs_i(hiSin(k->near.pitch))*10/256;
  l3Shade(&shadow,k->near.x,1393,15);
 }
 loftCurl(c,k);
 loftLeg(c,k->rear,1,dir);
 loftLink(c,sx,sy,sx+dir*11,sy-7,1409,4,3,coatHead,1);
 L3Rig hand=glRig(c,sx+dir*11,sy-10,1409,0,0);
 glOval(&hand,0,7,5,loftGlove,7);
 L3Rig hips=glRig(c,0,-8,1400,landingAngle(f,0),0);
 glOval(&hips,0,17,11,coatHead,15);
 loftLeg(c,k->near,-1,dir);
 loftLink(c,0,1,sx,sy,1400,9,8,GL_BIB,1);
 if(f>=93498&&f<93522){
  // The yellow patch turns away with the shoulder as the body rolls.
  int w=f<93504?4:8;
  bquad(c,bp(c,-7,4,1389,0,3),bp(c,-7+w,4,1388,62,3),
        bp(c,sx-6+w,sy+3,1388,62,0),bp(c,sx-7,sy+3,1389,0,0),loftGold,3,0);
 }
 loftLink(c,sx,sy,x,y,1400,9,7,coatHead,0);
 loftLink(c,sx-3,sy,k->handX,k->handY,1389,5,4,coatHead,0);
 hand=glRig(c,k->handX,k->handY-4,1386,0,0);
 glOval(&hand,0,9,6,loftGlove,7);
 landingHead(c,x,y-12,1396,landingAngle(f,1));
}
