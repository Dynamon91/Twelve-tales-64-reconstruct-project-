#include "basin_assets.h"
// Local coordinates for the second look at the waterfall. Depth is positive down.
enum { BA_END=1728, BA_LIP=64, BA_EXIT=1472, BA_PIER=512, BA_REAR=640 };
static int basinBed(int z){
 if(z<BA_LIP)return clamp((BA_LIP-z)/4,0,16);
 if(z<384)return -(z-BA_LIP)/2;
 if(z<1152)return -160;
 if(z<BA_EXIT)return -(BA_EXIT-z)/2;
 return clamp((z-BA_EXIT)/3,0,42);
}
static int basinPier(int z){return z>=BA_PIER-16&&z<=BA_REAR+16;}
static int basinDepth(int z){return clamp(-basinBed(z)-8,0,152);}
static const short coral[][3]={
 {-142,346,75},{169,434,62},{-134,741,90},{-98,778,60},{158,790,79},
 {122,816,102},{-171,878,113},{-126,893,68},{65,953,62},{99,975,87},
 {138,964,117},{-105,1065,84},{-78,1078,58},{-145,1099,88},{154,1158,77}
};
// Tapered grass edge along the left side of the waterline in 69799–69876.
// Keep its position separate from the bridge at the previous pool.
static int basinEdge(int z){
 if(z<256)return -29-(256-z)*4;
 if(z<320)return -29;
 return -29-(z-320)*15/16;
}
static int basinFree(int x,int z,int depth){
 if(z>=192&&z<=512&&x<basinEdge(z)+13)return 0;
 if(basinPier(z)&&abs_i(x)>96)return 0;
 for(unsigned i=0;i<sizeof(coral)/sizeof(*coral);i++){
  const short *p=coral[i];
  if(abs_i(x-p[0])<27&&abs_i(z-p[1])<27&&-depth<basinBed(p[1])+p[2]+9)return 0;
 }
 return 1;
}
static void basinStep(World *w,u32 pad,u32 edge,int sx,int sy){
 w->ticks=(w->ticks+1)%480;
 if(w->burst)w->burst--;
 int speed=w->swam?4:6;
 int dx=pad&256?speed:pad&512?-speed:clamp(sx/14,-speed,speed);
 int dz=pad&2048?speed:pad&1024?-speed:clamp(sy/14,-speed,speed);
 int x=clamp(w->x+dx,-192,192),z=clamp(w->z+dz,0,BA_END);
 if(basinFree(x,w->z,w->dive))w->x=x;
 if(basinFree(w->x,z,w->dive))w->z=z;
 z=w->z;
 if((edge&32768)&&!w->h&&!w->dive&&!basinPier(z)){
  w->vy=z>1152?11:14;w->launched=z>=1454?2:z>1152;
  w->dash=0;
  if(w->swam)w->burst=12;
 }
 if(w->vy||w->h){
  if(w->launched==2){
   // The leap from the water's edge lasts about 24 recorded frames.
   int n=++w->dash;
   int h=n*(29-n)/3;
   w->vy=h-w->h;w->h=h;
  }else{
   w->h+=w->vy;w->vy-=w->launched?1:2;
  }
  if(w->h<=0)w->h=w->vy=0;
 }
 int wet=z>BA_LIP&&z<BA_EXIT&&!w->h;
 if(wet&&!w->swam){w->burst=19;w->stage=clamp(w->stage+1,0,3);}
 if(!wet&&w->swam&&z<=BA_LIP)w->called=1;
 w->swam=wet;
 if(!wet)w->dive=0;
 else{
  int floor=basinDepth(z);
  int d=approach(w->dive,pad&16384?floor:0,pad&16384?4:5);
  d=clamp(d,0,floor);
  if(basinFree(w->x,z,d)){
   if(w->dive<24&&d>=24)w->burst=15;
   if(w->dive>=24&&d<24)w->burst=9;
   w->dive=d;
  }
 }
 w->idle=!(dx||dz);
 if(!w->idle){w->face=dx?dx<0?1:2:dz<0?1:0;w->step=(w->step+1)%192;}
 if(w->called&&z<=BA_LIP&&!w->h)w->look=clamp(w->look+1,0,244);
 else w->look=0;
 // Rotate toward the two visible arch openings as the camera leaves the bank.
 w->pan=approach(w->pan,w->look>9?184:0,9);
}
// Scroll a pair of rows across the screen while preserving the original colours.
static __attribute__((optimize("O2"))) void basinBackdrop(Pixel*out,const Pixel*src,int width,int height,int offset,int rows){
 for(int j=0;j<rows;j++){
  const Pixel *row=src+width*(j*height/rows);
  for(int i=0;i<320;i++)*out++=row[(i+offset)>>1];
 }
}
static void basinArch(BrookCam*c,int z,int far,int below){
 const Pixel *stone=below?BA_BASE:BA_LIGHT;
 int h=below?0:92;
 for(int s=-1;s<=1;s+=2){
  ribbon(c,z,far,s*112,h,s*112,-160,s*112,h,s*112,-160,stone,85,z/2,far/2,63,1);
 }
 if(!below)ribbon(c,z,far,-112,96,112,96,-112,96,112,96,BA_ARC,100,z/3,far/3,15,1);
 if(z!=BA_PIER)return;
 for(int s=-1;s<=1;s+=2){
  int x=s*112,y=s*181;
  int b=below?-160:0;
  facade(c,z,x,y,b,b,h-b,stone,63);
  if(!below){
   facade(c,z,x,y,h,h,64,BA_LIGHT,63);
   facade(c,z,s*405,s*556,0,0,156,BA_LIGHT,63);
  }
 }
 if(below)return;
 static const short archY[]={65,93,110,115,110,93,65};
 for(int mid=-293;mid<=293;mid+=293)for(int j=0;j<6;j++){
  int x=mid-112+j*224/6,X=mid-112+(j+1)*224/6;
  bquad(c,bp(c,x,archY[j],z,0,31),bp(c,X,archY[j+1],z,20,31),
      bp(c,X,156,z,20,0),bp(c,x,156,z,0,0),BA_STONE,31,0);
 }
 facade(c,z,-556,556,156,156,12,BA_STONE,31);
}
static void basinColumn(BrookCam*c,int x,int z,int height){
 int y=basinBed(z);
 // Five visible facets taper near the crown. Each stack has its own depth.
 static const short X[]={-16,-12,0,12,16},Z[]={0,-11,-16,-11,0};
 for(int i=0;i<4;i++){
  int a=x+X[i],b=x+X[i+1],p=z+Z[i],q=z+Z[i+1];
  if(p-c->z<64||q-c->z<64)continue;
  if((a-c->x)*(q-c->z)>=(b-c->x)*(p-c->z))continue;
  bquad(c,bp(c,a,y,p,i*15,2*height/3),bp(c,b,y,q,(i+1)*15,2*height/3),
    bp(c,b,y+height-6,q,(i+1)*15,0),bp(c,a,y+height-6,p,i*15,0),BA_CORAL,31,i==3);
  bquad(c,bp(c,a,y+height-6,p,0,0),bp(c,b,y+height-6,q,32,0),
    bp(c,x+X[i+1]/2,y+height,z+Z[i+1]/2,32,9),bp(c,x+X[i]/2,y+height,z+Z[i]/2,0,9),BA_CORAL,31,0);
 }
 bquad(c,bp(c,x-7,y+height,z-7,0,0),bp(c,x+7,y+height,z-7,32,0),
  bp(c,x+7,y+height,z+7,32,15),bp(c,x-7,y+height,z+7,0,15),BA_CORAL,31,0);
}
// Depth is constant within one scanline of a horizontal cross section.
// Interpolate reciprocal depth, then step in world X for seamless plane UVs.
static __attribute__((optimize("O2"))) void basinPlane(BrookCam*c,int z,int far,int y,int h,const Pixel *img,int mask,int scroll){
 int nearD=z-c->z,farD=far-c->z,a=47+c->pitch+(c->y-y)*222/nearD,b=47+c->pitch+(c->y-h)*222/farD;
 int start=clamp(a<b?a:b,0,180),end=clamp(a<b?b:a,0,180);
 for(int j=start;j<end;j++){
  int d=(a-b)*nearD*farD/((a-j)*nearD+(j-b)*farD);
  int du=(d*1024)/666,u=(c->x+1200)*1024/3-du*c->aim;
  int row=((d+c->z+2048)/4+scroll)&mask;
  const Pixel *tex=img+64*row;
  Pixel *dst=c->out+320*j;
  for(int i=0;i<320;i++,u+=du)dst[i]=tex[(u>>10)&63];
 }
}
static void basinFloor(BrookCam*c,int z,int far,int below,int reverse,int depth){
 int y=basinBed(z),h=basinBed(far),wet=z>=BA_LIP&&z<BA_EXIT;
 int scroll=0,mask=63;
 const Pixel*img=BA_GRASS;
 if(!wet){
  if(z>=BA_EXIT)img=z<1600?BA_SAND:BA_GREEN;
  if(img==BA_SAND)mask=31;
 }else if(!below){
  y=h=0;scroll=c->t/3;
  img=z<192?BA_EDGE:z<768?BA_RIVER:BA_RIPPLE;
  mask=img==BA_RIPPLE?63:31;
 }else{
  img=z<896?BA_BED:BA_SHOAL;mask=z<896?63:31;
  if(z<384){y=clamp(y,-160,-depth-9);h=clamp(h,-160,-depth-9);}
 }
 if(below&&!wet){y=h=-depth-9;img=BA_BED;mask=63;wet=1;}
 basinPlane(c,z,far,y,h,img,mask,scroll);
 if(!wet)return;
 if(below){
  basinPlane(c,z,far,0,0,BA_SKY,31,-c->t/4);
  for(int s=-1;s<=1;s+=2){
   ribbon(c,z,far,248*s,y,320*s,0,248*s,h,320*s,0,BA_REEF,68,z/2,far/2,63,0);
  }
 }else if(!reverse&&(c->aim>32||z>864)){
  for(int s=-1;s<=1;s+=2){
   ribbon(c,z,far,314*s,0,520*s,85,314*s,0,520*s,85,BA_SAND,60,z/4,far/4,31,0);
   ribbon(c,z,far,520*s,85,740*s,143,520*s,85,740*s,143,BA_GREEN,60,z/4,far/4,63,0);
  }
 }
}
static void basinFish(BrookCam*c,int near,int far,int below){
 // x, z, depth, width, colour. Oscillation phase and amplitude are inferred.
 static const short shoal[][5]={
  {93,257,25,26,0},{131,292,27,19,0},{120,361,56,28,2},{-40,411,39,22,0},
  {-60,449,88,31,1},{40,487,80,60,2},{34,681,52,77,2},{-40,706,73,28,0},
  {-39,749,105,24,1},{-5,796,84,55,2},{-61,838,50,91,2},{44,866,76,45,1},
  {80,877,82,32,1},{-8,934,73,38,0},{-58,977,95,37,0},{-13,990,70,53,0},
  {61,1024,51,59,2},{-88,1059,72,48,0},{38,1090,104,30,1},{-16,1163,57,38,0},
  {68,1247,58,51,0},{102,1291,30,34,0}
 };
 for(int i=sizeof(shoal)/sizeof(*shoal)-1;i>=0;i--){
  const short *f=shoal[i];int z=f[1];
  if(z<near||z>=far||(!below&&f[2]>57))continue;
  int p=(c->t+i*57)%160,x=f[0]+(abs_i(p-80)-40)*2;
  int y=below?-f[2]+abs_i((c->t+i*11)%48-24)/2-11:-3;
  int width=f[3]-abs_i((c->t+i*7)%12-6)*f[3]/40;
  int flip=p>80;
  if(z-c->z<208&&abs_i(x-c->x)<width/2+21)continue;
  if(!below){
   if(z-c->z<144)continue;
   width=width*3/4;
   brookSprite(c,x,-width/2,z,BA_STRIPE,60,48,width,flip);
   continue;
  }
  if(f[4]==0)brookSprite(c,x,y,z,BA_STRIPE,60,48,width,flip);
  if(f[4]==1)brookSprite(c,x,y,z,BA_GOLD,56,40,width,!flip);
  if(f[4]==2)brookSprite(c,x,y,z,BA_RED,48,40,width,flip);
 }
}
// Translucent bubbles retain the footage's highlights. The inner area samples
// the rendered scene, with a small outward displacement at the rim.
static void basinBubble(BrookCam*c,int x,int y,int z,int size){
 int d=z-c->z;if(d<80)return;
 BrookPoint p=bp(c,x,y,z,0,0);
 int w=size*222/d;
 if(!w)return;
 int du=131072/w;
 for(int j=0;j<w;j++){
  int yy=p.y+j-w/2;
  if((unsigned)yy>=180)continue;
  const Pixel *src=BA_BUBBLE+32*(j*32/w);
  Pixel *dst=c->out+320*yy;
  Pixel ref[100];
  if(w>96)return;
  for(int i=-2;i<w+2;i++)ref[i+2]=dst[clamp(p.x-w/2+i,0,319)];
  for(int i=0,u=0;i<w;i++,u+=du){
   int xx=p.x+i-w/2;
   if(xx<2||xx>=318)continue;
   Pixel q=src[u>>12];if(!q)continue;
   Pixel r=ref[i+2+(i<w/2?-2:2)];
   Pixel l=((q>>1)&0x7bde)+((r>>1)&0x7bde)+1;
   dst[xx]=q>=0xd800?q:((l>>1)&0x7bde)+((r>>1)&0x7bde)+1;
  }
 }
}
static void basinPerson(BrookCam*c,World*w,int below){
 int x=w->x,z=w->z,t=c->t,y=clamp(basinBed(z),0,100);
 int flip=w->face==2;
 if(below){
  int d=w->dive;
  if(d>basinDepth(z)-22)brookSprite(c,x,basinBed(z),z,BA_SHADOW,36,16,30,0);
  if(w->face&&d<80&&z<550)brookSprite(c,x,-d,z,BA_DIVE,72,48,62,flip);
  else if(w->idle||t%20<9)brookSprite(c,x,-d,z,BA_TREAD,48,60,35,t%10<5);
  else brookSprite(c,x,-d+4,z,BA_KICK,72,32,63,t%5<3);
  for(int i=0;i<9;i++){
   int a=(t+i*13)%62,b=-d+7+a*2;
   if(b>=0)continue;
   int u=x+(i%2?1:-1)*(9+a/3+i*2);
   basinBubble(c,u,b,z-5-a*2,12+a/2);
  }
  return;
 }
 if(w->swam){
  brookSprite(c,x,-10,z,BA_WAKE,92,28,68+t%19,t%20<10);
  if(w->face||(z>335&&z<400))brookSprite(c,x,-3,z,BA_PADDLE,52,32,58,flip);
  else brookSprite(c,x,-12-w->dive/2,z,BA_SWIM,56,48,51,t%20<10);
 }else{
  brookSprite(c,x,y-1,z,BA_SHADOW,36,16,32,0);
  if(w->h&&w->launched){
   if(w->vy>4)brookSprite(c,x,y+w->h,z,BA_RISE,36,44,37,flip);
   else if(w->vy>=-5)brookSprite(c,x,y+w->h,z,BA_GLIDE,48,36,52,flip);
   else brookSprite(c,x,y+w->h,z,BA_FALLBACK,44,32,49,flip);
  }else if(w->h)brookSprite(c,x,y+w->h,z,BA_AIR,40,56,34,flip);
  else if(w->idle&&w->called)brookSprite(c,x,y,z,BA_TURN,64,48,59,1);
  else if(w->face)brookSprite(c,x,y+abs_i(t%10-5)/2,z,BA_RUN,76,44,63,flip);
  else brookSprite(c,x,y+abs_i(t%10-5)/2,z,BA_BERRI,52,48,45,0);
 }
 if(w->burst||(!w->idle&&w->swam)){
  brookSprite(c,x,-6,z,BA_SPRAY,64,24,w->burst?65:29,t%10<5);
  BrookPoint p=bp(c,x,0,z,0,0);
  for(int i=0;i<(w->burst?31:6);i++){
   int a=(t+i*7)%22;
   int j=p.x+(i%2?-1:1)*(i%15+3+a),k=p.y-a*(22-a)*(w->burst?6:1)/10+i%6;
   if((unsigned)j<318&&(unsigned)k<178){
    Pixel *q=c->out+k*320+j;
    q[0]=q[1]=q[320]=q[321]=65535;
   }
  }
 }
}
static void basinView(World*w,Pixel*out){
 int z=w->z,x=w->x,below=w->dive>=24,rev=w->pan>92;
 int shift=below?0:clamp(470-2*z,0,370)*(184-w->pan)/184;
 int y=below?clamp(64-w->dive,-108,-8):78+clamp(basinBed(z),0,44);
 if(!below&&z>248&&z<512&&x>basinEdge(z)){
  int bend=clamp(122-abs_i(z-380),0,88);
  shift+=bend*3/2;
  y-=bend/3;
 }
 BrookCam c={out,x-shift,y,z-208,w->ticks,160-shift*222/208,below?clamp(72-w->dive,0,48):0};
 int start=c.z+64,end=((c.z+1024)/64)*64;
 if(below){
  // Cover the strip above the near plane and the thin horizon gap.
  int edge=47+c.pitch+c.y*222/64;
  int low=47+c.pitch+c.y*222/(end-c.z);
  int high=47+c.pitch+(c.y+160)*222/(end-c.z);
  for(int i=0;i<180;i++){
   if(i>=edge&&i<low)continue;
   if(i>high&&z>528&&z<1100)continue;
   const Pixel *tex=BA_SKY+64*((i/3+c.t/4)&31);
   for(int j=0;j<320;j++)out[i*320+j]=tex[j/5];
  }
 }else if(rev)basinBackdrop(out,BA_CLIFF,192,40,32,109);
 else if(z<250){
  blit(out,BA_FALL,160,54,clamp(-39-x/5,-80,0),0,400,116,0);
  int mid=175-x/7-z/3;
  bquad(&c,(BrookPoint){mid-48,60,0,32-c.t/2},(BrookPoint){mid+46,60,64,32-c.t/2},
     (BrookPoint){mid+60,0,64,-c.t/2},(BrookPoint){mid-36,0,0,-c.t/2},BA_FALLING,31,0);
 }else basinBackdrop(out,BA_WHITE,192,48,clamp(32-x/7,0,64),107);

 for(int far=end;far>start;){
  int near=(far-1)&~63;
  if(near<start)near=start;
  basinFloor(&c,near,far,below,rev,w->dive);
  if(!below&&!rev&&near>=192&&near<512){
   int a=basinEdge(near),b=basinEdge(far);
   ribbon(&c,near,far,a,0,a-13,5,b,0,b-13,5,BA_SAND,11,near/3,far/3,31,0);
   ribbon(&c,near,far,a-13,5,a-556,69,b-13,5,b-556,69,BA_GRASS,138,near/4,far/4,63,0);
  }
  if(!rev&&c.aim> -70&&near>=BA_PIER&&near<BA_REAR)basinArch(&c,near,far,below);
  if(below){
   for(int i=sizeof(coral)/sizeof(*coral)-1;i>=0;i--){
    const short *p=coral[i];
    if(p[1]>=near&&p[1]<far)basinColumn(&c,p[0],p[1],p[2]);
   }
  }else if(rev){
   if(near<=237&&far>237){
    brookSprite(&c,-182,0,237,BA_RAFT,52,20,124,0);
    brookSprite(&c,-182,96+abs_i(c.t%38-19)/3,237,BA_ACORN,40,48,33,0);
   }
   if(w->look>102&&w->look<179&&near<=139&&far>139)
    brookSprite(&c,-217+(w->look-102),20,139,BA_PAL,48,52,28,0);
  }else if(near<=1563&&far>1563){
   for(int i=-5;i<=5;i++)brookSprite(&c,i*97,basinBed(1563),1563,BA_BLADE,24,36,31+i%3*3,i&1);
  }
  if(!rev)basinFish(&c,near,far,below);
  if(z>=near&&z<far&&!below)basinPerson(&c,w,0);
  far=near;
 }
 if(below)basinPerson(&c,w,1);
}
