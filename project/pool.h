// Local coordinates only. The clip gives no surveyed world transform.
static void poolStep(World*w,u32 p,u32 e,int sx,int sy){
 if(w->ridgeTime){
  int duration=w->lesson==0?177:w->lesson==1?76:38;
  if(++w->ridgeTime>duration){w->ridgeTime=0;w->lesson++;}
  return;
 }
 w->ticks++;
 int dx=(p&256)?6:(p&512)?-6:sx/14;
 int dz=(p&2048)?6:(p&1024)?-6:sy/14;
 if(dx)w->face=dx>0;else if(dz)w->face=2;
 if(w->swam){
  if(e&32768){w->swam=w->dive=0;w->vy=16;}
  else {
   w->dive=clamp(w->dive+((p&16384)?3:-4),0,64);
   if(!(p&16384)){dx/=3;dz/=3;}
  }
 }else if(!w->h&&(e&32768))w->vy=13;
 if(w->vy||w->h){w->h+=w->vy;w->vy-=2;if(w->h<=0)w->h=w->vy=0;}
 int oldX=w->x,oldZ=w->z;
 int x=clamp(w->x+dx,-180,180);
 if(!w->swam||abs_i(x)>40)w->x=x;
 w->z=clamp(w->z+dz,265,490);
 if(!w->h)w->swam=abs_i(w->x)>40;
 if(w->swam&&w->hint<45)w->hint++;
 if(!w->swam&&!w->lesson&&w->z>=350)w->ridgeTime=1;
 // Measure actual swim travel. Holding into a boundary adds nothing.
 // (62612-62128)*30/25 rounds to 581 ticks including 76 in playback.
 if(w->lesson==2&&w->delay<505)w->delay++;
 if(w->lesson&&w->lesson<3&&w->dive>12&&(p&16384)){
  w->chase+=abs_i(w->x-oldX)+abs_i(w->z-oldZ);
  if(w->lesson==1?w->chase>=96:(w->chase>=370&&w->delay==505))w->ridgeTime=1;
 }
 w->cx=w->x;w->cz=w->z-265;
}
static void poolView(World*w,Pixel*out){
 int t=w->ticks,x=w->x,z=w->z;
 if(w->dive>12){
  for(int j=0;j<78;j++)for(int i=0;i<320;i++){
   int u=128+(i-160)*5/4+x/3,v=j*3/5+w->dive/2;
   u=abs_i(u);if(u>255)u=510-u;
   out[j*320+i]=ROUTE[69632+256*v+u];
  }
  // Inverse projection. The base of each formation lies on this plane.
  for(int j=78;j<180;j++){
   int d=14640/(j-60),v=((z+d)/3)&127;
   const Pixel *row=ROUTE+63360+96*(v<64?v:127-v);
   for(int i=0;i<320;i++){
    int u=abs_i(x+(i-160)*d/220)/3%190;
    out[j*320+i]=row[u<96?u:190-u];
   }
  }
  // Stagger the blue formations on either side of the swim corridor.
  for(int n=3;n>=0;n--){
   int d=520+n*96-z;
   for(int side=-1;side<=1;side+=2){
    int u=(side*(65+(n&1)*86)-x)*220/d;
    blit(out,ROUTE+57120,40,72,160+u-3400/d,60+2400/d,6800/d,12240/d,side<0);
   }
  }
  for(int n=0;n<5;n++){
   int u=(t*2+n*83)%425;
   blit(out,ROUTE+39712,40,32,345-u-x/4,13+n*21,30+n*5,25+n*4,0);
  }
  blit(out,ROUTE+115584,56,40,(t*2%430)-97-x/6,60-z/12,84,60,0);
  int phase=t%144,fish=30+abs_i(72-phase)*3-x/4;
  blit(out,ROUTE+117824,48,40,fish,32+abs_i(t%50-25),59,49,phase>72);
  if(w->face==2)blit(out,ROUTE+61280,40,52,139,92+abs_i(t%22-11),42,55,0);
  else blit(out,ROUTE+113280,72,32,115,107+abs_i(t%22-11),90,40,w->face);
  for(int i=0;i<7;i++){
   int age=(t*2+19*i)%133,size=9+age/6;
   int u=160+(w->face==2?0:w->face?-42:42)+abs_i((t+i*7)%42-21)-12;
   blit(out,ROUTE+60000,40,32,u,121-age,size,size*4/5,0);
  }
  return;
 }
 const Pixel*b=ROUTE+((t/5)&1)*10240;
 for(int j=0;j<180;j++){
  int d=j>39?39220/(j-16):0;
  for(int i=0;i<320;i++){
   if(!d){out[j*320+i]=b[j*256+128+(i-160)*3/5+x/6];continue;}
   int u=abs_i(i-160+x/7+abs_i(t%32-16)/2);
   int v=(j-40+z/10+t/8)%190;
   Pixel c=ROUTE[20480+192*(v<96?v:190-v)+clamp(u,0,191)];
   if(d+w->cz<=790){
    int a=x+(i-160)*d/240;
    if(abs_i(a)<=40)c=ROUTE[106496+64*((d+w->cz)%48)+(a+40)*63/80];
   }
   out[j*320+i]=c;
  }
 }
 for(int i=0;i<2;i++){
  int d=530+i*105-w->cz;
  blit(out,ROUTE+38912,40,20,160-(30000+i*16000+240*x)/d,16+39220/d,17500/d,7300/d,0);
 }
 if(!w->lesson&&z<440){
  int d=440-w->cz;
  blit(out,ROUTE+109568,32,28,160-240*x/d-5200/d,16+28700/d+abs_i(t%16-8),10400/d,9100/d,0);
 }
 if(w->swam){
  if(w->hint<45)blit(out,ROUTE+40992+(w->hint>=22)*8064,112,72,104,21,112,72,0);
  int y=144+abs_i(t%22-11)/3;
  for(int i=-24;i<=24;i++)for(int s=-1;s<=1;s+=2)
   out[(y+s*(576-i*i)/96)*320+160+i]=0xcfff;
  blit(out,ROUTE+112000,40,32,140,y-27,40,32,!w->face);
 }else blit(out,ROUTE+110464+((t/5)&1)*768,24,32,148,132-w->h*9/10,24,32,!w->face);
}
