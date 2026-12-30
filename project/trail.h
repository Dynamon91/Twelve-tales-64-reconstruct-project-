#ifdef __mips__
#define TRAIL ((const Pixel*)0x80060000u)
#else
static Pixel hostTrail[80896];
#define TRAIL hostTrail
#endif
#define MEADOW (TRAIL+46080)
#define DIRT (MEADOW+12288)
#define PLANKS (DIRT+6144)
static void trailView(World *w,Pixel *out){
 int bridge=w->level==10;
 const Pixel *sky=TRAIL+bridge*23040;
 int z=535,seam=projY(w,terrain(w->level,z),z);
 for(int y=0;y<180;y++){
  Pixel *row=out+y*320;
  if(y<seam){
   const Pixel *line=sky+(y*80/seam)*288;
   int u=(16+w->cx/3)*1024;
   for(int x=0;x<320;x++,u+=819)row[x]=line[u>>10];
   continue;
  }
  while(z>190&&projY(w,terrain(w->level,z),z)<y)--z;
  int d=z-w->cz;
  int mid=160+(trailCenter(w->level,z)-w->cx)*240/d;
  int wide=(bridge?19500:15360)/d;
  int board=bridge&&z>=284&&z<=426;
  int phase=(535-z)*3/4;
  const Pixel *grass=MEADOW+((phase%190<96?phase%190:190-phase%190)*128);
  const Pixel *path=board?PLANKS+((426-z)*95/142)*128:DIRT+(phase%126<64?phase%126:126-phase%126)*96;
  int u=(mid<wide?(wide-mid):0)*4096;
  int inc=(board?128:96)*4096/(2*wide);
  u=(u>>12)*inc;
  int du=d*3;
  int g=1024*1024-160*du+w->cx*720;
  for(int x=0;x<320;x++,g+=du){
   if(x>=mid-wide&&x<mid+wide){
    unsigned p=path[u>>12];u+=inc;
    int edge=wide-abs_i(x-mid);
    if(!board&&edge<10){
     int k=(g>>10)&255;
     unsigned q=grass[k<128?k:255-k];
     if(edge<4)p=q;
     else p=((p&0xf7bc)>>1)+((q&0xf7bc)>>1)+1;
    }
    row[x]=p;
   }else if(board){
    int gx=(x+abs_i((w->ticks+y)%24-12)/3)%190;
    row[x]=RIVER[(phase%64)*96+(gx<96?gx:190-gx)];
   }else{
    int gx=(g>>10)&255;
    row[x]=grass[gx<128?gx:255-gx];
   }
  }
 }

 for(int j=0;j<3;j++){
  int z0=bridge?265:338+j*68;
  int off=bridge?(j?123:-129):(j==1?98:-95);
  if(bridge&&j==2)break;
  int width=(bridge?12500:20700)/(z0-w->cz);
  int h=bridge?width*3/4:width*4/9;
  int x=projX(w,off,z0)-width/2,y=projY(w,terrain(w->level,z0),z0);
  if(bridge)y+=6;
  blit(out,TRAIL+76800+bridge*2048,64,32,x,y-h,width,h,j==1);
 }
}
