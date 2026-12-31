
// Per-view estimates for the wall/floor junction, wood/stone boundary,
// purple bars, pumpkin, post and the front face of the foreground crate.
// The crate remains a solid box. The size key is its projected width.
typedef struct {
 short horizon,seam,bar,gourd,post,box,bottom,width,angle,overhead;
} LoftView;
static const LoftView loftViews[]={
 {85,194,132,215,48,314,174,157,-2,19},
 {43,225,171,242,65,331,135,156,-2,0},
 {39,224,163,228,48,292,126,150,-1,0},
 {40,207,137,203,18,249,121,152,-1,0},
 {44,171,87,166,-4,210,119,153,-1,0},
 {50,119,37,106,283,187,115,172,0,0},
 {83,59,-23,34,205,113,139,194,1,0},
 {133,0,-94,-41,153,51,162,200,1,15},
 {168,0,-94,-41,107,20,196,185,1,40},
 {183,0,-94,-41,66,-11,217,180,1,55},
 {183,0,-94,-41,21,-45,268,163,1,53},
 {183,0,-94,-41,-28,-90,300,150,1,41},
 {183,0,-94,-41,327,-100,315,144,1,18},
 {158,0,-94,-41,294,-100,300,170,1,0},
 {143,0,-94,-41,296,-100,300,170,1,0},
 {137,0,-94,-41,350,-46,163,180,1,0},
 {135,0,-94,-41,-50,-15,164,188,1,0},
 {130,0,-94,-41, 54, 28,163,194,1,0},
 {125,0,-94,-41, 70, 56,162,194,1,0},
 {120,0,-94,-41, 83, 66,161,193,1,0},
 {118,0,-94,-41, 89, 72,160,193,1,0},
 {118,0,-94,-41, 91, 75,160,193,1,0}
};
// Back-project horizontal scanlines onto the floor plane. Texture density
// decreases towards the foreground. The seam follows the camera pan.
static void landingFloor(Pixel*out,int line,int seam){
 for(int y=line;y<180;y++){
  int row=y-line,d=60+row;
  int edge=clamp(seam-row*5/4,0,320),du=9600/d;
  int v=1440*row/d;
  int u=(164-seam)*du+row*83;
  const Pixel*wood=loftBoards+32*((v>>5)&15);
  const Pixel*stone=FN_SLABS+32*((v>>5)%12);
  Pixel*dest=out+y*320;
  for(int x=0;x<edge;x++,u+=du)dest[x]=wood[(u>>8)&31];
  for(int x=edge;x<320;x++,u+=du)dest[x]=stone[(u>>9)&31];
 }
}
// Unwrap the sloped wall along its base, then project the floor by row.
// Slide the lighting field with the camera. The timber stays separate.
static void followWall(Pixel*out,int i,int line){
 static const unsigned char pan[]={0,0,24,59,101,132,147,155,158};
 int shift=pan[i-13];
 for(int x=0;x<320;x++){
  int h=line+(x-160)*5/32;
  int a=clamp(x-shift,0,319);
  const Pixel*strip=loftLime+a/5;
  int dv=(32<<12)/h;
  for(int y=0,v=0;y<h&&y<180;y++,v+=dv)out[320*y+x]=strip[(v>>12)*64];
 }
 int left=line-25;
 for(int y=left;y<180;y++){
  int t=y-left,d=t+124,du=14350/d;
  int u=(164-shift)*du+t*72;
  int v=t*2400/d;
  int stop=clamp(160+(y>=line?((y+1-line)*32+4)/5:((y-line)*32)/5+1),0,320);
  for(int x=0;x<stop;x++,u+=du,v-=3){
   out[320*y+x]=loftStone[32*((v>>5)&15)+((u>>8)&31)];
  }
 }
}
// A short-lived puff at the heel separates into two drifting lobes.
static void followDust(Pixel*out,int i){
 static const short pos[][4]={{137,153,16,5},{148,132,19,7},{175,125,23,9},{202,127,23,10},{235,125,22,10}};
 int age=i-13;
 if((unsigned)age>=5)return;
 const short*p=pos[age];
 for(int n=-1;n<=1;n+=2){
  int w=p[2],h=p[3],cx=p[0]+n*7,cy=p[1]+(n<0?2:-2);
  for(int y=-h;y<=h;y++)for(int x=-w;x<=w;x++){
   int a=127-x*x*127/(w*w)-y*y*127/(h*h);
   if(a<=0)continue;
   a=a*(6-age)/50;
   Pixel*dst=out+320*(cy+y)+cx+x;
   int t=0;
   for(int k=1;k<=11;k+=5){
    int c=(*dst>>k)&31;
    t|=(c+((30-c)*a>>4))<<k;
   }
   *dst=t|1;
  }
 }
}
// Outside the close-up, draw all four layers in one call. During the
// turn each layer is also usable independently on an off-screen buffer.
static void landingPass(SqView*v,int f,int layers){
 int i=loftPhase(f);
 const signed char*o=loftOffsets(f);
 LoftView view=loftViews[i];
 view.horizon+=o[0];view.seam+=o[1];view.box+=o[2];view.bottom+=o[3];
 view.width+=o[4];view.angle+=o[5];view.overhead+=o[6];view.post+=o[7];
 view.bar+=o[8];view.gourd+=o[8];
 const LoftView*k=&view;
 Shoal local=*v->g,*saved=v->g;
 local.x=local.z=0;v->g=&local;
 BrookCam*c=&v->c;
 int line=i>=9&&i<13?180:k->horizon;
 c->x=0;c->y=0;c->z=1178;c->aim=160;c->pitch=line-47;
 v->sn=0;v->cs=256;v->dist=222;
 if(layers&1){
  if(i>=13) followWall(c->out,i,line);
  else if(i>=9){
   static const int width[]={39,51,59,64};
   int w=width[i-9];
   for(int y=0;y<180;y++){
    Pixel*dest=c->out+y*320;
    const Pixel*strip=loftPlaster+(y*24/180)*64;
    for(int x=0,u=0;x<320;x++,u+=w)dest[x]=strip[u/320];
   }
  }else blit(c->out,FN_LOFTWALL,48,12,0,0,320,line,0);
  if(i<13&&line<180){
   blit(c->out,SQ_MOSS,64,32,0,line-8,320,10,0);
   landingFloor(c->out,line,k->seam);
  }
 }
 if(layers&2){
  if(k->post>-20&&k->post<335)fnPost(v,k->post-160,0,15,243,FN_BEAM);
  if(k->bar> -50)fnSprite(v,k->bar-160,-5,0,FN_BAR,84,58,77,0);
  if(k->gourd>0){
   BrookCam lens=*c;lens.aim=k->gourd;lens.pitch=line-47;lens.z=0;
   pumpkinBody(&lens,0,0,395,30,0,3);
  }
  if(k->overhead>0){
   if(!i)blit(c->out,FN_THATCH,64,32,0,0,320,k->overhead,0);
   else{
    // Sloping underside. The roof edge recedes towards the vanishing point.
    static const int end[]={159,173,149,137,101,64};
    int e=end[i-7],y=k->overhead;
    c->pitch=-47;
    for(int j=0;j<4;j++){
     int a=-y+21*j,b=a+21;
     sqQuad(v,sqP(v,-160,a,0,0,0),sqP(v,e-160,21*j,0,63,0),
       sqP(v,e-160,21*j+21,0,63,31),sqP(v,-160,b,0,0,31),FN_BEAM,31,0);
    }
   }
  }
  if(i>=16){
   c->pitch=-47;
   int end=k->post+43;
   sqQuad(v,sqP(v,-160,-30,0,0,0),sqP(v,end-160,0,0,63,0),
          sqP(v,end-160,24,0,63,31),sqP(v,-160,8,0,0,31),FN_BEAM,31,0);
  }
 }
 if(layers&4){
  // The runner crosses the depth of the crate after landing.
  if(i>13)followDust(c->out,i);
  if(i>=17)loftLanding(c,f);
  if(k->bottom<=220){
   int dist=60+222*120/k->width;
   v->sn=hiSin(k->angle);v->cs=hiSin(k->angle+16);v->dist=dist;
   c->z=1400-dist;c->aim=k->box;c->y=i<7?64:34;
   c->pitch=k->bottom-47-c->y*222/(dist-60);
   l3Shade(c,0,1340,67);
   sqWalls(v,-60,60,-60,60,0,i>=13?55:63,FN_CRATE,63,63,63);
   if(c->y>63)sqTile(v,-60,60,-60,60,63,63,FN_LID,63,63,63,0);
  }
 }
 if(layers&8){
  if(i<17)loftLanding(c,f);
  if(i==13)followDust(c->out,i);
 }
 v->g=saved;
}
static void landingRoom(SqView*v,int f){landingPass(v,f,15);}
