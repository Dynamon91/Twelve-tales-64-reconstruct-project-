#include "landing49.h"
#include "landing49_room.h"
#ifndef TAIL_FIT
#include "pivot48_track.h"
#endif
#ifndef POSE_FIT
#include "pose_track.h"
#endif
#include "box_view.h"
// Screen landmarks measured at half resolution, every eight video frames.
// Foot x,y, standing height, signed tail tilt, crate x,base,width,
// floor seam, post x, underside of overhead beam. Depth follows apparent size.
static const short loftKey[][10]={
 {73,40,21,-16,33,81,75,68,134,25},
 {67,63,18,-13,17,80,69,62,118,16},
 {66,63,18,-12,10,78,66,60,109,8},
 {67,63,19,-9,9,76,68,60,109,0},
 {70,59,19,10,17,71,70,56,120,0},
 {78,36,21,21,32,76,86,60,145,3},
 {83,38,21,18,37,98,105,73,170,24},
 {89,65,21,9,54,86,91,67,180,17},
 {91,65,22,10,59,80,92,65,185,10},
 {92,66,22,10,59,80,92,65,185,10},
 {93,65,25,9,57,79,91,66,21,10},
 {94,64,25,8,56,78,91,65,21,10},
 {96,63,27,6,40,79,109,63,32,11},
 {97,66,31,7,28,81,115,62,51,10},
 {90,41,39,18,32,110,101,87,54,16},
 {85,33,39,16,92,119,95,85,110,14},
 {86,79,46,9,152,70,104,28,21,0},
 {96,78,49,-7,145,63,105,30,169,0},
 {89,58,50,-16,21,73,123,46,155,0},
 {79,43,41,-16,6,117,127,94,12,16},
 {78,43,23,-14,-44,115,114,97,5,0},
 {75,76,23,-5,-49,92,100,60,150,0},
 {72,69,21,12,12,86,92,65,183,0},
 {72,68,22,15,37,80,90,66,160,1},
 {77,60,26,13,39,95,90,69,62,6},
 {86,36,26,19,47,105,96,81,53,24}
};
// Sample the stone floor along a receding plane. Anchor the seams to
// the moving post and widen each slab towards the near edge.
static void loftPaving(Pixel*out,int line,int post){
 for(int y=line;y<180;y++){
  int row=y-line,d=126+3*row;
  int u=(180-post)*10240/d,du=10240/d;
  int z=42*row/d;
  const Pixel*strip=FN_SLABS+32*(z%12);
  for(int x=0;x<320;x++,u+=du){
   int i=(u>>8)&31;
   out[320*y+x]=strip[i];
  }
 }
}
static void loftShot(SqView*v,Last*g){
 int f=g->f,t=f-93366,i=t/8,r=t%8,k[10];
 if(f>=93490&&f<=93557){landingRoom(v,f);return;}
 for(int j=0;j<10;j++)k[j]=(loftKey[i][j]*(8-r)+loftKey[i+1][j]*r)/4;
 BrookCam*c=&v->c;
 int line=clamp(k[7],20,180),beam=k[9],post=k[8];
 if(f>=93414&&f<=93448)post=clamp((f-93439)*5,0,42)-14;
 if(f>=93414&&f<=93468)beam=0;
 if((f>=93470&&f<93498)&&post>0){
  blit(c->out,FN_WHITE,64,64,0,0,clamp(post,1,320),line,0);
  if(post<320)blit(c->out,FN_LOFTWALL,48,12,post,0,320-post,line,0);
 }else blit(c->out,FN_LOFTWALL,48,12,0,0,320,line,0);
 if(line<180){
  blit(c->out,SQ_MOSS,64,32,0,line-8,320,10,0);
  loftPaving(c->out,line,post);
 }
 Shoal local=g->water,*saved=v->g;
 local.x=local.z=0;v->g=&local;
 v->sn=0;v->cs=256;c->aim=160;c->z=1178;c->y=0;c->pitch=line-47;
 v->dist=222;
 if(f>=93414&&f<93468){
  int extent=clamp(152-(f-93414)*3,0,145);
  sqQuad(v,sqP(v,-160,line,0,0,0),sqP(v,-160+extent,line,0,63,0),
    sqP(v,-160+extent,line-1,0,63,31),sqP(v,-160,line-28,0,0,31),FN_BEAM,31,0);
 }
 if(post>0&&post<310)fnPost(v,post-160,0,15,243,FN_BEAM);
 if(beam>0){
  blit(c->out,FN_THATCH,64,32,0,0,320,beam,0);
  c->pitch=beam-47;
  if(f<93468){
   for(int m=0;m<8;m++){
    int l=m*50-180;
    sqQuad(v,sqP(v,l,0,0,0,31),sqP(v,l+50,4,0,63,31),
      sqP(v,l+30,beam,0,63,1),sqP(v,l-20,beam,0,0,1),FN_BEAM,31,0);
   }
  }
  else for(int j=0;j<6;j++){
   int x=post-173+j*29;
   sqTile(v,x,x+28,-64,0,13,0,FN_BEAM,31,61,31,0);
  }
  if(f>=93468)sqVertical(v,-256,0,256,0,0,6,FN_BEAM,31,243,17,1);
 }
 if(f>=93476&&f<=93494){
  BrookCam lens=*c;lens.aim=57;lens.pitch=95;lens.y=0;lens.z=0;
  pumpkinBody(&lens,0,-20,348,30,0,3);
 }
 int dist=222*179/k[6];
 v->yaw=f<93454?-6:f<93540?4:-3;
 boxView(f,k,&dist,&v->yaw);
 v->sn=hiSin(v->yaw);v->cs=hiSin(v->yaw+16);v->dist=dist;
 c->aim=k[4];c->z=1400-dist;c->y=clamp(35+(k[5]-line)*dist/260,35,147);
 c->pitch=k[5]-47-c->y*222/(dist-39);
 int h=k[2],lift=k[3]/2;
 if(f>=93418&&f<93467){k[0]+=5;k[1]+=1;lift=5;}
 if(f>=93474&&f<93496){k[1]+=14;lift=15;}
 int cover=(f>=93417&&f<93471)||(f>=93545&&f<93562);
 int air=(f<93384)||(f>=93402&&f<93417)||(f>=93472&&f<93496)||(f>=93509&&f<93533)||(f>=93558&&f<93576);
 int flex=0;
 if(f>=93474&&f<=93557){
#ifdef POSE_FIT
  const int *p=delta;
#else
  const signed char *p=poseTrack[(f-93474)/3];
#endif
  k[0]+=p[0];k[1]+=p[1];h+=p[2];
  int impact=clamp(12-2*abs_i(f-93497),0,12)+clamp(9-2*abs_i(f-93534),0,9);
  flex=clamp(5+impact+p[3],0,18);
 }
 // Each correction lasts exactly one scheduled view.
 const signed char *motion=0;
 if(f>=93366&&f<=93557){
#ifdef TAIL_FIT
  motion=trial;
#else
  motion=turnTrack[f<93498?(f-93366)/4:33+(f-93498)/3];
#endif
  k[1]+=motion[2];
#if !defined(TAIL_FIT) || defined(CONTACT_FIT)
  k[0]+=motion[4];h+=motion[5];
#endif
 }
 BrookCam person=*c;person.y=0;person.aim=k[0];person.pitch=k[1]-47;
 person.z=1400-222*60/h;
 Glen a={.x=0,.z=1400,.face=lift<0?10:54,.stride=g->stride,.walk=g->run,.t=g->t,.f=f,.move=air?GFLICK:0};
 for(int pass=0;pass<2;pass++){
  if(pass==cover){
   l3Shade(c,0,1400,77);
   sqWalls(v,-60,60,-60,60,0,50,FN_CRATE,63,63,63);
   if(c->y>50)sqTile(v,-60,60,-60,60,50,50,FN_LID,63,63,63,0);
  }else glHeroPose(&a,&person,-1,lift<0?15:-15,abs_i(lift)+1,air,flex,motion);
 }
 v->g=saved;
}
