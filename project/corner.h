// Local coordinates for the corner shot. The lower box is the origin.
// Keep these visual estimates independent of live collisions.
#ifndef CORNER_FIT
#include "corner_track.h"
#endif
static void cornerWall(SqView*v,int x,int z,int X,int Z){
 sqVertical(v,x,z,X,Z,0,190,FN_CORNERCOAT,15,243,15,0);
 sqVertical(v,x,z,X,Z,0,12,SQ_MOSS,31,200,12,0);
 sqVertical(v,x,z,X,Z,190,290,FN_SHADE,63,172,26,0);
}
static void cornerShot(SqView*v,Last*g){
 int f=g->f,t=g->t;
#ifdef CORNER_FIT
 const int *a=delta;
#else
 const short *a=cornerKeys[(f-92780)/4];
#endif
 Shoal *original=v->g,w=g->water;w.x=w.z=0;v->g=&w;
 v->yaw=a[3];v->sn=hiSin(a[3]);v->cs=hiSin(a[3]+16);
 v->dist=a[0];BrookCam*c=&v->c;
 c->z=1400-a[0];c->y=a[1];c->pitch=a[2]-47-c->y*222/a[0];
 fnFloor(v,FN_EARTH,63,FN_SHADE,64,64);
 for(int j=0;j<4;j++)for(int i=0;i<5;i++){
  int x=-216+i*94,z=206-j*100;
  if(i<2||j<=1)sqTile(v,x,x+94,z-100,z,1,1,FN_STONE,63,46,46,0);
 }
 cornerWall(v,-210,200,600,200);
 cornerWall(v,-210,-500,-210,200);
 fnPost(v,-190,182,20,288,FN_BEAM);
 fnSprite(v,214,0,194,FN_BLUE,128,96,164,0);
 if(c->y<280)sqTile(v,-290,680,-400,300,285,285,FN_THATCH,31,190,124,0);
 sqWalls(v,-205,-182,-360,182,176,194,FN_BEAM,31,199,31);
 sqWalls(v,-206,482,174,197,174,192,FN_BEAM,31,230,31);
 sqWalls(v,-206,-99,85,191,194,251,FN_CRATE,63,63,63);
 int x=clamp((f-92800)*3-98,-112,0),z=clamp(35-(f-92814),-38,40);
 int y=clamp((f-92801)*5,0,59);
 if(f>=92890){z=clamp(-39-5*(f-92890),-120,-39);y=clamp(171-10*(f-92890),0,171);}
 else if(f>=92865)y+=clamp((f-92865)*6,0,105);
 if(f>=92841&&f<92857)y+=(f-92841)*(92857-f)*2/3;
 if(f>=92908)x=clamp(-(f-92908)*5,-130,0);
 Glen actor={.x=sqX(v,x,z),.z=sqZ(v,x,z),.h=y,.f=f,.t=t,.face=(g->face-v->yaw)&63,.stride=g->stride,.walk=g->run};
 // Approach the near-left edge before climbing onto the lid.
 int entry=clamp(92820-f,0,20);
 actor.x=(actor.x*(20-entry)-96*entry)/20;
 actor.z=(actor.z*(20-entry)+1360*entry)/20;
 int behind=actor.z>1400&&y<66;
 if(behind)glHero(&actor,c,-1);
 sqWalls(v,-68,68,-68,68,0,59,FN_CRATE,63,63,63);
 if(c->y>59)sqTile(v,-68,68,-68,68,59,59,FN_LID,63,63,63,0);
 if(!behind)glHero(&actor,c,-1);
 if(f>=92900&&f<92914)for(int j=-1;j<=1;j++)
  brookSprite(c,actor.x+24*j,6,actor.z-8,GL_DUST,40,32,28,0);
 if(f>=92856){
  int h=clamp(154-abs_i(f-92882)*8,0,154);
  int px=clamp((92918-f)*4,-127,24);
  fnSprite(v,px,h,-114,FN_GOURD,56,40,61,0);
 }
 v->g=original;
}
