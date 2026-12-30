// Local bank coordinates. Only the lowest acorn has a confirmed pickup.
static int beach(int x){return 320+clamp(x,-240,240)/8;}
static int streamEdge(int x){return 470-abs_i(clamp(x,-180,180))/7;}
static void shoreStep(World*w,u32 p,u32 e,int sx,int sy){
 int dx=(p&256)?6:(p&512)?-6:sx/14;
 int dz=(p&2048)?6:(p&1024)?-6:sy/14;
 ++w->ticks;
 if(w->flash)--w->flash;
 if(w->hit)--w->hit;
 if(dx||dz){w->face=dx>0?1:dx<0?2:0;w->step++;}
 if(!w->h&&(e&32768))w->vy=w->swam?16:14;
 if(w->h||w->vy){
  w->h+=w->vy;w->vy-=2;
  if(w->h<=0)w->h=w->vy=0;
 }
 if(w->swam&&!w->h){dx/=2;dz/=2;}
 w->x=clamp(w->x+dx,-145,145);
 w->z=clamp(w->z+dz,265,w->swam&&!w->h?beach(w->x)-1:w->h?548:523);
 w->swam=w->z<beach(w->x)&&!w->h;
 if(!w->nuts&&abs_i(w->x)<=22&&w->z>=520&&w->h>0&&w->h<=46){
  w->nuts=1;w->flash=16;w->hit=74;
 }
 w->cz=w->z-248;w->cx=w->x;
}
static void shoreView(World*w,Pixel*out){
 int cam=w->cz,t=w->ticks;
 // Intersect camera rays with a flat bank or a slope rising 3/4 per z.
 for(int y=0;y<180;y++){
  int d=y>26?30000/(y-26):2000;
  if(d+cam>520)d=(30000+180*(520-cam))/(y+154);
  int z=d+cam;
  if(z>670){
   for(int i=0;i<320;i++)out[y*320+i]=ROUTE[40960+256*(y*15/35)+128+(i-160)*3/5+w->x/6];
   continue;
  }
  int v=z&127,vw=(z+t/3)&127,vs=z&255;
  const Pixel*water=ROUTE+16384+128*(vw<64?vw:127-vw);
  const Pixel*land=ROUTE+128*(v<64?v:127-v);
  const Pixel*rock=ROUTE+24576+128*(vs<128?vs:255-vs);
  for(int i=0;i<320;i++){
   int a=w->x+(i-160)*d/240;
   const Pixel*line=rock;
   if(z<520){
    if(z<beach(a)||z>=streamEdge(a))line=water;
    else if(z<beach(a)+48+abs_i(a)/11)line=land+8192;
    else line=land;
   }else if(z<523+abs_i(a)/18)line=land;
   int u=(a+(line==water?abs_i(t%24-12):0))&255;
   out[y*320+i]=line[u<128?u:255-u];
  }
 }
 for(int n=2;n>=w->nuts;n--){
  int z=534+44*n,d=z-cam,size=6300/d;
  int y=26+(30000-180*(z-520))/d;
  blit(out,ROUTE+48416,24,28,160-240*w->x/d-size/2,y-size-abs_i(t%20-10)/3,size,size,0);
 }
 int d=425-cam,size=13500/d;
 blit(out,ROUTE+45056,56,60,160+240*(-75-w->x)/d-size/2,26+30000/d-size,size,size,0);
 int y=147-w->h;
 if(w->swam||(!w->h&&w->z>=streamEdge(w->x)&&w->z<520)){
  for(int i=-24;i<=24;i++)for(int s=-1;s<=1;s+=2)
   out[(146+s*(576-i*i)/96)*320+160+i]=0xcfff;
 }
 if(w->swam)blit(out,ROUTE+60768,40,32,140,119,40,32,w->face==2);
 else if(w->h)blit(out,ROUTE+54688,40,56,143,y-47,34,48,w->face==2);
 else if(w->face==1)blit(out,ROUTE+49088,80,48,107,y-37,64,38,0);
 else if(w->face==2)blit(out,ROUTE+56928,64,60,141,y-40,44,41,0);
 else blit(out,ROUTE+52928,40,44,140,y-42+((w->step/4)&1)*3,40,44,0);
 if(w->flash){
  int r=18-w->flash;
  for(int k=-1;k<=1;k+=2)for(int j=-1;j<=1;j+=2){
   int p=(y-16+k*r)*320+160+j*r;
   for(int a=-3;a<=3;a++)out[p+a]=out[p+320*a]=0xffed;
  }
 }
 if(w->hit)blit(out,ROUTE+62048,72,56,12,6,72,56,0);
}
