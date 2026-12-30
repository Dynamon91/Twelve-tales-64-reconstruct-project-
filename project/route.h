#ifdef __mips__
#define ROUTE ((const Pixel*)0x80090000u)
#else
static Pixel hostRoute[120864];
#define ROUTE hostRoute
#endif
#define SIGNPOST (ROUTE+96000)
#define SOIL (SIGNPOST+11520)
#define TRACK (SOIL+12288)
static int winding(int z){return clamp((z-290)/2,0,105);}
static void routeView(World *w,Pixel *out,const Pixel *assets){
 int k=w->level-11,z=550,cut=projY(w,terrain(w->level,z),z);
 const Pixel *sky=ROUTE+k*32000;
 for(int y=0;y<180;y++){
  Pixel *row=out+y*320;
  if(y<cut){
   const Pixel *line=sky+320*(y*100/cut);
   int pos=(12+w->cx/3)*1024;
   for(int x=0;x<320;x++,pos+=944)row[x]=line[pos>>10];
   continue;
  }
  while(z>130&&projY(w,terrain(w->level,z),z)<y)--z;
  int d=z-w->cz;
  int phase=(550-z)*3/4%190;
  const Pixel *grass=MEADOW+128*(phase<96?phase:190-phase);
  const Pixel *soil=SOIL+128*((550-z)%96);
  const Pixel *stone=PAVING+96*((550-z)%96);
  int mid=projX(w,winding(z)+30,z),half=14160/d;
  int du=d*3,u=1048576-160*du+w->cx*720;
  int step=96*4096/(2*half);
  for(int x=0;x<320;x++,u+=du){
   int g=(u>>10)&255;
   Pixel p=grass[g<128?g:255-g];
   if(k==2||(k==1&&x<mid-half-32&&z>345)){
    int a=((u+y*671)>>10)&255;
    p=soil[a&127];
   }
   if(k==1&&x>=mid-half&&x<mid+half)p=stone[((x-mid+half)*step)>>12];
   row[x]=p;
  }
 }
 if(!k){
  for(int i=0;i<6;i++){
   int z0=330+65*(i/2),x=projX(w,i%2?108:-105,z0);
   int h=9800/(z0-w->cz);
   blit(out,TRAIL+76800,64,32,x-h,projY(w,terrain(11,z0),z0)-h,2*h,h,i%2);
  }
 }else if(k==1){
  int flap=w->ticks/3%4;
  if(flap==3)flap=1;
  int x=projX(w,-74,438),y=projY(w,58,438)+abs_i(w->ticks%24-12)/2;
  blit(out,assets+BIRD+flap*2560,64,40,x-22,y-14,44,28,0);
 }else{
  for(int i=0;i<10;i++){
   int z0=272+i*27,h=2500/(z0-w->cz);
   int x=projX(w,(i%2?10:-10)+(z0-350)/6,z0);
   blit(out,TRACK,44,24,x-h,projY(w,terrain(13,z0),z0)-h,2*h,h,i%2);
  }
  int n=w->chase,z0=410+n*3,x=projX(w,28+n,z0);
  int h=22400/(z0-w->cz),y=projY(w,terrain(13,z0),z0);
  if(n)y-=abs_i(n%14-7);
  blit(out,assets+SCARECROW,96,80,x-h*3/5,y-h,h*6/5,h,0);
 }
}
static void drawSign(World *w,Pixel *out,int behind){
 if(w->level!=11||((w->z<=378)!=behind))return;
 int h=32500/(378-w->cz),x=projX(w,43,378),y=projY(w,terrain(11,378),378);
 blit(out,SIGNPOST,96,120,x-2*h/5,y-h,4*h/5,h,0);
}
