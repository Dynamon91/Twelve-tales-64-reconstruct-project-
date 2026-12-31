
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
 {183,0,-94,-41,327,-100,315,144,1,18}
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
static void landingRoom(SqView*v,int f){
 int i=loftPhase(f);
 const signed char*o=landingOffsets[i];
 LoftView view=loftViews[i];
 view.horizon+=o[0];view.seam+=o[1];view.box+=o[2];view.bottom+=o[3];
 view.width+=o[4];view.angle+=o[5];view.overhead+=o[6];view.post+=o[7];
 view.bar+=o[8];view.gourd+=o[8];
 const LoftView*k=&view;
 Shoal local=*v->g,*saved=v->g;
 local.x=local.z=0;v->g=&local;
 BrookCam*c=&v->c;
 int line=i>=9?180:k->horizon;
 c->x=0;c->y=0;c->z=1178;c->aim=160;c->pitch=line-47;
 v->sn=0;v->cs=256;v->dist=222;
 if(i>=9){
  static const int width[]={39,51,59,64};
  int w=width[i-9];
  for(int y=0;y<180;y++){
   Pixel*dest=c->out+y*320;
   const Pixel*strip=loftPlaster+(y*24/180)*64;
   for(int x=0,u=0;x<320;x++,u+=w)dest[x]=strip[u/320];
  }
 }else blit(c->out,FN_LOFTWALL,48,12,0,0,320,line,0);
 if(line<180){
  blit(c->out,SQ_MOSS,64,32,0,line-8,320,10,0);
  landingFloor(c->out,line,k->seam);
 }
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
 if(k->bottom<=220){
  int dist=60+222*120/k->width;
  v->sn=hiSin(k->angle);v->cs=hiSin(k->angle+16);v->dist=dist;
  c->z=1400-dist;c->aim=k->box;c->y=i<7?64:34;
  c->pitch=k->bottom-47-c->y*222/(dist-60);
  l3Shade(c,0,1340,67);
  sqWalls(v,-60,60,-60,60,0,63,FN_CRATE,63,63,63);
  if(c->y>63)sqTile(v,-60,60,-60,60,63,63,FN_LID,63,63,63,0);
 }
 loftLanding(c,f);
 v->g=saved;
}
