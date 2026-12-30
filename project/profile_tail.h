// Sweep eight-sided rings around a bent centreline in the profile plane.
static void profileTail(BrookCam*c,int x,int y,int z,int direction,int angle){
 static const int length[]={0,14,34,48,57,65},width[]={4,9,15,14,9,1};
 int s=hiSin(angle)*direction,h=hiSin(angle+16);
 BrookPoint a[9],b[9];
 for(int j=0;j<6;j++){
  int r=width[j],l=length[j],u=x+(l*s)/256+direction*6;
  int cy=y+18+(l*h)/256+(j*(5-j))/2;
  for(int m=0;m<=8;m++){
   int q=hiSin(m*8-16)*r/256;
   b[m]=bp(c,u+q*h/256,cy-q*s/256,z-hiSin(m*8)*r/256,m*7,(5-j)*3);
  }
  if(j)for(int m=0;m<8;m++){
   if((b[m].y-a[m].y)*(a[m+1].x-a[m].x)-(b[m].x-a[m].x)*(a[m+1].y-a[m].y)<0)
    bquad(c,a[m],a[m+1],b[m+1],b[m],j>3?GL_TIP:GL_FUR,15,m==0);
  }
  for(int m=0;m<=8;m++)a[m]=b[m];
 }
}
