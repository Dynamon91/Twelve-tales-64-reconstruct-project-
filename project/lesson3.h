#include "lesson3_assets.h"
// Local to this view of the tilled field. World axes X right, Y up, Z forward.
enum { L3_X=46, L3_Z=580, L3_TREE_Z=485 };
static int l3Solid(int x,int z,int h){
 return (abs_i(x+116)<29&&abs_i(z-L3_TREE_Z)<28)||
        (h<74&&abs_i(x-L3_X)<14&&abs_i(z-L3_Z)<14);
}
static void lesson3Step(World*w,u32 pad,u32 edge,int sx,int sy){
 if(w->rest)return;
 if(edge&4096){w->book=!w->book;w->wait=0;return;}
 if(w->book){
  if(edge&16384)w->rest=1;
  if(w->wait<218)w->wait++;
  return;
 }
 ++w->ticks;
 int dx=(pad&512)?-5:(pad&256)?5:clamp(sx/14,-6,6);
 int dz=(pad&1024)?-5:(pad&2048)?5:clamp(sy/14,-6,6);
 if(dx&&dz){dx=dx*4/5;dz=dz*4/5;}
 if(!w->h&&(edge&32768))w->vy=12;
 if(w->vy||w->h){
  w->h+=w->vy--;
  if(w->h<=0)w->h=w->vy=0;
 }
 int x=clamp(w->x+dx,-188,212),z=clamp(w->z+dz,0,660);
 if(!l3Solid(x,w->z,w->h))w->x=x;
 if(!l3Solid(w->x,z,w->h))w->z=z;
 if(dx||dz){
  w->step++;w->idle=0;
  w->face=dx>0?1:dx<0?2:dz>0?3:0;
 }else w->idle=1;
 if(!w->lesson&&w->z>=348&&w->z<=432&&w->x>=59&&w->x<=172&&!w->h)w->lesson=1;
 else if(w->lesson&&w->lesson<4096)w->lesson++;
 if(w->launched&&++w->launched>42)w->launched=0;
 if(w->dash&&++w->dash>23)w->dash=0;
 if(!w->dash&&(pad&8192)&&(edge&4)){
  w->dash=1;
  int ox=w->x-L3_X,oz=w->z-L3_Z;
  if(!w->launched&&ox*ox+oz*oz<=230*230){
   w->launched=1;w->scored++;
  }
 }
}
static int l3Prompt(World*w){
 int t=w->lesson;
 if(w->launched>=6)return 4;
 if(t<19||t>=247)return 0;
 return t<96?1:t<217?2:3;
}
// All parts of the target rotate around a common pivot, preserving depth.
typedef struct {BrookCam *c;int sine,cosine,lift,turn,side,cx,cz;} L3Rig;
static int turnSin,turnCos=256;
static BrookPoint l3Point(L3Rig *r,int x,int y,int z,int u,int v){
 int a=(x*r->turn+z*r->side)/256,d=(z*r->turn-x*r->side)/256;
 int py=71+r->lift+(d*r->sine+(y-71)*r->cosine)/256;
 int pz=r->cz+(d*r->cosine-(y-71)*r->sine)/256;
 if(turnSin){int d0=pz-1400; pz=1400+(d0*turnCos-py*turnSin)/256;py=(py*turnCos+d0*turnSin)/256;}
 return bp(r->c,r->cx+a,py,pz,u,v);
}
static void l3Face(L3Rig*r,BrookPoint a,BrookPoint b,BrookPoint d,BrookPoint e,const Pixel*tex,int mask,int shade){
 if((b.x-a.x)*(e.y-a.y)-(b.y-a.y)*(e.x-a.x)<0)bquad(r->c,a,b,d,e,tex,mask,shade);
}
// Tapered octagonal mesh with a photographic texture projected over the facets.
static void l3Ring(L3Rig*r,int y,int Y,int rad,int upper,int v,int V,const Pixel *tex,int mask){
 static const short X[]={-256,-181,0,181,256,181,0,-181,-256};
 static const short Z[]={0,-181,-256,-181,0,181,256,181,0};
 for(int i=0;i<8;i++){
  int x=X[i]*rad/256,z=Z[i]*rad/256,a=X[i+1]*rad/256,b=Z[i+1]*rad/256;
  int p=X[i]*upper/256,q=Z[i]*upper/256,m=X[i+1]*upper/256,n=Z[i+1]*upper/256;
  int u=(X[i]+256)*63/512,U=(X[i+1]+256)*63/512;
  l3Face(r,l3Point(r,x,y,z,u,v),l3Point(r,a,y,b,U,v),l3Point(r,m,Y,n,U,V),l3Point(r,p,Y,q,u,V),tex,mask,i==0||i>4);
 }
}
static void l3Arm(L3Rig*r,int side,int start,int end,int lo,int hi,int rise,const Pixel *tex){
 int a=start*side,b=end*side;
 static const int yz[][2]={{-1,-1},{1,-1},{1,1},{-1,1},{-1,-1}};
 for(int j=0;j<4;j++){
  int i=side<0?4-j:j,k=i+side;
  l3Face(r,l3Point(r,a,83+yz[i][0]*lo,yz[i][1]*lo,0,31),
   l3Point(r,b,83+rise+yz[i][0]*hi,yz[i][1]*hi,63,31),
   l3Point(r,b,83+rise+yz[k][0]*hi,yz[k][1]*hi,63,0),
   l3Point(r,a,83+yz[k][0]*lo,yz[k][1]*lo,0,0),tex,31,j==3);
 }
}
static void l3Shade(BrookCam*c,int x,int z,int radius){
 int d=z-c->z;
 int cx=c->aim+(x-c->x)*222/d,cy=47+c->pitch+c->y*222/d;
 int rx=radius*222/d,ry=rx/4+1;
 for(int y=-ry;y<=ry;y++){
  int row=cy+y;
  if((unsigned)row>=180)continue;
  int i=rx;
  while(i>0&&i*i*ry*ry+y*y*rx*rx>rx*rx*ry*ry)--i;
  for(int j=clamp(cx-i,0,320);j<cx+i&&j<320;j++){
   Pixel *p=c->out+row*320+j;
   *p=((*p>>1)&0x7bde)|1;
  }
 }
}
static void l3Target(World*w,BrookCam*c){
 static const short sin32[]={0,50,98,142,181,213,237,251,256,251,237,213,181,142,98,50,0,-50,-98,-142,-181,-213,-237,-251,-256,-251,-237,-213,-181,-142,-98,-50};
 int t=w->launched,k=t<7?0:clamp((t-7)*32/20,0,32);
 int a=t<16?0:t-16;
 int spin=(w->ticks/18)%12;
 int yaw=w->lesson&&spin<5&&!t?-4:w->lesson?0:-2;
 L3Rig rig={c,sin32[k&31],sin32[(k+8)&31],a*(26-a),sin32[(yaw+8)&31],sin32[(yaw+32)&31],L3_X,L3_Z};
 L3Rig*r=&rig;
 l3Shade(c,L3_X,L3_Z,39);
 l3Ring(r,0,54,5,3,31,0,L3_POST,31);
 l3Ring(r,88,107,4,5,31,0,L3_POST,31);
 for(int i=-1;i<=1;i+=2){
  int rise=(t>0&&t<9)?10:abs_i(w->ticks%40-20)/3-2;
  l3Arm(r,i,46,73,4,5,rise,L3_POST);
  l3Arm(r,i,6,56,4,12,rise,L3_SLEEVE);
 }
 l3Ring(r,39,89,23,11,63,0,L3_BUTTONS,63);
 l3Ring(r,39,38,23,1,31,0,L3_COAT,31);
 l3Ring(r,89,90,11,1,31,0,L3_COAT,31);
 l3Ring(r,91,99,5,19,47,40,L3_FRONT,63);
 const Pixel*face=yaw<0?L3_PROFILE:L3_FRONT;
 l3Ring(r,99,115,19,27,40,22,face,63);
 l3Ring(r,115,132,27,17,22,4,face,63);
 l3Ring(r,132,135,17,2,4,0,face,63);
 l3Ring(r,134,144,3,4,12,0,L3_LEAF,15);
}
static void l3Trunk(BrookCam*c){
 L3Rig r={c,0,256,0,256,0,-116,L3_TREE_Z};
 l3Shade(c,-116,L3_TREE_Z,44);
 l3Arm(&r,-1,16,65,6,3,7,L3_BARK);
 l3Ring(&r,0,18,38,28,31,0,L3_BARK,31);
 l3Ring(&r,18,47,28,27,31,0,L3_BARK,31);
 l3Ring(&r,47,96,27,29,31,0,L3_BROW,31);
 l3Ring(&r,96,98,29,1,31,0,L3_BARK,31);
 r.cx-=19;
 l3Ring(&r,94,113,9,3,25,0,L3_BARK,31);
 r.cx+=38;
 l3Ring(&r,94,109,8,2,22,0,L3_BARK,31);
}
static void l3Fruit(BrookCam*c,int x,int z){
 if(z-c->z<82)return;
 L3Rig r={c,0,256,0,256,0,x,z};
 l3Shade(c,x,z,19);
 l3Ring(&r,0,11,9,16,31,16,L3_FRUIT,31);
 l3Ring(&r,11,24,16,8,16,0,L3_FRUIT,31);
 l3Ring(&r,24,31,3,2,14,0,L3_LEAF,15);
}
static int l3Border(int z){
 if(z<430)return 94;
 if(z<555)return 94-(z-430)/2;
 return 32+(z-555)/8;
}
static __attribute__((optimize("O2"))) void l3Ground(BrookCam*c,int reverse){
 int horizon=47+c->pitch;
 for(int y=horizon+16;y<180;y++){
  int d=222*c->y/(y-horizon),z=c->z+d;
  int dx=d*1024/222,x=c->x*1024-dx*c->aim;
  int first=clamp((-217*1024-x)/dx,0,320),last=clamp((l3Border(z)*1024-x)/dx,0,320);
  if(reverse)last=clamp(((32+(z-L3_Z))*1024-x)/dx,0,320);
  const Pixel *green=L3_GREEN+64*((z/8)&63);
  const Pixel *soil=L3_DIRT+64*((z/3)&31);
  Pixel *dst=c->out+320*y;
  if((c->z<44&&(c->t<17||(c->t>27&&c->t<89)))||z<290||z>655||(reverse&&z>580))last=0;
  for(int j=0;j<320;j++,x+=dx){
   dst[j]=(j>=first&&j<last)?soil[(x>>11)&63]:green[(x>>13)&63];
  }
 }
}
static void l3Bubble(Pixel*out,int mode){
 int cx=190,cy=24,rx=66,ry=24;
 for(int y=0;y<48;y++){
  int half=rx;
  while(half>0&&half*half*ry*ry+(y-cy)*(y-cy)*rx*rx>rx*rx*ry*ry)--half;
  Pixel *p=out+y*320+cx-half;
  for(int x=0;x<2*half;x++){
   Pixel q=p[x];p[x]=((q>>1)&0x7bde)+0x2109;
  }
 }
 if(mode==1)blit(out,L3_TITLE,69,30,cx-35,9,69,30,0);
 if(mode==2)blit(out,L3_KEY,82,24,cx-41,12,82,24,0);
 if(mode==3)blit(out,L3_HIT,60,20,cx-30,14,60,20,0);
 if(mode==4)blit(out,L3_JUMP,80,35,cx-40,7,80,35,0);
}
static void l3Hero(World*w,BrookCam*c){
 int flip=w->face==1;
 int x=w->x,z=w->z,h=w->h;
 l3Shade(c,x,z,18);
 if(w->dash){
  int t=w->dash;
  if(t<8)brookSprite(c,x,h,z,L3_FIRST,50,46,48,flip);
  else if(t<14)brookSprite(c,x,h+4,z,L3_SPIN,44,46,43,flip);
  else brookSprite(c,x,h+t*(24-t)/24,z,L3_DODGE,64,46,57,flip);
 }else if(h){
  if(w->vy>=0)brookSprite(c,x,h,z,L3_AIR,40,56,31,flip);
  else brookSprite(c,x,h,z,L3_GLIDE,48,36,50,flip);
 }else if(w->idle&&w->lesson)brookSprite(c,x,0,z,L3_REST,38,54,32,0);
 else if(w->idle)brookSprite(c,x,0,z,L3_SIDE,82,42,71,flip);
 else if(w->face==3)brookSprite(c,x,(w->step/3)%2,z,L3_AWAY,44,48,38,(w->step/5)%2);
 else if(w->face==0)brookSprite(c,x,(w->step/3)%2,z,L3_TURN,64,48,50,(w->step/5)%2);
 else if((w->step/4)%2)brookSprite(c,x,2,z,L3_RUN,76,44,65,flip);
 else brookSprite(c,x,0,z,L3_BERRI,52,48,43,flip);
}
static void lesson3View(World*w,Pixel*out){
 int t=w->ticks;
 int look=(!w->lesson&&w->z<392),turn=look&&t>27&&t<89;
 int pan=turn?clamp(74-abs_i(t-57)*3,0,74):0;
 int pitch=look?-7:clamp((w->z-290)/6,0,31);
 if(w->lesson)pitch=19;
 else if(w->z>490)pitch+=w->h/3;
 int d=216+clamp((w->z-550)/2,0,54);
 BrookCam c={out,w->x-pan,72-pitch/2+w->h/3,w->z-d,t,160+(w->lesson?28:0),pitch};
 int wsky=392,shift=clamp(36+w->x/6-pan/3,0,72);
 if(look&&t>=17){
  if(turn)blit(out,L3_MILL,208,44,-shift,0,wsky,60,0);
  else blit(out,L3_FIELD,208,64,-shift,0,wsky,58,0);
 }else blit(out,L3_HILL,208,80,-shift,0,wsky,132,0);
 int reverse=w->lesson||w->z>540||(w->z>300&&w->face==0);
 l3Ground(&c,reverse);
 int hero=0,post=0;
 if(look&&t>=70)brookSprite(&c,-422,0,726,L3_BARN,88,32,396,0);
 for(int i=8;i>=0;i--){
  int z=318+57*i;
  if(!hero&&w->z>z&&w->z>L3_Z){l3Hero(w,&c);hero=1;}
  if(!post&&L3_Z>z&&(!look||(t>=17&&t<37))){l3Target(w,&c);post=1;}
  if(!hero&&w->z>z){l3Hero(w,&c);hero=1;}
  if(look&&(t<17||turn))continue;
  if(reverse&&w->z>290){
   if(i==4)brookSprite(&c,-120,0,z,L3_SHOOT,22,26,23,0);
   continue;
  }
  if(i==3&&w->z<473)l3Trunk(&c);
  if(i>5)continue;
  if(i==5||i==4||i==1)l3Fruit(&c,i==5?35:-190,z);
  for(int x=-168;x<l3Border(z)-10;x+=70)brookSprite(&c,x,0,z,L3_SHOOT,22,26,22,0);
 }
 if(!hero)l3Hero(w,&c);
 int bee=t%342;
 if(bee>101&&bee<275&&!w->lesson)brookSprite(&c,295-(bee-101)*4,79+abs_i(bee%44-22),w->z+97,L3_BEE,52,28,58,0);
 if(w->lesson>92&&w->lesson<201)brookSprite(&c,w->x-245,32+abs_i(t%32-16),w->z+54,L3_BEE,52,28,67,0);
 int prompt=l3Prompt(w);
 if(prompt)l3Bubble(out,prompt);
}
