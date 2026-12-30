#include "hill_assets.h"
// Two camera setups reconstructed locally. The film cuts between them.
// This geometry does not establish a world-space link to the earlier farm.
static int hiSin(int a){
 static const short quarter[]={0,25,50,74,98,121,142,162,181,198,213,226,237,245,251,255,256};
 a&=63;
 int i=a&15;
 int v=quarter[(a&16)?16-i:i];
 return (a&32)?-v:v;
}
static BrookPoint windPoint(BrookCam*c,int angle,int radius,int side,int u,int v){
 int cs=hiSin(angle+16),sn=hiSin(angle);
 return bp(c,40+(cs*radius-sn*side)/256,218-(sn*radius+cs*side)/256,382+cs*radius/1700,u,v);
}
static void hiMill(BrookCam*c,int frame){
 // Walk, front door and a tapering octagonal tower with a turning four-sail rotor.
 ribbon(c,120,400,-6,-126,70,-126,6,-160,80,-160,HI_BRICK,64,96,0,15,0);
 for(int i=-2;i<2;i++){
  int x=hiSin(8*i+4),z=hiSin(8*i+20),X=hiSin(8*i+12),Z=hiSin(8*i+28);
  bquad(c,bp(c,40+x*132/256,-166,518-z*132/256,0,32),bp(c,40+X*132/256,-166,518-Z*132/256,32,32),
   bp(c,40+X*79/256,152,518-Z*79/256,32,0),bp(c,40+x*79/256,152,518-z*79/256,0,0),HI_WALL,31,i==-2);
 }
 brookSprite(c,40,-174,376,HI_DOOR,32,32,102,0);
 for(int i=0;i<3;i++)brookSprite(c,85,-87+i*71,399,HI_WINDOW,8,12,25,0);
 brookSprite(c,45,131,392,HI_ROOF,64,24,202,0);
 for(int i=0;i<4;i++){
  int a=clamp(frame-72829,0,500)/8+16*i;
  const Pixel *tex=(i&1)?HI_BLADE:HI_SAIL;
  bquad(c,windPoint(c,a,8,-9,0,0),windPoint(c,a,8,9,63,0),
   windPoint(c,a,271,48,63,31),windPoint(c,a,271,-35,0,31),tex,31,0);
 }
 brookSprite(c,40,191,354,HI_HUB,16,16,54,0);
}
static void hiSign(BrookCam*c,int x,int z,int side){
 int h=side?151:168;
 ribbon(c,z,z+20,x+10,-4,x+10,h,x+10,-4,x+10,h,HI_POST,64,0,31,31,1);
 bquad(c,bp(c,x-11,-4,z,0,31),bp(c,x+10,-4,z,63,31),bp(c,x+13,h,z,63,0),bp(c,x-7,h,z,0,0),HI_POST,31,0);
 if(side){
  brookSprite(c,x+35,98,z-1,HI_LAKE,48,24,49,0);
  brookSprite(c,x-34,124,z-1,HI_LEFT,48,20,50,0);
  brookSprite(c,x-19,85,z-1,HI_SMALL,16,12,18,0);
 }else{
  brookSprite(c,x+44,124,z-1,HI_MILL,64,20,63,0);
  brookSprite(c,x-45,148,z-1,HI_LEFT,48,20,69,0);
 }
}
static void hiGround(BrookCam*c,int side){
 int x=side?-99:0;
 // Crest profile and a pair of receding banks.
 static const short zz[]={-135,-55,0,39,95,160,260};
 static const short heights[]={-34,-4,0,1,-17,-57,-105};
 static const short xx[]={-760,-260,-95,0,84,210,740};
 static const short bank[]={-86,-28,-7,0,-6,-34,-65};
 for(int i=5;i>=0;i--)for(int k=0;k<6;k++){
  int a=x+xx[k],b=x+xx[k+1],h=heights[i],H=heights[i+1];
  ribbon(c,zz[i],zz[i+1],a,h+bank[k],b,h+bank[k+1],a,H+bank[k],b,H+bank[k+1],HI_GRASS,(b-a)/2,i*16+16,i*16,31,0);
 }
}
static void hiShade(Pixel*out,int x,int y,int w){
 for(int i=-4;i<=4;i++)for(int j=-w;j<=w;j++){
  if(j*j*16+i*i*w*w>w*w*16||(unsigned)(x+j)>=320||(unsigned)(y+i)>=180)continue;
  Pixel *p=out+(y+i)*320+x+j;
  *p=((*p>>1)&0x7bde)|1;
 }
}
static int hiCue(int frame){
 if(frame<72874||frame>=73139)return -1;
 if(frame<72907)return 0;
 if(frame<72965)return 1;
 if(frame<73023)return 2;
 return frame<73080?3:4;
}
static void hillDraw(Pixel*out,int frame){
 int side=frame>=72829;
 int pan=clamp(frame-72837,0,112)*100/112;
 BrookCam cam={out,pan*290/100,side?109:102,-222-pan*49/100,frame,160+pan*250/100,side?4+pan*5/100:0};
 BrookCam *c=&cam;
 // Sky and the distant hedge move more slowly than the crest.
 blit(out,HI_SKY,64,32,0,0,320,96,0);
 int drift=(frame-72668)/3;
 for(int k=-2;k<5;k++)blit(out,HI_CLOUD,96,36,21-drift+pan*2+k*195,11+((k&1)?10:0),123,40,0);
 int origin=side?pan-108:0;
 for(int k=-1;k<=2;k++)blit(out,HI_RIDGE,128,40,origin+192*k,76,192,60,k&1);
 blit(out,HI_RED,64,16,0,129,320,51,0);
 if(side){
  ribbon(c,82,474,46,-176,760,-92,149,-169,760,-94,HI_GRASS,188,112,0,31,0);
  hiMill(c,frame);
 }else brookSprite(c,-145,-55,105,HI_THATCH,96,48,186,0);
 hiGround(c,side);
 if(!side){
  hiSign(c,-2,15,0);
  static const short blooms[][4]={{-90,-8,40,22},{-69,-6,39,34},{80,-4,50,38},{143,-26,62,26},{-123,-21,68,21},{41,0,79,21}};
  for(int i=0;i<6;i++)brookSprite(c,blooms[i][0],blooms[i][1],blooms[i][2],HI_FLOWER,28,32,blooms[i][3],0);
  hiShade(out,160,146,frame<72737?31:18);
  if(frame<72737)brookSprite(c,0,0,0,frame<72698?HI_SIT:HI_YAWN,64,frame<72698?56:60,77,0);
  else if(frame<72750)brookSprite(c,0,-2,0,HI_UP,56,64,62,0);
  else if(frame<72791)brookSprite(c,0,0,0,HI_STAND,56,72,67,0);
  else brookSprite(c,0,0,0,frame<72815?HI_ARMS:HI_STRETCH,68,80,82,0);
  return;
 }
 hiSign(c,-135,12,1);
 static const short blooms[][4]={{-171,-7,39,26},{-76,-4,38,27},{-37,-5,57,15},{-11,-6,47,19},{-48,-4,-15,21},{32,-25,0,20},{57,-41,3,18}};
 for(int i=0;i<7;i++)brookSprite(c,blooms[i][0],blooms[i][1],blooms[i][2],HI_FLOWER,28,32,blooms[i][3],0);
 int jump=clamp(frame-73173,0,4)*2;
 BrookPoint foot=bp(c,-98,0,0,0,0);
 hiShade(out,foot.x,foot.y-2,18);
 brookSprite(c,-108,jump,0,HI_SIDE,64,56,77,0);
 int cue=hiCue(frame);
 if(cue>=0){
  const Pixel *words[]={HI_LINE0,HI_LINE1,HI_LINE2,HI_LINE3,HI_LINE4};
  if(!cue)blit(out,words[0],92,36,65,65,92,36,0);
  else {
   int end=cue==1?72965:cue==2?73023:cue==3?73080:73139;
   int begin=cue==1?72907:cue==2?72965:cue==3?73023:73080;
   const Pixel *letter=words[cue];
   if(end-frame<=5)letter=HI_LINE5;
   blit(out,letter,128,52,86,23,141,56,0);
   if(frame-begin<3){
    for(int y=0;y<56;y++)for(int x=0;x<141;x++){
     Pixel q=HI_LINE5[(y*52/56)*128+x*128/141];
     Pixel*p=out+(23+y)*320+86+x;
     if(q)*p=((q>>1)&0x7bde)+((*p>>1)&0x7bde)+1;
    }
   }
  }
 }
 if(frame>=72860&&frame<73157){
  int approachX=clamp(72882-frame,0,22)*6,rise=clamp(frame-73139,0,18);
  int x=174+approachX-rise*5,y=63+hiSin(frame*3)/80+approachX/3-rise*7;
  if(rise>1)blit(out,HI_FLY,88,52,x-44,y,113,67,0);
  else if((frame/3)&1)blit(out,HI_FLAP,88,56,x-37,y,116,74,0);
  else blit(out,HI_BIRD,64,64,x,y,76,76,0);
 }
}
// Space the renders evenly between cuts. Each side view needs about
// eight nominal VI periods in the instrumented core.
static int nextHillFrame(int t){
 static const int marks[]={72668,72698,72737,72750,72791,72815,72829,72860,
  72874,72907,72965,73023,73080,73139,73157,73175};
 if(t>=73175)return 73176;
 int i=0;
 while(marks[i+1]<=t)i++;
 int gap=marks[i+1]-t;
 int steps=t<72829?gap/3:gap/4;
 return steps<=1?t+gap:t+gap/steps;
}
