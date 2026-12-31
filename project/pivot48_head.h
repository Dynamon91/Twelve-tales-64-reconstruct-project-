#include "pivot48_eye.h"
// Angles are in 64ths of a turn. The head leads the shoulders at touchdown.
static int landingAngle(int f,int head){
 static const signed char angles[][2]={{-14,-19},{-9,-18},{5,2},{10,12},{12,14},{16,21},{17,20},{16,17},{15,15},{16,18},{17,20},{18,21},{19,22},
   {23,26},{-21,-21},{-16,-17},{-15,-16},{-15,-17},{-18,-20},{-16,-19},{-17,-20},{-18,-19}};
 int i=f<93498?(f-93490)/4:2+(f-93498)/3;
 return angles[i][head];
}
static BrookPoint faceVertex(BrookCam*c,int x,int y,int z,int sn,int cs,int dx,int dz,int u,int v){
 return bp(c,x+(dx*cs+dz*sn)/256,y,z+(dx*sn-dz*cs)/256,u,v);
}
// Sweep a rounded patch across six latitudes. The center follows the yaw
// of the skull. The texture light stays on the upper part of each lobe.
static void faceLobe(BrookCam*c,int x,int y,int z,int w,int h,int d,const Pixel*tex,int mask){
 static const signed char height[]={-16,-11,-5,4,11,16},rad[]={6,13,16,16,13,7};
 BrookPoint ring[2][5];
 for(int j=0;j<6;j++){
  BrookPoint*a=ring[j&1],*b=ring[(j+1)&1];
  for(int m=0;m<=4;m++){
   int u=hiSin(m*8-16),v=hiSin(m*8);
   a[m]=bp(c,x+(u*w*rad[j])/4096,y+h*height[j]/16,z-(v*d*rad[j])/4096,
           31+(u*rad[j]*30)/4096,(16-height[j])*mask/32);
  }
  if(j)for(int m=0;m<4;m++)bquad(c,b[m],b[m+1],a[m+1],a[m],tex,mask,0);
 }
}
static void landingHead(BrookCam*c,int x,int y,int z,int angle){
 int sn=hiSin(angle),cs=hiSin(angle+16);
 for(int k=-1;k<=1;k+=2){
  int ex=x+(k*11*cs-5*sn)/256,ez=z+(k*11*sn+5*cs)/256;
  faceLobe(c,ex,y+21,ez,5,5,4,loftAuburn,15);
  if(cs>0)faceLobe(c,ex,y+23,ez-2,2,1,2,loftCream,15);
 }
 faceLobe(c,x,y+12,z,15,12,14,loftAuburn,15);
 if(cs< -140)return;
 for(int k=-1;k<=1;k+=2){
  if(k*sn>180)continue;
  int cx=x+(k*9*cs+7*sn)/256,cz=z+(k*9*sn-7*cs)/256;
  faceLobe(c,cx,y+6,cz,6+abs_i(sn)*3/256,5,6,loftCream,15);
  if(cs<25)continue;
  int outer=k*10,inner=k*3;
  bquad(c,faceVertex(c,x,y+8,z,sn,cs,outer,10,1,18),
          faceVertex(c,x,y+8,z,sn,cs,inner,15,14,18),
          faceVertex(c,x,y+16,z,sn,cs,inner,13,14,1),
          faceVertex(c,x,y+16,z,sn,cs,outer,9,1,1),turnEye,31,0);
 }
 if(cs>=0){
  int jaw=x+14*sn/256;
  faceLobe(c,jaw,y+4,z-14*cs/256,6+cs*3/256,5,5,loftCream,15);
  int lip=x+16*sn/256;
  faceLobe(c,lip,y+1,z-18*cs/256,2,1,1,loftBlack,3);
  faceLobe(c,x+19*sn/256,y+6,z-19*cs/256,3,2,3,loftBlack,3);
 }
}
