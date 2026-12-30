// Fixed-point room renderer. All texture offsets count 16-bit texels.
#define WALL 380928
#define FLOOR (WALL+320*128)
#define BOX (FLOOR+192*96)
#define NUT (BOX+3*4096)
static int projX(World *w,int x,int z){return 160+240*(x-w->cx)/(z-w->cz);}
static int projY(World *w,int h,int z){return 71+(24576-h*240)/(z-w->cz);}
static void room(World *w,Pixel *out,const Pixel *assets){
 int seam=projY(w,0,530);
 for(int y=0;y<180;y++){
  Pixel *dst=out+320*y;
  if(y<seam){
   int v=128*y/seam;
   int du=(530-w->cz)*3500/530;
   int u=clamp(160*4096-160*du+w->cx*1810,0,319*4096-319*du);
   for(int x=0;x<320;x++,u+=du){
    int i=u>>12;
    dst[x]=assets[WALL+(i<128?v*128+i:128*128+v*192+i-128)];
   }
  }else{
   int d=24576/(y-71),z=d+w->cz;
   int row=clamp((530-z)*96/340,0,95);
   const Pixel *line=assets+FLOOR+192*row;
   int du=d*4096/1000;
   int u=clamp((96+w->cx/4)*4096-160*du,0,191*4096-319*du);
   for(int x=0;x<320;x++,u+=du)dst[x]=line[u>>12];
  }
 }
}
static void span(Pixel *dst,int a,int b,const Pixel *tex){
 if(b<=a)return;
 int du=(64<<12)/(b-a);
 for(int x=a,u=0;x<b;x++,u+=du)if((unsigned)x<320)dst[x]=tex[u>>12];
}
static void crate(World *w,Pixel *dst,const Pixel *assets){
 const Pixel *tex=assets+BOX;
 int front=306,back=384;
 int l=projX(w,6,front),r=projX(w,84,front);
 int t=projY(w,36,front),b=projY(w,0,front);
 int farY=projY(w,36,back);
 // Left face is visible when camera is on its left.
 if(w->cx<6){
  int l2=projX(w,6,back);
  for(int x=l2;x<l;x++){
   int z=clamp(w->cz+(6-w->cx)*240/(x-160),front,back);
   int top=projY(w,36,z),bot=projY(w,0,z);
   for(int y=top;y<bot;y++)dst[y*320+x]=tex[4096+64*((y-top)*64/(bot-top))+(back-z)*63/78];
  }
 }
 for(int y=farY;y<t;y++){
  int z=clamp(w->cz+(24576-36*240)/(y-71),front,back);
  span(dst+y*320,projX(w,6,z),projX(w,84,z),tex+8192+64*((back-z)*63/78));
 }
 for(int y=t;y<b;y++)span(dst+y*320,l,r,tex+64*((y-t)*64/(b-t)));
 if(!w->collected){
  int x=projX(w,45,345),y=projY(w,56,345);
  int size=7000/(345-w->cz);
  for(int j=0;j<size;j++)for(int i=0;i<size;i++){
    Pixel p=assets[NUT+32*(j*32/size)+i*32/size];
    if(p)dst[(y+j-size/2)*320+x+i-size/2]=p;
  }
 }
}
