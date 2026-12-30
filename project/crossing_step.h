// Timeline and field-local coordinates. Depth increases down from the waterline.
// Source time can wait for a live player while simulation time continues.
enum { CR_FIRST=77308, CR_BOOK=77802, CR_IN=78216, CR_MOVE=78258,
 CR_TALK=78468, CR_GO=78612, CR_PIER=79353, CR_TAKE=79364,
 CR_RELEASE=79481, CR_WET=79559, CR_UNDER=79600, CR_LAST=80633 };
typedef struct {
 int f,t,x,z,h,v,face,stride,walking,depth,splash,wet,gift,stolen,lesson;
 int turn,spin,heel,track,stage;
 short tracks[16][2];
} Crossing;
static void crReset(Crossing*g,int pier){
 *g=(Crossing){.f=pier?79310:CR_FIRST,.z=pier?2950:1180,.face=32,.lesson=pier,.gift=pier,.stage=pier?3:0};
}
static int crSay(int f){
 if(f>=78471&&f<78524)return 0;
 if(f>=78534&&f<78609)return 1;
 if(f>=79401&&f<79434)return 2;
 if(f>=79444&&f<79475)return 3;
 if(f>=80010&&f<80261)return 4;
 if(f>=80587&&f<=CR_LAST)return 5;
 return -1;
}
static int crAngle(int dx,int dz,int old){
 if(!dx&&!dz)return old;
 if(abs_i(dx)*2<abs_i(dz))return dz>0?32:0;
 if(abs_i(dz)*2<abs_i(dx))return dx>0?48:16;
 return dx>0?(dz>0?40:56):(dz>0?24:8);
}
static int crNearest(int a,int b,int f,int F,int t){
 return a+(b-a)*(t-f)/(F-f);
}
static void crPath(Crossing*g,int f,int *x,int *z,int *depth,u32 *edge){
 // Positions derived from the turn around the teacher, the butterflies, the
 // bridge approach and the changing angle of the stone pier during the chase.
 static const short track[][4]={
  {0,0,1180,0},{42,0,1180,0},{75,85,1242,0},{102,138,1302,0},
  {143,75,1262,0},{190,27,1352,0},{215,19,1390,0},{250,11,1400,0},
  {396,11,1400,0},{440,61,1322,0},{495,233,1450,0},{527,153,1484,0},
  {573,4,1441,0},{590,-46,1427,0},{623,-70,1414,0},{683,-36,1402,0},
  {735,-45,1417,0},{776,94,1468,0},{831,230,1678,0},{890,186,1923,0},
  {937,231,2140,0},{977,332,2315,0},{1011,275,2466,0},{1042,152,2600,0},
  {1074,50,2792,0},{1098,14,2936,0},{1137,0,3160,0},
  {1265,0,3160,0},{1301,-9,3222,0},{1330,76,3260,0},{1343,125,3292,0},
  {1384,167,3314,68},{1440,252,3484,173},{1500,194,3653,145},
  {1564,278,3824,154},{1615,302,3979,131},{1685,173,4146,174},
  {1738,93,4301,111},{1799,214,4424,147},{1825,173,4486,107},
  {1898,249,4334,142},{1964,151,4183,85},{2012,233,4040,122},
  {2072,158,3933,129},{2128,79,3832,103},{2172,111,3719,164},
  {2221,229,3642,122},{2307,157,3765,106},{2340,108,3879,71},{2417,39,4039,8}};
 int t=f-CR_IN;
 while(g->turn+1<(int)(sizeof track/sizeof *track)-1&&t>track[g->turn+1][0])g->turn++;
 const short *a=track[g->turn],*b=track[g->turn+1];
 int px=crNearest(a[1],b[1],a[0],b[0],t),pz=crNearest(a[2],b[2],a[0],b[0],t);
 *x=clamp(px-g->x,-6,6);*z=clamp(pz-g->z,-6,6);
 *depth=crNearest(a[3],b[3],a[0],b[0],t);
 *edge=f==78432||f==78782||f==79205?32768:0;
 if(f==78685||f==78982||f==79058)*edge|=16384;
}
static int crClear(int x,int z,int depth){
 // The narrow pier stands on two side walls. Allow swimming beneath the deck.
 if(z>3628&&z<3888&&abs_i(abs_i(x)-79)<22)return 0;
 if(z>3340&&z<3550&&abs_i(x+186)<24&&depth>92)return 0;
 if(z>3700&&z<3840&&abs_i(x-298)<28&&depth>100)return 0;
 return 1;
}
static void crStep(Crossing*g,int dx,int dz,u32 pad,u32 edge,int timed){
 if(g->f==CR_LAST)return;
 int f=g->f+1;g->t++;
 if(f==77679)g->gift=1;
 if(f<CR_MOVE){g->f=f;return;}
 int depth=g->depth;
 if(timed)crPath(g,f,&dx,&dz,&depth,&edge);
 if(g->stage==0)g->stage=1;
 if(g->stage==2||g->stage==4){dx=dz=0;edge=0;}
 if(g->splash)g->splash--;
 if(g->spin)g->spin--;
 if(!g->wet){
  if((edge&32768)&&!g->h&&!g->v)g->v=13;
  if((edge&16384)&&!g->spin)g->spin=14;
  if(g->h||g->v){
   g->h+=g->v--;
   if(g->h<=0)g->v=g->h=0;
  }
 }else{
  if(!timed){
   dx=clamp(dx,-4,4);dz=clamp(dz,-4,4);
   depth+=pad&8192?3:pad&32768?-4:0;
  }
 }
 if(dx||dz){
  g->face=crAngle(dx,dz,g->face);g->stride+=2;
  g->walking=1;
 }else g->walking=0;
 int x=clamp(g->x+dx,-440,440),z=clamp(g->z+dz,1020,g->stage<3?1740:g->stage<5?3160:4650);
 if(!g->wet){
  if(z>2850&&g->stage<5)x=clamp(x,-84,84);
  if(g->stage>=5)z=clamp(z,3020,3720);
  if(z>1650&&z<1724&&abs_i(x-48)<40)z=g->z;
  g->x=x;g->z=z;
  if(g->walking&&z<2160&&!g->h){
   g->heel+=abs_i(dx)+abs_i(dz);
   if(g->heel>=29){
    g->heel=0;int n=g->track++&15;
    g->tracks[n][0]=x+((n&1)?6:-6);g->tracks[n][1]=z;
   }
  }
 }else{
  z=clamp(z,3020,4650);
  if(crClear(x,g->z,g->depth))g->x=x;
  if(crClear(g->x,z,g->depth))g->z=z;
  int min=abs_i(g->x)<97&&g->z<=3780?52:4;
  depth=clamp(depth,min,184);
  if(crClear(g->x,g->z,depth))g->depth=depth;
  if(g->depth<min)g->depth=min;
 }
 if(g->stage==1&&f>=CR_TALK){
  if(abs_i(g->x+73)<173&&abs_i(g->z-1434)<149&&!g->h)g->stage=2;
  else f=CR_TALK-1;
 }
 if(g->stage==2&&f>=CR_GO){g->stage=3;g->lesson=1;}
 if(g->stage==3){
  if(!timed&&g->z>=3100)f=CR_PIER;
  else if(f>=CR_PIER&&g->z<3100)f=CR_PIER-1;
  if(f>=CR_PIER){g->stage=4;g->h=g->v=0;}
 }
 if(g->stage==4){
  if(f==CR_TAKE)g->stolen=1;
  if(f==CR_RELEASE)g->stage=5;
 }else if(g->stage==5){
  if(abs_i(g->x)>101&&!g->h&&(!timed||f>=CR_WET)){
   g->stage=6;g->wet=1;g->splash=38;g->depth=5;f=CR_WET;
  }else if(f>=CR_WET)f=CR_WET-1;
 }
 if(g->stage==6&&f>=CR_UNDER){
  if(g->depth>=41){g->stage=7;f=CR_UNDER;}
  else f=CR_UNDER-1;
 }
 if(f>=CR_LAST&&g->depth>34)f=CR_LAST-1;
 g->f=f;
}
