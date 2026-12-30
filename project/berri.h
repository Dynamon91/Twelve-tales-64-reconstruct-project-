// Three camera directions, using the route and trail banks only in mode 19.
static __attribute__((optimize("Os"))) void berriView(World*w,Pixel*out){
 int cam=w->angle,base=105+w->cz/5;
 int x=w->x,z=w->z-372;
 if(cam){int t=x;x=cam==1?-z:z;z=cam==1?t:-t;}
 blit(out,ROUTE+cam*35200,320,110,-20-x/8,0,360,base,0);
 for(int j=base;j<180;j++){
  int d=24576/(j-71);
  int row=j-base+((z+120)/5);
  const Pixel *line=ROUTE+105600+128*(row>95?190-row:row);
  int u=65536+256*x-160*d;
  for(int i=0;i<320;i++,u+=d){
   int a=(u>>10)&255;
   out[j*320+i]=line[a<128?a:255-a];
  }
 }
 if(cam==0){
  int fy=base+16+z/10;
  blit(out,TRAIL+59392,48,32,30-x/5,fy,31,20,0);
  blit(out,TRAIL+59392,48,32,53-x/4,fy+8,26,17,1);
 }
 int vx=w->vx,vz=w->vz;
 if(cam){int t=vx;vx=cam==1?-vz:vz;vz=cam==1?t:-t;}
 int pose=0,flip=0;
 if(abs_i(vx)>abs_i(vz)){pose=3+(w->step/10&1);flip=(pose==3)==(vx>0);}
 else if(vz<0)pose=5;
 else if(vz>0)pose=1+(w->step/8&1);
 if(w->h)pose=6+(w->vy<0);
 int depth=372+z-w->cz,foot=71+24576/depth;
 int h=15800/depth,b=pose==5?h*4/5:h*3/2;
 int px=160+210*x/depth;
 for(int y=-2;y<=2;y++)for(int i=-10+y*y;i<=10-y*y;i++){
  Pixel *q=out+(foot+y)*320+px+i;
  *q=((*q&0xf7bc)>>1)|1;
 }
 if(!pose)b=h*19/10;
 blit(out,TRAIL+pose*3584,64,56,px-b/2,foot-h-w->h*240/depth,b,h,flip);
 if(w->hint<3)blit(out,TRAIL+28672+10240*w->hint,128,80,96,7,128,74,0);
}
