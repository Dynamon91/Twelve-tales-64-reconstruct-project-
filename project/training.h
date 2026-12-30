static void chargeStep(World*w,u32 pad,u32 edge,int*mx,int*mz){
 if(w->rest)--w->rest;
 if(w->knock)--w->knock;
 if(!w->rest&&!w->h&&(pad&0x2002)==0x2002&&(edge&0x2002)){
  w->dash=11;w->rest=27;
  w->dirX=*mx;w->dirZ=*mz;
  if(!*mx&&!*mz)w->dirX=w->face==2?6:-6;
 }
 if(w->dash){
  --w->dash;
  w->vx=*mx=w->dirX*2;w->vz=*mz=w->dirZ*2;
 }
}
static void trainingView(World*w,Pixel*out){
 int cx=w->cx,cz=w->cz;
 w->cx+=w->pan;w->cz+=w->look?40:w->zoom;
 int base=89+w->cz/10+w->tilt;
 if(w->night)blit(out,ROUTE+97568,256,74,-54-w->cx/2,0,428,base,0);
 else
 blit(out,ROUTE,320,88,-54-w->cx/2,0,428,base,0);
 for(int j=base;j<180;j++){
  int d=24576/(j-71-w->tilt),v=(d+w->cz)/3%190;
  const Pixel *line=ROUTE+28160+(v<96?v:190-v)*128;
  for(int x=0,u=65536+w->cx*210-160*d/2;x<320;x++,u+=d/2){
   int a=((unsigned)u>>10)&255;
   out[j*320+x]=line[a<128?a:255-a];
  }
 }
 if(w->night)for(int i=base*320;i<57600;i++)out[i]=((out[i]&0xf7bc)>>1)|1;
 if(!w->night)blit(out,ROUTE+40448,96,96,projX(w,115,465)-40,w->tilt+projY(w,0,465)-81,84,86,0);
 for(int k=-2;k<=2;k++){
  int z=k%2?275:438;
  blit(out,ROUTE+62592,32,40,projX(w,k*66,z)-8,w->tilt+projY(w,0,z)-18,16,20,0);
 }
 int phase=abs_i(w->ticks%30-15);
 if(!w->night)blit(out,ROUTE+63872,72,48,projX(w,-100,430)-24,51+w->tilt+phase/2,55,37,phase>7);
 int d=w->z-w->cz,h=15000/d,x=projX(w,w->x,w->z),y=w->tilt+projY(w,0,w->z);
 int bounce=w->knock*(32-w->knock)/6;
 int bx=projX(w,w->target,357),by=w->tilt+projY(w,0,357);
 for(int pass=0;pass<2;pass++){
  if((w->z<=442)==(pass==0)){
   int ht=30000/(442-w->cz);
   blit(out,ROUTE+70784,64,80,projX(w,-50,442)-ht/4,w->tilt+projY(w,0,442)-ht,ht*4/5,ht,0);
  }
  if(w->night){
   int fx=w->called?w->friendX:43,fz=w->called?w->friendZ:396;
   int ht=17000/(fz-w->cz);
   if((w->z<=fz)==(pass==0))blit(out,ROUTE+75904,40,52,projX(w,fx,fz)-ht*2/5,w->tilt+projY(w,0,fz)-ht-phase/5,ht*4/5,ht,fx<w->x);
  }
  if((w->z<=357)==(pass==0))blit(out,ROUTE+49664,48,40,bx-20,by-32-bounce,40,34,0);
  if(pass)break;
  int flip=w->face==2;
  for(int j=-2;j<=2;j++)for(int i=-12+j*j;i<=12-j*j;i++){
   if((unsigned)(x+i)>=320||(unsigned)(y+j)>=180)continue;
   Pixel *p=out+(y+j)*320+x+i;
   *p=((*p&0xf7bc)>>1)|1;
  }
  if(w->dash||w->rest>12){
   blit(out,ROUTE+54656,32,24,x+(flip?-50:27),y-17,24,17,flip);
   blit(out,ROUTE+51584,64,48,x-35,y-45,70,45,flip);
  }else{
   int pose=w->h?7:w->vz>0?1:w->vz<0?5:3;
   if(pose==3)blit(out,ROUTE+67328,72,48,x-(flip?11:5)*h/10,y-h,h*3/2,h,flip);
   else blit(out,TRAIL+pose*3584,64,56,x-h*3/4,y-h-w->h*240/d,h*3/2,h,flip);
  }
 }
 w->cx=cx;w->cz=cz;
 if(w->look)blit(out,ROUTE+86048,128,48,96,5,128,48,0);
 else if(w->night&&!w->called)blit(out,ROUTE+77984,144,56,88,3,144,56,0);
 else if(w->wide)blit(out,ROUTE+92192,112,48,104,4,112,48,0);
 else if(!w->scored)blit(out,ROUTE+55424,112,64,0,7,112,58,0);
}
