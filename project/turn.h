// Final beach shot. Rotate the mesh around the player's ground contact before clipping.
static SqV turnPoint(SqView*v,int x,int z,int h,int u,int w){
 int dx=(x*v->cs-z*v->sn)/256,dz=(z*v->cs+x*v->sn)/256;
 return (SqV){dx,(h*turnCos+dz*turnSin)/256,1400+(dz*turnCos-h*turnSin)/256,u,w};
}
static void turnShot(SqView*v,Last*g){
 int f=g->f;
#ifdef TURN_SEARCH
 const int *p=delta;
#else
 const short*p=turnKeys[(f-91120)/4];
#endif
 int dist=clamp(p[0],208,540),angle=p[1],offset=p[2];
 v->yaw=p[3];v->cs=hiSin(v->yaw+16);v->sn=hiSin(v->yaw);
 v->dist=dist;v->c.z=1400-dist;v->c.pitch=58+clamp(20-abs_i(f-91130)*2,0,20);v->c.y=0;
 turnSin=hiSin(angle);turnCos=hiSin(16+angle);
 blit(v->c.out,FN_RIPPLE,64,64,0,0,320,180,0);
 // Local cross section from open water through the sand and grass to the bluff.
 static const int z[]={0,-136,-153,-228,-560};
 static const int h[]={0,43,51,59,146};
 const Pixel*tex[]={FN_SHORE,SQ_MOSS,SQ_LIME,FN_SHORE};
 int x0=clamp((f-91150)*4,-240,300);
 int bend=abs_i(x0)*(x0<0?74:45)/150;
 int contact=clamp(offset+bend,clamp((f-91120)*4,0,37),140);
 offset=contact-bend;
 int base=clamp(contact/3,0,46);
 for(int i=5;i>=-5;i--){
  int x=i*150-x0,X=x+150;
  int b=offset+(i<0?-i*74:i*45),B=offset+(i< -1?-(i+1)*74:(i+1)*45);

  for(int j=3;j>=0;j--){
   int a=h[j]-base,A=h[j+1]-base;
   sqQuad(v,turnPoint(v,x,b+z[j],a,0,0),turnPoint(v,X,B+z[j],a,63,0),
    turnPoint(v,X,B+z[j+1],A,63,31),turnPoint(v,x,b+z[j+1],A,0,31),tex[j],j==2?63:31,0);
  }
  if(i%2==0){
   SqV q=turnPoint(v,x,b-36,12-base,0,0);
   if(q.z-v->c.z>90)brookSprite(&v->c,q.x,q.y,q.z,SQ_FROND,36,52,29,0);
  }
 }
 if(f<91134)for(int j=0;j<16;j++){
  int age=f-91120,phase=age+7*j;
  crBubble(&v->c,hiSin(phase)/9-18,(13-age)*(j%6)-8,1410+hiSin(phase+16)/9,7+j%5);
 }
 Glen a={.f=g->water.f,.t=g->t,.stride=g->water.stride,.face=(g->water.face-v->yaw)&63,
 .x=0,.z=1400,.h=clamp(20-abs_i(f-91130)*2,0,20),.walk=1};
 glHero(&a,&v->c,-1);
 turnSin=0;turnCos=256;
}
