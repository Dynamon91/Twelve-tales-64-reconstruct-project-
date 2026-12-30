#define WATER 670216
#define RAFT (WATER+126720)
#define HINT (RAFT+4096)
#define FLOATING (HINT+6272)
#define PADDLE (FLOATING+2304)
#define DIVE (PADDLE+2304)
#define FISH (DIVE+3072)
#define BUBBLE (FISH+3072)
#define WAKE (BUBBLE+768)
static int raftX(World *w){return abs_i(w->ticks%120-60)-30;}
static int aboard(World *w){
 return w->level==5&&!w->dive&&abs_i(w->z-389)<32&&abs_i(w->x-raftX(w))<60;
}
static void water(World *w,Pixel *out,const Pixel *a){
 int t=w->ticks,deep=w->dive>=9;
 const Pixel *tex=a+WATER+deep*63360;
 for(int y=0;y<180;y++){
  int shift=deep||y>92?(abs_i((t+2*y)%32-16)-8)/3:0;
  const Pixel *p=tex+y*352+16+w->cx/3+shift;
  for(int x=0;x<320;x++)out[320*y+x]=p[x];
 }
 int d=w->z-w->cz,x=projX(w,w->x,w->z),y=projY(w,0,w->z);
 int flip=w->vx<0;
 if(deep){
  for(int i=0;i<3;i++){
   int u=(t*2+i*123)%480;
   int size=32+i*9;
   blit(out,a+FISH,64,48,(i==1?480-u:u)-80,19+30*i+abs_i((t+7*i)%40-20)/2,size,size*3/4,i!=1);
  }
  y=75+w->dive*2-(w->z-300)/5;
  for(int i=0;i<8;i++){
   int age=(t+i*13)%80,size=6+age/6;
   blit(out,a+BUBBLE,32,24,x-12+abs_i((t+i*19)%50-25),y-13-age*2,size,size*3/4,0);
  }
  blit(out,a+DIVE,64,48,x-31,y-21+abs_i(t%16-8),62,46,flip);
  return;
 }
 int rx=projX(w,raftX(w),389),ry=projY(w,0,389)+abs_i(t%24-12)/4;
 int rw=42000/(389-w->cz);
 blit(out,a+RAFT,128,32,rx-rw/2,ry-rw/6,rw,rw/4,0);
 if(!w->h&&!aboard(w)){
  int s=15800/d;
  for(int i=0;i<3;i++){
   int k=(t+8*i)%24;
   blit(out,a+WAKE,40,20,x-s/2-k,y-5+k/3,s+k*2,9+k/4,i&1);
  }
  y+=abs_i(t%16-8)/2+w->dive;
  if((w->vx||w->vz||w->dive)&&t%20<13)
   blit(out,a+PADDLE,64,36,x-s/2,y-s/2,s,s*9/16,flip);
  else blit(out,a+FLOATING,48,48,x-s/3,y-s*2/3,s*2/3,s*2/3,flip);
  if(!w->swam)blit(out,a+HINT,112,56,104,9,112,56,0);
 }else{
  int h=15500/d;
  blit(out,a+307200+(w->vz>0?8192:0),128,64,x-h*3/2,y-h-(w->h+surface(w))*240/d,h*2,h,0);
 }
}
