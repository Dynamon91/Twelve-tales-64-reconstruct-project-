#include "pivot48_eye.h"
// Angles are in 64ths of a turn. The head leads the shoulders at touchdown.
static int landingAngle(int f,int head){
 static const signed char angles[][2]={{-14,-19},{-8,-10},{5,3},{10,12},{12,14},{16,21},{17,20},{16,17},{15,15},{16,18},{17,20},{18,21},{19,22}};
 int i=f<93498?(f-93490)/4:2+(f-93498)/3;
 return angles[i][head];
}
static BrookPoint faceVertex(BrookCam*c,int x,int y,int z,int sn,int cs,int dx,int dz,int u,int v){
 return bp(c,x+(dx*cs+dz*sn)/256,y,z+(dx*sn-dz*cs)/256,u,v);
}
static void landingHead(BrookCam*c,int x,int y,int z,int angle){
 int sn=hiSin(angle),cs=hiSin(angle+16);
 L3Rig skull=glRig(c,x,y,z,angle,0);
 glBand(&skull,0,6,8,15,15,11,coatHead,15);
 glBand(&skull,6,17,15,15,11,5,coatHead,15);
 glBand(&skull,17,24,15,8,5,0,coatHead,15);
 for(int k=-1;k<=1;k+=2){
  L3Rig ear=glRig(c,x+(k*11*cs-4*sn)/256,y+18,z+(k*11*sn+4*cs)/256,angle,0);
  glBand(&ear,0,6,5,3,12,1,coatHead,15);
 }
 for(int k=-1;k<=1;k+=2){
  if(k*sn>180)continue;
  L3Rig cheek=glRig(c,x+(k*8*cs+9*sn)/256,y+1,z+(k*8*sn-9*cs)/256,angle,0);
  glOval(&cheek,-1,11,8,GL_TIP,15);
  if(cs<20)continue;
  int outer=k*11,inner=k*3;
  bquad(c,faceVertex(c,x,y+8,z,sn,cs,outer,10,1,18),
          faceVertex(c,x,y+8,z,sn,cs,inner,16,14,18),
          faceVertex(c,x,y+17,z,sn,cs,inner,13,14,1),
          faceVertex(c,x,y+17,z,sn,cs,outer,9,1,1),turnEye,31,0);
 }
 if(cs>=0){
  L3Rig jaw=glRig(c,x+13*sn/256,y,z-14*cs/256,angle,0);
  glOval(&jaw,-2,10,9,GL_TIP,15);
  if(cs>200){
   L3Rig smile=glRig(c,x+17*sn/256,y+1,z-17*cs/256,angle,0);
   glBand(&smile,0,2,2,4,6,4,loftBlack,3);
  }
  L3Rig nose=glRig(c,x+19*sn/256,y+6,z-19*cs/256,angle,0);
  glBand(&nose,-2,1,2,4,6,4,loftBlack,3);
  glBand(&nose,1,4,4,1,4,2,loftBlack,3);
 }
}
