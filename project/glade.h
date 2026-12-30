#ifdef __mips__
#define GLADE ((const Pixel*)0x801a0000u)
#else
static Pixel hostGlade[170112];
#define GLADE hostGlade
#endif
#define SHORE (GLADE+57600)
#define RIVER (SHORE+28800)
#define PAVING (RIVER+6144)
#define REPLY (PAVING+9216)
#define PAGE (REPLY+10752)
static void copyView(Pixel *out,const Pixel *in){
 for(int i=0;i<28800;i++)((u32*)out)[i]=((const u32*)in)[i];
}
static void crossing(World *w,Pixel *out){
 int horizon=projY(w,0,550);
 for(int y=0;y<180;y++){
  Pixel *row=out+y*320;
  if(y<horizon){
   const Pixel *line=SHORE+(y*90/horizon)*320;
   for(int x=0;x<320;x++)row[x]=line[x];
   continue;
  }
  int d=24576/(y-71),z=d+w->cz;
  int phase=abs_i((w->ticks+y*3)%48-24)/4;
  const Pixel *line=RIVER+((y-horizon)*3/4%64)*96;
  for(int x=0;x<320;x++){
   int u=(x/2+phase)%190;
   row[x]=line[u<96?u:190-u];
  }
  int c=160+(bend(z)-w->cx)*240/d,half=17760/d;
  int left=c-half,right=c+half;
  int step=96*4096/(2*half),u=left<0?-left*step:0;
  line=PAVING+((560-z)*3/4%96)*96;
  for(int x=left<0?0:left;x<right&&x<320;x++,u+=step)row[x]=line[u>>12];
 }
}
static void porch(World *w,Pixel *out,const Pixel *a){
 copyView(out,GLADE);
 int f=w->ticks/3%4;if(f==3)f=1;
 int x=224+abs_i(w->ticks%80-40)/2;
 int y=71+abs_i(w->ticks%32-16)/2;
 blit(out,a+BIRD+f*2560,64,40,x,y,60,37,1);
 if(w->reply)blit(out,REPLY+(w->reply==2?5376:0),112,48,201,15,112,48,0);
}
