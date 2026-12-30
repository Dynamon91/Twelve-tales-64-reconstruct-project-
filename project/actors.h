// Each offset is in RGBA5551 words relative to the field asset bank.
#define FARM 486400
#define BIRD (FARM+43008)
#define SCARECROW (BIRD+7680)
#define SPEECH (SCARECROW+7680)
#define FIST (SPEECH+7040)
#define PROMPT (FIST+4096)
#define LEAF (PROMPT+4608)
#define BLUE (LEAF+1024)
#define STOMP_HINT (BLUE+8)
#define PUMPKIN (STOMP_HINT+5632)
#define PIECE (PUMPKIN+1920)
static const short pickup[12][3]={
 {0,-100,391},{0,101,321},{1,66,374},
 {3,-79,440},{3,89,387},{3,-3,455},{3,52,282},{6,-82,450},
 {9,-16,345},{9,0,404},{9,16,463},{10,-13,465}
};
static int nearActor(World *w,int x,int z,int range){
 int dx=w->x-x,dz=w->z-z;
 return dx*dx+dz*dz<=range*range;
}
static void gather(World *w){
 for(int i=0;i<12;i++){
  if(w->level!=pickup[i][0]||(w->nuts&(1<<i))||w->h>23)continue;
  if(nearActor(w,pickup[i][1],pickup[i][2],22)){
   w->nuts|=1<<i;w->flash=9;w->last=i;
  }
 }
}
static void blit(Pixel *dst,const Pixel *src,int tw,int th,int x,int y,int width,int height,int flip){
 int du=tw*4096/width;
 for(int j=0;j<height;j++){
  int yy=y+j;if((unsigned)yy>=180)continue;
  const Pixel *row=src+(j*th/height)*tw;
  for(int i=0,u=0;i<width;i++,u+=du){
   int xx=x+i;if((unsigned)xx>=320)continue;
   int col=u>>12;Pixel c=row[flip?tw-1-col:col];
   if(c)dst[yy*320+xx]=c;
  }
 }
}
static void objects(World *w,Pixel *out,const Pixel *a,int behind){
 if(w->level==3){
  if(w->struck&&!w->broken&&((337>=w->z)==behind)){
   int s=11500/(337-w->cz);
   blit(out,a+PUMPKIN,48,40,projX(w,-57,337)-s/2,projY(w,0,337)-s*5/6,s,s*5/6,0);
  }
  for(int i=0;i<3;i++){
   int z=315+i*61,x=i==1?-121:129;
   if((z>=w->z)!=behind)continue;
   int s=7200/(z-w->cz);
   blit(out,a+LEAF,32,32,projX(w,x,z)-s/2,projY(w,0,z)-s,s,s,i==1);
  }
 }
 for(int i=0;i<12;i++){
  if(w->level!=pickup[i][0])continue;
  int z=pickup[i][2],x=pickup[i][1];
  if((z>=w->z)!=behind)continue;
  int s=6000/(z-w->cz),rise=0;
  if(w->nuts&(1<<i)){
   if(!w->flash||i!=w->last)continue;
   s=s*w->flash/9;rise=(9-w->flash)*3;
   if(!s)continue;
  }
  int base=projY(w,terrain(w->level,z),z);
  blit(out,a+NUT,32,32,projX(w,x,z)-s/2,base-s-2-rise,s,s,0);
 }
 if(w->level==0&&((354>=w->z)==behind)){
  int f=(w->ticks/3)%4;if(f==3)f=1;
  int cy=projY(w,78,354)+abs_i(w->ticks%24-12)/2;
  int width=19800/(354-w->cz);
  blit(out,a+BIRD+f*2560,64,40,projX(w,51,354)-width/2,cy-width*5/16,width,width*5/8,0);
 }
 if(w->level==3&&((355>=w->z)==behind)){
  int x=projX(w,28,355),y=projY(w,0,355);
  int h=25000/(355-w->cz),width=h*6/5;
  for(int j=-3;j<=3;j++)for(int i=-12;i<=12;i++)if(i*i+16*j*j<=144){Pixel *q=out+(y+j)*320+x+i; *q=((*q&0xf7bc)>>1)|1;}
  // The head and arms swivel around the fixed stem during hit recovery.
  int offset=w->hit&&w->hit<=13?clamp((w->hit-6)*2,-7,14):0;
  if(w->hit&&w->x>28)offset=-offset;
  for(int j=0;j<h;j++){
   int l=x-width/2+offset*(h-j)/h;
   const Pixel *row=a+SCARECROW+96*(j*80/h);
   int u=0,du=96*4096/width;
   for(int k=0;k<width;k++,u+=du){
    Pixel c=row[u>>12];if(c&&(unsigned)(l+k)<320&&(unsigned)(y-h+j)<180)out[(y-h+j)*320+l+k]=c;
   }
  }
 }
}
static void dialogue(World *w,Pixel *out,const Pixel *a){
 if(w->level==3&&!w->struck&&nearActor(w,28,355,98)){
  blit(out,a+PROMPT,96,48,114,4,91,45,0);
 }
 if(w->level==3&&w->struck&&!w->broken&&!w->hit)
  blit(out,a+STOMP_HINT,128,44,96,5,128,44,0);
 if(w->burst){
  int t=18-w->burst;
  for(int i=0;i<7;i++){
   int x=projX(w,w->bx,w->bz)+(i-3)*t;
   int y=projY(w,0,w->bz)-10-t*(18-t)/2+(i*7%13);
   int s=4+w->burst/3;
   blit(out,a+PIECE,16,16,x-s/2,y-s/2,s,s,i&1);
  }
 }
 if(!w->talk)return;
 const unsigned char *ink=(const unsigned char*)(a+SPEECH)+(w->talk-1)*2816;
 // Sample the captured backing color and the recorded lettering mask.
 for(int y=0;y<62;y++){
  for(int x=0;x<154;x++){
   int dx=x-77,dy=y-31;
   if(dx*dx*961+dy*dy*5929>5929*961)continue;
   int u=x-13,v=y-9;
   Pixel base=a[BLUE+(x&7)];
   if((unsigned)u<128&&(unsigned)v<44){
    unsigned mix=(ink[v*64+u/2]>>((u&1)?0:4))&15;
    if(mix){
     int r=(base>>11),g=(base>>6)&31,b=(base>>1)&31;
     r+=(31-r)*mix/15;g+=(31-g)*mix/15;b+=(31-b)*mix/15;
     base=(r<<11)|(g<<6)|(b<<1)|1;
    }
   }
   out[(y+3)*320+83+x]=base;
  }
 }
}
