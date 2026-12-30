#ifdef __mips__
#define JUMP_TEX ((const Pixel*)0x8020d000u)
#else
static Pixel hostJump[34816];
#define JUMP_TEX hostJump
#endif
#define STONE_FACE (JUMP_TEX+4096)
#define HILL_SKY (STONE_FACE+4096)
#define RUG (HILL_SKY+10240)
#define HOUSE (RUG+2048)
static void jumpView(World *w,Pixel *out,const Pixel *assets){
 int steps=w->level==15;
 int seam=projY(w,0,550);
 for(int y=0;y<180;y++){
  Pixel *row=out+y*320;
  if(y<seam){
   int width=steps?160:224;
   const Pixel *tex=(steps?HILL_SKY:HOUSE)+width*(y*64/seam);
   int pos=(12+w->cx/3)*1024;
   for(int x=0;x<320;x++,pos+=944)row[x]=tex[(pos>>10)*width/320];
   continue;
  }
  int d=24576/(y-71),z=d+w->cz;
  int phase=abs_i(550-z)%190;
  const Pixel *line=MEADOW+128*(phase<96?phase:190-phase);
  int u=1048576-160*d*3+w->cx*720;
  for(int x=0;x<320;x++,u+=d*3){
   int g=(u>>10)&255;
   row[x]=line[g<128?g:255-g];
  }
  if(!steps&&z>=323&&z<354){
   for(int x=0;x<320;x++)row[x]=RIVER[96*((z-323)*2)+((x/2+w->ticks/5)%96)];
  }
  if(!steps&&z>=362&&z<451)span(row,projX(w,-115,z),projX(w,115,z),RUG+64*((450-z)*31/88));
 }
 if(!steps){
  int flap=w->ticks/3%4;if(flap==3)flap=1;
  blit(out,assets+BIRD+flap*2560,64,40,projX(w,96,424)-26,projY(w,60,424)-14+abs_i(w->ticks%24-12)/2,52,32,1);
  return;
 }
 for(int j=2;j>=0;j--){
  int z=stepZ[j],back=j==2?530:stepZ[j+1];
  int height=stepH[j],lower=j?stepH[j-1]:0;
  int top=projY(w,height,z),bottom=projY(w,lower,z);
  int left=projX(w,-93,z),right=projX(w,93,z);
  for(int y=top;y<bottom;y++)span(out+320*y,left,right,STONE_FACE+64*((y-top)*64/(bottom-top)));
  int far=projY(w,height,back);
  for(int y=far;y<=top;y++){
   int depth=back-(back-z)*(y-far)/(top-far+1);
   span(out+320*y,projX(w,-93,depth),projX(w,93,depth),JUMP_TEX+64*((y-far)*63/(top-far+1)));
  }
 }
 if(!w->hop){
  int y=projY(w,stepH[2],474)-36-abs_i(w->ticks%36-18)/3;
  blit(out,BLUE_BOX,36,28,projX(w,0,474)-18,y,36,28,0);
 }
}
