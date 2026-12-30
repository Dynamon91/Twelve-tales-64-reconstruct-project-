#include "stomp_assets.h"
// Review route from the shore. Facing reverses for the training camera.
static void patchStep(World*w,u32 p,u32 e,int sx,int sy){
 int dx=p&256?5:p&512?-5:sx/15,dz=p&2048?5:p&1024?-5:sy/15;
 w->ticks++;
 if(w->talk){
  if(!--w->talk){w->lesson=2;w->target=-80;}
  return;
 }
 if(w->flash)--w->flash;
 if(w->rest)--w->rest;
 if(w->stomp){
  if(w->stomp>1){--w->stomp;w->h=clamp(w->h+w->stomp,0,86);return;}
  w->h-=22;
  if(w->h<=0){
   w->h=w->vy=w->stomp=0;w->flash=12;
   if(abs_i(w->x-w->target)<=30&&abs_i(w->z-380)<=31){
    ++w->scored;w->rest=38;
   }
  }
  return;
 }
 if(dx)w->face=dx<0;
 if(dx||dz)++w->step;
 w->x=clamp(w->x+dx,-145,145);
 w->z=clamp(w->z+dz,w->lesson?305:250,w->lesson?455:480);
 if(w->lesson&&!w->rest&&(p&8196)==8196&&(e&8196)){
  w->stomp=12;w->vy=0;return;
 }
 if(!w->h&&(e&32768))w->vy=13;
 if(w->h||w->vy){
  w->h+=w->vy;w->vy-=2;
  if(w->h<=0)w->h=w->vy=0;
 }
 if(!w->lesson&&w->z>=440&&abs_i(w->x)<50&&!w->h){
  w->x=0;w->z=380;w->lesson=1;w->talk=324;w->face=0;
 }
 if(w->rest==1)w->target=-w->target;
}
static void patchView(World*w,Pixel*out){
 int field=w->lesson!=0,t=w->ticks,cam=w->z-278,cx=w->x;
 blit(out,field?ST_MILL:ST_HILL,288,80,-62-cx/3,0,444,78,0);
 for(int y=78;y<180;y++){
  int d=25500/(y-46),z=d+cam;
  int dirt=field?z<410:z>520;
  int v=z%(dirt?94:126),width=dirt?128:96;
  if(v>=(dirt?48:64))v=(dirt?94:126)-v;
  const Pixel*line=(dirt?ST_EARTH:ST_GRASS)+width*v;
  for(int i=0;i<320;i++){
   int u=abs_i(cx+(i-160)*d/240)%(2*width-2);
   out[y*320+i]=line[u<width?u:2*width-2-u];
  }
 }
 int d=(field?510:515)-cam;
 int a=field?-48:0,xx=160+(a-cx)*240/d,yy=46+25500/d;
 if(!field){
  int size=28200/d;
  blit(out,ST_BACK,120,96,xx-size/2,yy-size*4/5,size,size*4/5,0);
  for(int i=0;i<8;i++){
   int k=(t+i*13)%100;
   blit(out,ST_BIRD,24,12,xx+(i%2?1:-1)*k*2,yy-38-k,23,6+abs_i((i+t)%14-7),i%2);
  }
 }else{
  int size=37500/d;
  blit(out,ST_FRONT,96,80,xx-size/2,yy-size*5/6-w->flash*2,size,size*5/6,0);
  for(int i=-1;i<=1;i+=2){
   int q=329-cam;
   blit(out,ST_SMALL,56,36,160+(i*116-cx)*240/q-4800/q,46+19500/q,9600/q,6100/q,0);
  }
  if(!w->talk){
   int q=380-cam,x=160+(w->target-cx)*240/q,y=46+25500/q;
   if(w->rest)blit(out,ST_FLAT,88,20,x-36,y-14,72,16,0);
   else blit(out,ST_BIG,56,60,x-7000/q,y-15100/q,14000/q,15100/q,0);
  }
 }
 int y=138-w->h;
 if(w->stomp==1)blit(out,ST_DOWN,32,96,146,y-83,28,84,0);
 else if(w->h)blit(out,ST_AIR,40,56,140,y-53,40,56,w->face);
 else if(field)blit(out,ST_STAND,56,48,128,y-47+((w->step/4)&1)*2,56,48,w->face);
 else blit(out,ST_RUN,40,48,140,y-46+((w->step/4)&1)*3,40,48,0);
 if(w->flash)for(int i=-1;i<=1;i+=2)for(int k=0;k<8;k++){
  int x=160+i*(14+3*(12-w->flash)+k),j=137-((k*7+w->flash)%15);
  out[j*320+x]=out[j*320+x+1]=out[(j+1)*320+x]=0xffff;
 }
 if(w->talk)blit(out,w->talk>216?ST_ONE:w->talk>72?ST_TWO:ST_THREE,108,28,106,9,108,28,0);
}
