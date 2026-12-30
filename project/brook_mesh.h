// Fixed-point, painter-ordered textured quadrilaterals for a forward-facing
// camera. Cross sections at constant z let us clip before projecting. UVs
// interpolate affinely over each short strip. All textures here are 64 wide.
typedef struct {Pixel *out;int x,y,z,t,aim,pitch;} BrookCam;
typedef struct {int x,y,u,v;} BrookPoint;
typedef struct {int x,u,v,dx,du,dv;} BrookEdge;
static BrookPoint bp(const BrookCam *c,int x,int y,int z,int u,int v){
 int d=z-c->z;
 return (BrookPoint){c->aim+(x-c->x)*222/d,47+c->pitch+(c->y-y)*222/d,u,v};
}
static BrookEdge be(BrookPoint a,BrookPoint b,int y){
 int h=b.y-a.y;
 int dx=(b.x-a.x)*1024/h,du=(b.u-a.u)*1024/h,dv=(b.v-a.v)*1024/h;
 return (BrookEdge){1024*a.x+(y-a.y)*dx,1024*a.u+(y-a.y)*du,1024*a.v+(y-a.y)*dv,dx,du,dv};
}
static void badvance(BrookEdge *e){
 e->x+=e->dx;e->u+=e->du;e->v+=e->dv;
}
static __attribute__((noinline,optimize("O2"))) void bquad(BrookCam*c,BrookPoint a,BrookPoint b,BrookPoint d,BrookPoint e,const Pixel*tex,int mask,int shade){
 BrookPoint *p[4]={&a,&b,&d,&e};
 int top=180,bottom=0,l=320,r=0;
 for(int i=0;i<4;i++){
  if(p[i]->y<top)top=p[i]->y;
  if(p[i]->y>bottom)bottom=p[i]->y;
  if(p[i]->x<l)l=p[i]->x;
  if(p[i]->x>r)r=p[i]->x;
 }
 if(l>=320||r<=0||bottom<=0)return;
 if(top<0)top=0;
 if(bottom>180)bottom=180;
 while(top<bottom){
  int end=bottom,n=0;
  BrookEdge edges[2];
  for(int i=0;i<4;i++){
   BrookPoint f=*p[i],g=*p[(i+1)&3];
   if(f.y>top&&f.y<end)end=f.y;
   if((f.y>top)!=(g.y>top)&&n<2)edges[n++]=be(f,g,top);
  }
  if(n<2){top=end;continue;}
  BrookEdge *left=edges,*right=edges+1;
  for(;top<end;top++){
   if(left->x>right->x){BrookEdge *tmp=left;left=right;right=tmp;}
   int i=(left->x+512)>>10,j=(right->x+512)>>10;
   if(i<j&&i<320&&j>0){
    int u=left->u,v=left->v,du=(right->u-u)/(j-i),dv=(right->v-v)/(j-i);
    if(i<0){u-=i*du;v-=i*dv;i=0;}
    if(j>320)j=320;
    Pixel *out=c->out+top*320;
    for(;i<j;i++,u+=du,v+=dv){
     Pixel q=tex[((v>>10)&mask)*64+((u>>10)&63)];
     if(shade)q=((q>>1)&0x7bde)|1;
     out[i]=q;
    }
   }
   badvance(left);badvance(right);
  }
 }
}
// A ribbon links two arbitrary segments across consecutive depth planes.
static void ribbon(BrookCam*c,int z,int far,int x,int h,int y,int k,int X,int H,int Y,int K,const Pixel *tex,int width,int v,int V,int mask,int shade){
 bquad(c,bp(c,x,h,z,0,v),bp(c,y,k,z,width,v),bp(c,Y,K,far,width,V),bp(c,X,H,far,0,V),tex,mask,shade);
}
// Front of a bridge or masonry block.
static void facade(BrookCam*c,int z,int x,int y,int l,int r,int height,const Pixel*tex,int mask){
 bquad(c,bp(c,x,l,z,0,mask),bp(c,y,r,z,(y-x)/2,mask),
       bp(c,y,r+height,z,(y-x)/2,0),bp(c,x,l+height,z,0,0),tex,mask,0);
}
static void brookSprite(BrookCam*c,int x,int h,int z,const Pixel *a,int tw,int th,int size,int flip){
 int d=z-c->z;
 if(d<80)return;
 int w=size*222/d;
 if(!w)return;
 int ht=w*th/tw;
 if(!ht)return;
 int i=c->aim+222*(x-c->x)/d-w/2,j=47+c->pitch+222*(c->y-h)/d;
 if(i<320&&i+w>0&&j>=0&&j-ht<180)blit(c->out,a,tw,th,i,j-ht,w,ht,flip);
}
