// Shared texture bank. Loaded only on direct barn entry.
static void barnView(World*w,Pixel*out,const Pixel*a){
 int inside=w->level==17,base=projY(w,0,530),cx=projX(w,0,530);
 if(inside)room(w,out,a);
 else for(int y=base;y<180;y++){
  int d=24576/(y-71),z=d+w->cz;
  int stone=z>414,tw=stone?64:96;
  const Pixel *row=TRAIL+(stone?76736:61504)+tw*(stone?clamp((530-z)*16/116,0,15):clamp((414-z)*48/240,0,47));
  for(int x=0;x<320;x++)out[y*320+x]=row[clamp(tw/2+((x-160)*d/240+w->cx)*tw/720,0,tw-1)];
 }
 int width=204000/(530-w->cz);
 blit(out,TRAIL+inside*27648,288,96,cx-width/2,0,width,base,0);
 if(inside)blit(out,TRAIL+66112,96,64,cx-35,projY(w,0,487)-44,70,44,0);
}
static __attribute__((optimize("Os"))) void barnProps(World*w,Pixel*out,const Pixel*a,int behind){
 if(w->level==16){
  if(!w->heal&&((392>=w->z)==behind)){
   int s=(w->defeated?8700:19200)/(392-w->cz),x=projX(w,-25,392);
   int y=projY(w,0,392)-s;
   if(w->defeated)blit(out,TRAIL+59904,40,40,x-s/2,y,s,s,0);
   else blit(out,TRAIL+55296,72,64,x-s/2,y+abs_i(w->ticks%24-12)/4,s,s,0);
  }
  if(!behind&&w->flash)blit(out,TRAIL+72256,80,56,70,16,80,56,0);
 }else if(w->level==17&&((w->z<=421)==behind)){
  for(int sign=-1;sign<=1;sign+=2){
   if(sign>0&&w->pump)continue;
   int c=sign*84,l=projX(w,c-39,345),r=projX(w,c+39,345);
   int t=projY(w,36,345),b=projY(w,0,345);
   int near=projX(w,sign*45,345),far=projX(w,sign*45,421);
   for(int x=far;x!=near;x+=sign){
    int z=clamp(w->cz+(sign*45-w->cx)*240/(x-160),345,421);
    int top=projY(w,36,z),bot=projY(w,0,z);
    for(int y=top;y<bot;y++)out[y*320+x]=a[BOX+4096+64*((y-top)*64/(bot-top))+(421-z)*63/76];
   }
   for(int y=projY(w,36,421);y<t;y++){
    int z=clamp(w->cz+15936/(y-71),345,421);
    span(out+y*320,projX(w,c-39,z),projX(w,c+39,z),a+BOX+8192+64*((421-z)*63/76));
   }
   for(int y=t;y<b;y++)span(out+y*320,l,r,a+BOX+64*((y-t)*64/(b-t)));
   if(!(w->loot&(sign+3)/2))blit(out,a+NUT,32,32,projX(w,c,383)-9,projY(w,36,383)-20,18,18,0);
  }
 }
}
// Fixed overhead view of the four observed runs. Camera-relative axes.
static int loftX(int x){return 160+x*6/5;}
static int loftY(int z){return 155-(z-265)/4;}
static __attribute__((optimize("Os"))) void loftView(World*w,Pixel*out,const Pixel*a){
 const Pixel *wood=ROUTE+38720;
 room(w,out,a);
 blit(out,ROUTE,320,104,0,0,320,104,0);
 blit(out,ROUTE+33280,80,68,124,0,72,65,0);
 for(int k=0;k<2;k++)blit(out,ROUTE+43840,320,64,k?251:0,0,69,99,k);
 for(int y=0;y<2;y++){
  int row=y?141:99;
  for(int j=0;j<10;j++){
   blit(out,wood,64,32,15+29*j,row,29,17,j&1);
   blit(out,wood+4096,64,16,15+29*j,row+17,29,8,0);
  }
 }
 for(int k=0;k<2;k++)for(int j=0;j<3;j++)
  blit(out,wood+2048,64,32,k?250:15,100+j*19,55,19,k);
 for(int k=0;k<3;k++)if(!(w->loose&(1<<k)))
  blit(out,a+NUT,32,32,loftX(k==0?-55:k==1?47:94)-9,k?132:90,18,18,0);
 blit(out,a+BOX,64,64,91,122,50,33,0);
 blit(out,a+BOX+8192,64,64,91,112,50,10,0);
}
static __attribute__((optimize("Os"))) void pumpkinView(World*w,Pixel*out,int behind){
 if(w->level!=17||!w->pump)return;
 const Pixel*bank=ROUTE+64320;
 int t=w->pump;
 if((w->z<=383)==behind){
  int x=projX(w,pumpkinX(w),383),y=projY(w,0,383);
  blit(out,bank+(t%100<50?0:1920),48,40,x-18,y-30-pumpkinLift(w),36,30,0);
 }
 if(!behind){
  if(t<22)for(int j=-2;j<=2;j++){
   int u=projX(w,84,383)+j*t*2-7;
   int v=projY(w,30,383)-t*(22-t)*(4+(j+2)%3)/8+3*j;
   blit(out,bank+15936+((j+2+t/4)%3)*384,24,16,u,v,16,10,j<0);
  }
  if(w->damage)blit(out,bank+3840+(w->damage-1)*4032,72,56,4,6,66,51,0);
 }
}
