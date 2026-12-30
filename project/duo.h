#include "duo_assets.h"
// Review controls reuse the earlier call and stomp mappings.
static void duoStep(World*w,u32 p,u32 e,int sx,int sy){
 w->ticks=(w->ticks+1)%240;
 if(w->talk)w->talk--;
 if(w->flash)w->flash--;
 if(w->rest)w->rest--;
 if(w->stomp){
  if(!--w->stomp){
   w->flash=14;
   if(w->level==26&&w->called&&abs_i(w->friendX+87)<55&&abs_i(w->friendZ-378)<55){
    w->rest=90;w->scored=1;
   }
  }
  return;
 }
 if((p&8192)&&(e&16384)&&!w->called){
  w->called=1;w->friendX=w->x+55;w->friendZ=w->z+30;w->talk=40;
 }
 if((p&8196)==8196&&(e&8196)&&!w->h){w->stomp=24;return;}
 int dx=p&256?5:p&512?-5:sx/15,dz=p&2048?5:p&1024?-5:sy/15;
 if(dx||dz){w->face=dx?dx<0?1:2:0;w->step++;}
 if(!w->h&&(e&32768))w->vy=13;
 if(w->vy||w->h){w->h+=w->vy;w->vy-=2;if(w->h<=0)w->vy=w->h=0;}
 if(w->level==27){
  int dry=!wet(w->x)||w->h||w->vy;
  w->idle=dx||dz;
  w->x=clamp(w->x+(dry?dx:dx*3/4),-240,156);
  w->z=clamp(w->z+(dry?dz:dz*3/4),275,535);
  if(!w->hit&&abs_i(w->x+74)<22&&abs_i(w->z-477)<24&&w->h<22){w->hit=1;w->flash=14;}
 }else{w->x=clamp(w->x+dx,-156,156);w->z=clamp(w->z+dz,275,490);}
 if(w->called){
  w->friendX=approach(w->friendX,w->x+(w->face==1?56:-56),5);
  w->friendZ=approach(w->friendZ,w->z+20,4);
 }
}
static void duoView(World*w,Pixel*out){
 int t=w->ticks,x=w->x,cam=w->z-280;
 int channel=w->level==27;
 if(channel)canalView(w,out);else{
 blit(out,DU_HILL,256,56,-48-x/4,0,416,75,0);
 for(int j=75;j<180;j++){
  int d=25500/(j-46),z=d+cam;
  int grass=z<300||z>610,v=grass?(z/3)%62:(z/3)%158;
  int width=grass?128:112;
  if(v>=(grass?32:80))v=(grass?62:158)-v;
  const Pixel*line=(grass?DU_GRASS:DU_FIELD)+v*width;
  for(int i=0;i<320;i++){
   int u=abs_i(x+(i-160)*d/240)%(2*width-2);
   out[320*j+i]=line[u<width?u:2*width-2-u];
  }
 }
 int d=450-cam,tx=160+(-130-x)*240/d,ty=46+25500/d;
 if(w->scored)blit(out,DU_CROW,80,60,260-x/3,45,56,42,0);
 blit(out,DU_TREE,56,84,tx-9800/d,ty-29400/d,19600/d,29400/d,0);
 blit(out,DU_NUT,20,20,270-x/2,80,17,17,0);
 for(int i=0;i<4;i++){
  int q=330+(i%2)*89-cam;
  blit(out,DU_SMALL,40,20,160+(i*69-105-x)*240/q-4000/q,46+21500/q,8000/q,4000/q,0);
 }
 int phase=t%120,side=t<120?1:-1;
 int px=160+((phase<80?side*88:side*(88-(phase-80)*176/40))-x)*240/(380-cam);
 int py=46+25500/(380-cam);
 if(!w->scored){
  if(phase<80)blit(out,DU_PUMPKIN,68,56,px-34,py-55+abs_i(t%16-8),68,56,0);
  else blit(out,DU_DIRT,80,36,px-40,py-34,80,36,0);
 }
 }
 int offset=channel?CA_PAL-DU_PAL:0;
 int rise=w->stomp*(24-w->stomp)*2/3;
 if(channel)rise=rise*4/5;
 if(w->called){
  int q=w->friendZ-cam,u=160+(w->friendX-x)*240/q,y=46+25500/q-rise*3/4;
  if(w->face==0&&w->step)blit(out,DU_BACK+offset,52,76,u-19,y-54,38,55,0);
  else blit(out,DU_PAL+offset,48,52,u-23,y-51,48,52,w->friendX<x);
 }
 if(!channel){
 int bx=160+(-87-x)*240/(378-cam),by=46+25500/(378-cam)-44;
 if(w->rest)by-=35+abs_i(t%18-9);
 blit(out,DU_BIRD,68,32,bx-26,by,52,25,0);
 if(w->rest>32)blit(out,DU_OUCH,72,44,bx-36,by-45,72,44,0);
 }
 int wade=channel&&wet(x)&&!rise&&!w->h;
 if(wade)blit(out,CA_WAKE,92,28,122,128+(t%12)/4,76,15,t%24<12);
 if(rise||w->h)blit(out,DU_AIR+offset,40,56,140,83-rise-w->h,40,56,w->face==1);
 else if(wade&&w->face)blit(out,CA_WADE,96,48,140-(w->face==2?44:0),97,84,42,w->face==2);
 else if(w->face)blit(out,DU_SIDE+offset,72,48,126,91,72,48,w->face==2);
 else blit(out,DU_BERRI+offset,52,48,139,92+((w->step/4)&1)*2,52,48,0);
 if(wade&&(w->idle||w->flash))blit(out,CA_SPRAY,64,24,139,130,42,13,(t/5)&1);
 if(w->talk||w->stomp>18)blit(out,channel?CA_STOMP:w->talk?DU_CALL:DU_STOMP,56,20,channel?202:127,13,56,20,0);
 if(w->flash)for(int j=0;j<20;j++){
  int i=160+(j%2?1:-1)*(65-4*w->flash+j),y=138-(j*11+t)%17;
  out[320*y+i]=out[320*y+i+1]=0xffff;
 }
}
