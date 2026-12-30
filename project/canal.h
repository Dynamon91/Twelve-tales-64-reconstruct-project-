#include "canal_assets.h"
static int wet(int x){return x>=-148&&x<-8;}
static int mirrorCoord(int x,int n){
 int r=abs_i(x)%(2*n-2);
 return r<n?r:2*n-2-r;
}
static void canalView(World*w,Pixel*out){
 int t=w->ticks,x=w->x,cam=w->z-280;
 blit(out,CA_HILL,192,80,-64-x/4,0,448,81,0);
 for(int j=81;j<180;j++){
  int d=25500/(j-46),z=d+cam;
  const Pixel *g=CA_GRASS+104*mirrorCoord(z/2,80);
  const Pixel *a=CA_BLUE+88*mirrorCoord((z+t)/2,84);
  const Pixel *b=CA_DIRT+92*mirrorCoord(z/2,112);
  int u=x*256-160*d*256/240;
  for(int i=0;i<320;i++,u+=d*256/240){
   int v=u>>8;
   out[j*320+i]=v>=-8?b[mirrorCoord(v,92)]:v< -148||z>565?g[mirrorCoord(v,104)]:a[mirrorCoord(v,88)];
  }
 }
 int d=565-cam;
 blit(out,CA_GATE,80,68,160+(-149-x)*240/d,46-3300/d,34000/d,28800/d,0);
 d=512-cam;
 blit(out,CA_SIGN,20,40,160+(19-x)*240/d,46+9400/d,8000/d,16000/d,0);
 d=477-cam;
 if(!w->hit)blit(out,CA_NUT,40,32,160+(-93-x)*240/d,46+14100/d+abs_i(t%16-8)/2,9400/d,7500/d,0);
 for(int k=0;k<3;k++){
  int p=(t+27*k)%80,r=abs_i(p-40),h=r%20;
  d=440-53*k-cam;
  if(d>179)blit(out,CA_FROG,48,36,160+(-232+113*k+r*2-x)*240/d,46+(19900-h*(20-h)*53)/d,7600/d,5700/d,p<40);
 }
}
