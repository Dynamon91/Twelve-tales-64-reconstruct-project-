// Incline rises one unit per six along z. Project each scanline onto it.
static void millView(World*w,Pixel*out){
 int cam=w->cz,base=projY(w,40,510),width=clamp(228000/(510-cam),460,525);
 blit(out,ROUTE,256,96,160-width/2-w->cx-width/8,0,width,base,0);
 for(int y=base;y<180;y++){
  int d=(35376-40*cam)/(y-31),z=d+cam;
  for(int x=0;x<320;x++){
   int u=w->cx+(x-160)*d/240,a=abs_i(u),v=z&63;
   Pixel p;
   if(a<56)p=ROUTE[24576+96*v+(u+56)*6/7];
   else if(a<72&&z<430)p=ROUTE[30720+32*v+2*(a-56)];
   else if(z<341)p=ROUTE[46720+64*((340-z)/3)+(a-72)/2];
   else {int s=(a-56)&255,t=((510-z)*3/8)&127;
    p=ROUTE[32768+128*(t<64?t:127-t)+(s<128?s:255-s)];}
   out[y*320+x]=p;
  }
 }
 for(int i=-1;i<=1;i+=2){
  for(int k=0;k<2;k++){
   int z=493-43*k,h=13800/(z-cam);
   blit(out,ROUTE+40960,48,40,projX(w,i*(87+25*k),z)-h/2,projY(w,(z-270)/6,z)-h*3/4,h,h*5/6,i<0);
  }
 }
 int x=projX(w,w->x,w->z),y=projY(w,surface(w),w->z),d=w->z-cam,h=15600/d;
 for(int j=-2;j<=2;j++)for(int i=-12+j*j;i<=12-j*j;i++){
  Pixel *p=out+(y+j)*320+x+i;
  *p=((*p&0xf7bc)>>1)|1;
 }
 y-=w->h*240/d;
 if(w->h)blit(out,TRAIL+7*3584,64,56,x-h/2,y-h,h,h,0);
 else if(w->face==1)blit(out,ROUTE+42880,32,60,x-h/4,y-h,h/2,h,w->step>30);
 else blit(out,ROUTE+44800,40,48,x-h*5/12,y-h,h*5/6,h,w->face==2);
}
