// Timeline in 30 Hz steps. The first launch falls short. The second can loop.
static int ridgeSample(World*w){
 int t=w->ridgeTime-1;
 if(t<2136)return t/12;
 if(t<2902)return 178+(t-2136)*5/48;
 return 258+(t-2902)*5/24;
}
static void ridgeStep(World*w,u32 edge){
 if((edge&16)&&w->ridgeTime<2137){w->ridgeTime=2137;return;}
 if((edge&32768)&&w->ridgeTime>=2005)w->release=1;
 if(++w->ridgeTime==2903&&!w->release)w->ridgeTime=2865;
 if(w->ridgeTime>3056)w->ridgeTime=0;
}
static void ridgeView(World*w,Pixel*out){
 blit(out,ROUTE,320,112,-40-w->cx,0,400,180,0);
 // Intersect each camera ray with the ridge plane or either pitched face.
 for(int y=110;y<180;y++){
  int row=y-71,dist=24576/row;
  for(int x=0;x<320;x++){
   int u=x-160,d=dist,xx=w->cx+u*d/240,offset=35840;
   if(abs_i(xx)>52){
    int sign=xx<0?-1:1,den=2*row-sign*u;
    if(den<=0)continue;
    d=(49152+240*(sign*w->cx-52))/den;
    xx=w->cx+u*d/240;offset+=9216;
   }
   if(d+w->cz>545)continue;
   int a=abs_i(xx+48)%190,b=(d+w->cz)%190;
   out[y*320+x]=ROUTE[offset+(b>95?190-b:b)*96+(a>95?190-a:a)];
  }
 }
 int x=projX(w,w->x,w->z),y=projY(w,0,w->z),d=w->z-w->cz,h=18000/d;
 for(int j=-2;j<=2;j++)for(int i=-12+j*j;i<=12-j*j;i++){
  Pixel *p=out+(y+j)*320+x+i;
  *p=((*p&0xf7bc)>>1)|1;
 }
 for(int pass=0;pass<2;pass++){
  if(!w->collected&&((w->z<=303)==(pass==0))){
   int size=11000/(303-w->cz);
   blit(out,ROUTE+54272,56,56,projX(w,20,303)-size/2,projY(w,20,303)-size-7,size,size,0);
  }
  if(pass)break;
  int pose=w->h?7:w->face==1?1:w->face==0?5:3;
  if(w->h)blit(out,ROUTE+59072,56,60,x-h/2,y-h-w->h*240/d,h,h,0);
  else if(!w->face)blit(out,ROUTE+57408,32,52,x-h*5/16,y-h,h*5/8,h,0);
  else blit(out,TRAIL+pose*3584,64,56,x-h/2,y-h-w->h*240/d,h*8/7,h,w->face==2);
 }
}
