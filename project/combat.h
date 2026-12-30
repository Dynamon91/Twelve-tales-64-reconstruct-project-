#ifdef __mips__
#define FIGHT ((const Pixel*)0x800d0000u)
#else
static Pixel hostFight[69744];
#define FIGHT hostFight
#endif
#define FLICK_HINT (FIGHT+57600)
#define SPIN_HINT (FLICK_HINT+4608)
#define BLUE_BOX (SPIN_HINT+4608)
#define RUNNER (BLUE_BOX+1008)
static int movingX(World *w,int i){
 int dx=abs_i((w->ticks+i*30)%80-40)-20;
 return i?66-dx:-60+dx;
}
static void scatter(World *w,int x,int z){
 w->bx=x;w->bz=z;w->burst=18;
}
static void advanceFight(World *w){
 if(w->spin)--w->spin;
 if(w->burst&&!--w->burst){
  if(w->stage==1||(w->stage==3&&(w->mask==0||w->mask==3))){
   w->card=(w->stage==3&&!w->mask)?2:w->stage;w->wait=69;
   if(w->mask==3)w->stage=4;
  }
 }
 if(w->stage==2&&w->spin&&w->h>=9&&w->h<=54&&nearActor(w,-57,337,48)){
  scatter(w,-57,337);w->stage=3;
 }
 if(w->stage==3&&!w->burst&&!w->card&&w->spin&&!w->h){
  for(int i=0;i<2;i++){
   int x=movingX(w,i);
   if(!(w->mask&(1<<i))&&nearActor(w,x,337,49)){
    w->mask|=1<<i;scatter(w,x,337);break;
   }
  }
 }
 if(w->stage==4&&!w->card&&!w->h&&nearActor(w,-32,404,35)){
  w->stage=5;w->prize=1;w->vx=w->vz=0;
 }
}
static void fightObjects(World *w,Pixel *out,int behind){
 if(w->stage==4&&((404>=w->z)==behind)){
  int h=15800/(404-w->cz),x=projX(w,-32,404);
  int y=projY(w,0,404)-abs_i(w->ticks%36-18)/2;
  blit(out,BLUE_BOX,36,28,x-h*9/14,y-h,h*9/7,h,0);
 }
 if(w->stage==2||(w->stage==3&&(!w->burst||w->mask))){
  if((337>=w->z)!=behind)return;
  for(int i=0;i<(w->stage==2?1:2);i++){
   if(w->mask&(1<<i))continue;
   int x=w->stage==2?-57:movingX(w,i);
   int hop=w->stage==2?abs_i(w->ticks%36-18):abs_i(w->ticks%12-6);
   int size=14400/(337-w->cz);
   blit(out,RUNNER,48,40,projX(w,x,337)-size/2,projY(w,hop,337)-size*5/6,size,size*5/6,i);
  }
 }
}

#ifdef __mips__
#define BANK ((const Pixel*)0x800f3000u)
#else
static Pixel hostBank[21504];
#define BANK hostBank
#endif
static void practiceField(World *w,Pixel *out){
 int seam=projY(w,0,550);
 for(int y=0;y<180;y++){
  Pixel *line=out+320*y;
  if(y<seam){
   const Pixel *tex=BANK+320*(y*48/seam);
   int pos=(12+w->cx/3)*1024;
   for(int x=0;x<320;x++,pos+=944)line[x]=tex[pos>>10];
  }else{
   int d=24576/(y-71),z=d+w->cz;
   int t=abs_i(550-z)%126;
   const Pixel *grass=BANK+15360+(t<64?t:126-t)*96;
   const Pixel *soil=SOIL+128*(abs_i(550-z)%96);
   int split=projX(w,-46+(380-z)/3,z);
   int u=1048576-160*d*3+w->cx*720;
   for(int x=0;x<320;x++,u+=d*3){
    int g=(u>>10)%190;
    Pixel p=grass[g<96?g:190-g];
    if(x<split+12){
     Pixel q=soil[(u>>10)&127];
     if(x<=split-12)p=q;
     else p=((p&0xf7bc)>>1)+((q&0xf7bc)>>1)+1;
    }
    line[x]=p;
   }
  }
 }
}
