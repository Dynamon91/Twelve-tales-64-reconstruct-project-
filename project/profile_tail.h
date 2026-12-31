#include "coat.h"
// Sweep eight-sided rings around a bent centreline in the profile plane.
static void profileTail(BrookCam*c,int x,int y,int z,int direction,int angle,int depth,int hiddenTip){
 static const int length[]={0,13,31,45,56,65},width[]={4,9,14,15,11,1};
 int s=hiSin(angle)*direction,h=hiSin(angle+16);
 BrookPoint a[9],b[9];
 for(int j=0;j<6;j++){
  int r=width[j],l=length[j]*(32-depth)/32,u=x+(l*s)/256+direction*6;
  int cy=y+18+(l*h)/256+(j*(5-j))/2;
  for(int m=0;m<=8;m++){
   int q=hiSin(m*8-16)*r/256;
   b[m]=bp(c,u+q*h/256,cy-q*s/256,z+length[j]*depth/32-hiSin(m*8)*r/256,length[j]*(hiddenTip?32:63)/65,15+direction*hiSin(m*8-16)*15/256);
  }
  if(j)for(int m=0;m<8;m++){
   if((b[m].y-a[m].y)*(a[m+1].x-a[m].x)-(b[m].x-a[m].x)*(a[m+1].y-a[m].y)<0)
    bquad(c,a[m],a[m+1],b[m+1],b[m],coatTail,31,0);
  }
  for(int m=0;m<=8;m++)a[m]=b[m];
 }
}
