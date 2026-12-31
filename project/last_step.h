#include "last_pages.h"
enum {FN_START=87788,FN_ROOM=92130,FN_BOOK=93984,FN_END=95944};
enum {FZ_MEADOW,FZ_DOOR,FZ_HIVE,FZ_BRIDGE,FZ_SWIM,FZ_PAD,FZ_ROOM,FZ_LEAVES};
typedef struct {
 int f,t,area,x,z,h,v,on,face,yaw,run,stride,spin,burst,which,broken;
 int phase,elapsed,key,done,air,bee,bounce,special;
 Shoal water;
} Last;
// Each track is in the coordinates of the visible set. Distances are
// estimated. A change of set does not establish a map or level change.
typedef struct {short df,area,x,z,h,yaw;} FnPose;
#define F(n,s,x,z,h,a) {n-FN_START,s,x,z,h,a}
static const FnPose fnTrack[]={
 F(87788,FZ_MEADOW,0,0,0,0),F(87816,FZ_MEADOW,0,142,0,-8),
 F(87832,FZ_MEADOW,-54,223,0,-1),F(87855,FZ_MEADOW,8,325,0,0),
 F(87876,FZ_MEADOW,65,363,0,0),F(87901,FZ_MEADOW,92,350,0,-12),
 F(87920,FZ_MEADOW,35,428,0,0),F(87964,FZ_MEADOW,30,392,0,-1),
 F(87991,FZ_MEADOW,-77,442,0,-3),F(88008,FZ_MEADOW,-116,526,0,-2),
 F(88052,FZ_MEADOW,-68,743,0,11),F(88096,FZ_MEADOW,88,937,0,13),
 F(88140,FZ_MEADOW,134,1110,0,-7),F(88165,FZ_MEADOW,160,1193,0,-8),
 F(88192,FZ_MEADOW,212,1250,0,-13),F(88228,FZ_MEADOW,168,1432,0,14),
 F(88272,FZ_MEADOW,76,1661,0,4),F(88316,FZ_MEADOW,26,1882,0,1),
 F(88360,FZ_MEADOW,-12,2084,0,-5),F(88386,FZ_MEADOW,-27,2214,0,0),
 F(88387,FZ_DOOR,0,0,0,-6),F(88448,FZ_DOOR,40,287,0,0),
 F(88536,FZ_DOOR,-30,729,0,0),F(88580,FZ_DOOR,21,946,0,1),
 F(88624,FZ_DOOR,-7,1159,0,0),F(88668,FZ_DOOR,0,1365,0,0),
 F(88694,FZ_DOOR,0,1401,0,0),F(88728,FZ_DOOR,16,1401,0,0),
 F(88772,FZ_DOOR,-6,1400,0,0),F(88804,FZ_DOOR,-3,1401,0,0),
 F(88844,FZ_DOOR,7,1282,0,0),F(88888,FZ_DOOR,15,1062,0,-27),
 F(88932,FZ_DOOR,2,842,0,-32),F(88976,FZ_DOOR,12,611,0,-32),
 F(89000,FZ_DOOR,-105,554,0,-16),
 F(89001,FZ_HIVE,0,0,0,0),F(89064,FZ_HIVE,12,310,0,-2),
 F(89108,FZ_HIVE,22,523,0,2),F(89152,FZ_HIVE,122,644,0,3),
 F(89196,FZ_HIVE,158,738,0,-5),F(89220,FZ_HIVE,148,742,0,-7),
 F(89240,FZ_HIVE,118,778,28,-6),F(89271,FZ_HIVE,164,791,0,-3),
 F(89328,FZ_HIVE,183,709,0,5),F(89372,FZ_HIVE,200,888,0,1),
 F(89416,FZ_HIVE,14,1064,0,0),F(89460,FZ_HIVE,-12,1179,0,0),
 F(89525,FZ_HIVE,-12,1179,0,0),F(89557,FZ_HIVE,-12,1179,0,0),
 F(89592,FZ_HIVE,-83,1304,0,-2),F(89636,FZ_HIVE,-42,1522,0,2),
 F(89666,FZ_HIVE,64,1659,0,2),F(89680,FZ_HIVE,70,1694,-39,3),
 F(89699,FZ_HIVE,69,1755,29,6),F(89724,FZ_HIVE,14,1841,0,-6),
 F(89768,FZ_HIVE,4,2057,0,4),
 F(89769,FZ_BRIDGE,0,0,0,7),F(89812,FZ_BRIDGE,-5,215,0,3),
 F(89856,FZ_BRIDGE,7,440,0,2),F(89944,FZ_BRIDGE,-11,874,0,0),
 F(89988,FZ_BRIDGE,-80,1003,0,-10),F(90036,FZ_BRIDGE,-131,1091,0,-14),
 F(90084,FZ_BRIDGE,-154,1013,0,-21),F(90132,FZ_BRIDGE,-174,949,0,-23),
 F(90172,FZ_BRIDGE,-206,902,0,-24),
 F(90173,FZ_SWIM,-176,813,-14,32),F(90205,FZ_SWIM,-101,657,-55,31),
 F(90228,FZ_SWIM,4,574,-65,30),F(90276,FZ_SWIM,33,477,-88,28),
 F(90324,FZ_SWIM,7,424,-79,31),F(90372,FZ_SWIM,45,444,-92,25),
 F(90420,FZ_SWIM,117,356,-74,24),F(90468,FZ_SWIM,109,265,-34,29),
 F(90516,FZ_SWIM,101,239,-44,27),F(90564,FZ_SWIM,118,199,-14,32),
 F(90612,FZ_SWIM,107,185,-20,35),F(90660,FZ_SWIM,82,149,-17,33),
 F(90688,FZ_SWIM,53,112,23,34),F(90708,FZ_SWIM,45,104,-24,36),
 F(90756,FZ_SWIM,116,55,39,32),F(90778,FZ_SWIM,103,7,-24,32),
 F(90804,FZ_SWIM,51,-42,-23,34),F(90852,FZ_SWIM,-31,-101,-19,32),
 F(90900,FZ_SWIM,-130,-128,-20,33),F(90948,FZ_SWIM,-132,-99,-28,48),
 F(90996,FZ_SWIM,-99,-191,-15,63),F(91044,FZ_SWIM,-89,-232,-14,62),
 F(91092,FZ_SWIM,-117,-309,28,61),F(91116,FZ_SWIM,-136,-361,-8,55),
 F(91140,FZ_SWIM,-141,-432,32,47),F(91188,FZ_SWIM,-116,-576,75,46),
 F(91218,FZ_SWIM,-66,-694,90,32),
 F(91219,FZ_PAD,-67,0,0,2),F(91284,FZ_PAD,-37,333,0,-4),
 F(91332,FZ_PAD,22,556,0,1),F(91380,FZ_PAD,74,781,0,-7),
 F(91428,FZ_PAD,-3,1024,0,0),F(91476,FZ_PAD,8,1263,0,0),
 F(91498,FZ_PAD,0,1365,0,0),F(91524,FZ_PAD,4,1490,0,0),
 F(91550,FZ_PAD,-10,1600,0,-8),F(91572,FZ_PAD,-21,1671,86,-11),
 F(91600,FZ_PAD,35,1642,0,0),F(91620,FZ_PAD,30,1693,0,10),
 F(91650,FZ_PAD,111,1813,18,8),F(91668,FZ_PAD,133,1909,0,2),
 F(91716,FZ_PAD,202,2140,38,-11),F(91735,FZ_PAD,219,2235,0,-9),
 F(91764,FZ_PAD,135,2376,0,-8),F(91796,FZ_PAD,38,2505,0,0),
 F(91812,FZ_PAD,11,2578,87,0),F(91829,FZ_PAD,2,2578,0,0),
 F(91860,FZ_PAD,-157,2531,0,11),F(91908,FZ_PAD,-251,2733,0,5),
 F(91956,FZ_PAD,-211,2964,0,-5),F(92004,FZ_PAD,-98,3124,0,0),
 F(92052,FZ_PAD,52,3305,0,-9),F(92091,FZ_PAD,14,3457,0,0),
 F(92108,FZ_PAD,1,3510,0,0),F(92129,FZ_PAD,0,3555,0,0),
 F(92130,FZ_ROOM,0,-364,0,0),F(92148,FZ_ROOM,0,-299,0,0),
 F(92189,FZ_ROOM,121,-152,0,1),F(92226,FZ_ROOM,194,-97,0,-4),
 F(92265,FZ_ROOM,255,36,0,-6),F(92304,FZ_ROOM,152,103,0,-4),
 F(92343,FZ_ROOM,89,87,0,-5),F(92382,FZ_ROOM,109,72,0,-4),
 F(92421,FZ_ROOM,47,38,0,3),F(92460,FZ_ROOM,83,95,0,2),
 F(92499,FZ_ROOM,102,134,0,13),F(92538,FZ_ROOM,114,126,0,24),
 F(92577,FZ_ROOM,136,127,11,29),F(92594,FZ_ROOM,143,53,126,28),
 F(92616,FZ_ROOM,144,6,91,28),F(92638,FZ_ROOM,142,1,91,28),
 F(92655,FZ_ROOM,124,-22,174,28),F(92694,FZ_ROOM,139,3,155,27),
 F(92704,FZ_ROOM,142,0,17,28),F(92714,FZ_ROOM,144,0,0,27),
 F(92733,FZ_ROOM,158,27,0,31),F(92772,FZ_ROOM,241,61,0,27),
 F(92811,FZ_ROOM,243,162,0,26),F(92835,FZ_ROOM,260,193,113,26),
 F(92850,FZ_ROOM,265,231,91,26),F(92889,FZ_ROOM,260,238,180,25),
 F(92914,FZ_ROOM,256,225,0,28),F(92967,FZ_ROOM,161,182,0,20),
 F(93006,FZ_ROOM,104,121,0,2),F(93045,FZ_ROOM,3,142,0,3),
 F(93084,FZ_ROOM,-88,169,94,0),F(93123,FZ_ROOM,-34,106,0,2),
 F(93162,FZ_ROOM,-23,117,0,-7),F(93201,FZ_ROOM,28,98,0,0),
 F(93240,FZ_ROOM,-8,107,0,4),F(93279,FZ_ROOM,-45,72,0,0),
 F(93318,FZ_ROOM,30,64,165,1),F(93357,FZ_ROOM,84,38,0,-8),
 F(93396,FZ_ROOM,167,128,0,0),F(93435,FZ_ROOM,221,122,0,6),
 F(93474,FZ_ROOM,270,96,0,7),F(93513,FZ_ROOM,271,105,95,8),
 F(93552,FZ_ROOM,302,70,0,-2),F(93591,FZ_ROOM,257,87,118,-4),
 F(93630,FZ_ROOM,257,110,91,-4),F(93650,FZ_ROOM,251,119,178,-3),
 F(93661,FZ_ROOM,245,120,0,-1),F(93683,FZ_ROOM,216,129,0,-5),
 F(93708,FZ_ROOM,127,126,0,4),F(93747,FZ_ROOM,-26,170,0,5),
 F(93786,FZ_ROOM,-183,161,0,6),F(93825,FZ_ROOM,-197,-7,0,29),
 F(93864,FZ_ROOM,-209,-162,0,30),F(93888,FZ_ROOM,-220,-247,91,32),
 F(93900,FZ_ROOM,-223,-245,114,31),F(93906,FZ_ROOM,-223,-241,185,31),
 F(93916,FZ_ROOM,-224,-240,91,32),F(93922,FZ_ROOM,-224,-239,18,31),
 F(93942,FZ_ROOM,-217,-241,0,55),F(93983,FZ_ROOM,-210,-210,0,56)};
#undef F
static const short fnCrate[][2]={{143,0},{260,236},{252,109},{-221,-237},{-242,156},{29,-255}};
static int fnInside(int x,int z,int a,int b,int w,int d){
 return abs_i(x-a)<=w&&abs_i(z-b)<=d;
}
static void fnEnter(Last*g,int area){
 g->area=area;g->x=0;g->z=area==FZ_ROOM?-364:0;g->h=g->v=g->elapsed=g->on=g->phase=0;
 g->yaw=0;g->face=32;g->air=0;
 if(area==FZ_SWIM){
  sqReset(&g->water,0);g->water.stage=6;g->water.flags=3;
  g->water.x=-213;g->water.z=761;g->water.y=-17;
 }
}
static void fnReset(Last*g,int start){
 *g=(Last){.f=FN_START};fnEnter(g,start);
 if(start==FZ_ROOM)g->f=92148;
 if(start==FZ_HIVE)g->f=89001;
 if(start==FZ_LEAVES)g->f=FN_BOOK;
}
static void fnBreak(Last*g,int k){
 if(g->broken&(1<<k))return;
 g->broken|=1<<k;g->burst=20;g->which=k;
}
static void fnTimeline(Last*g){
 int f=g->f;
 if(f>=FN_BOOK){g->area=FZ_LEAVES;return;}
 int last=sizeof(fnTrack)/sizeof(fnTrack[0])-1;
 while(g->key<last&&fnTrack[g->key+1].df<=f-FN_START)g->key++;
 const FnPose*a=fnTrack+g->key,*b=a+(g->key<last);
 if(a->area!=b->area||a==b){
  g->x=a->x;g->z=a->z;g->yaw=a->yaw;g->h=a->h;
 }else{
  int n=f-FN_START;
  g->x=crNearest(a->x,b->x,a->df,b->df,n);
  g->z=crNearest(a->z,b->z,a->df,b->df,n);
  g->yaw=crNearest(a->yaw,b->yaw,a->df,b->df,n);
  g->h=crNearest(a->h,b->h,a->df,b->df,n);
 }
 g->area=a->area;
 if(g->area==FZ_SWIM){
  Shoal*w=&g->water;
  w->t=g->t;w->x=g->x;w->z=g->z;w->y=g->h;w->stage=6;w->flags=3;
  w->on=f>=91120?6:0;w->mode=w->on?SQ_RUN:w->y>0?SQ_AIR:SQ_WATER;
  w->f=86402+(f-90173);w->splash=0;
  static const int spl[]={90173,90461,90658,90706,90773,90820,90932};
  for(unsigned i=0;i<sizeof(spl)/sizeof(spl[0]);i++)if(f>=spl[i]&&f<spl[i]+18)w->splash=18+spl[i]-f;
 }
 if(f==92704)fnBreak(g,0);
 if(f==93661)fnBreak(g,2);
 if(f==93920)fnBreak(g,3);
 g->bee=f>=89529&&f<89618;
 g->spin=(f>=88709&&f<88722)||(f>=88753&&f<88767)||(f>=93740&&f<93753)?1+f%14:0;
}
static void fnRoomMove(Last*g,int dx,int dz,u32 edge){
 int old=g->h;
 if((edge&32768)&&!g->air){g->v=16;g->air=1;g->on=0;}
 if((edge&16384)&&!g->spin){
  g->spin=14;
  if(g->air)g->v=-15;
 }
 int x=clamp(g->x+dx,-349,349),z=clamp(g->z+dz,-370,325);
 if(g->air)g->h+=g->v--;
 int deck=0;
 for(int k=0;k<6;k++){
  if(g->broken&(1<<k))continue;
  int a=fnCrate[k][0],b=fnCrate[k][1];
  if(g->spin==14&&!g->air&&!g->h&&fnInside(x,z,a,b,73,73)){fnBreak(g,k);continue;}
  if(!fnInside(x,z,a,b,64,64))continue;
  if(old>=90&&g->h<=91&&g->v<=0){
   if(g->spin&&g->air){fnBreak(g,k);continue;}
   g->h=91;g->v=0;g->air=0;deck=k+1;
  }else if(g->h<91){
   if(g->spin&&!g->air){fnBreak(g,k);continue;}
   if(fnInside(x,g->z,a,b,64,64))x=g->x;
   if(fnInside(g->x,z,a,b,64,64))z=g->z;
   if(fnInside(x,z,a,b,64,64))x=g->x;
  }
 }
 if(!deck&&!g->air&&g->h>0){g->air=1;g->v=0;}
 if(g->h<=0){g->h=g->air=g->v=0;}
 g->x=x;g->z=z;g->on=deck;
 if((g->broken&15)==15&&!g->special)g->special=1;
 if(g->special&&++g->special>64){g->area=FZ_LEAVES;g->f=FN_BOOK;}
}
static void fnLive(Last*g,int dx,int dz,u32 pad,u32 edge){
 int s=g->area;
 if(s==FZ_ROOM){
  fnRoomMove(g,dx,dz,edge);
  if(g->area==FZ_ROOM)g->f=g->special?93920+g->special:92148+clamp(g->elapsed,0,1650);
  return;
 }
 if(s==FZ_SWIM){
  Shoal*w=&g->water;sqStep(w,dx,dz,pad,edge,0);
  g->x=w->x;g->z=w->z;g->h=w->y;g->yaw=32;
  g->f=clamp(90173+g->elapsed,90173,91218);
  if(w->done)fnEnter(g,FZ_PAD);
  return;
 }
 if((edge&32768)&&!g->air){g->v=15;g->air=1;}
 if((edge&16384)&&!g->spin)g->spin=14;
 g->h+=g->v;
 if(g->air)g->v--;
 if(g->h<=0)g->h=g->air=g->v=0;
 int x=clamp(g->x+dx,-330,330),z=clamp(g->z+dz,0,3580);
 if(s==FZ_MEADOW){
  if(g->h<96&&fnInside(x,z,168,420,39,37))x=g->x,z=g->z;
  if(fnInside(x,z,-61,1190,109,96))x=g->x,z=g->z;
  g->f=87788+z*598/2214;
 }else if(s==FZ_DOOR){
  if(z>930)x=clamp(x,-85,85);
  z=clamp(z,0,1401);
  if(z>=1381&&!g->phase)g->phase=1;
  if(g->phase&&g->phase<35)g->phase++;
  if(g->phase&&z<1270)g->yaw=-32;
  g->f=g->phase?88710+clamp((1401-z)/3,0,278):88387+z*3/8;
 }else if(s==FZ_HIVE){
  if(g->h<65&&fnInside(x,z,0,740,66,66)){x=g->x;z=g->z;}
  g->bee=fnInside(x,z,0,1170,160,80);
  g->f=89001+z*767/2057;
 }else if(s==FZ_BRIDGE){
  if(z<800)x=clamp(x,-82,82);
  g->f=89769+z*392/1090;
 }else if(s==FZ_PAD){
  if(!g->air&&fnInside(x,z,0,1610,123,97)&&!g->bounce){
   g->air=1;g->v=21;g->bounce=50;
  }
  if(g->bounce)g->bounce--;
  if(fnInside(x,z,0,2660,104,72))x=g->x,z=g->z;
  if(z>3410&&!fnInside(x,z,0,3450,81,180))z=3410;
  g->f=91219+clamp(z*900/3510,0,905);
 }
 g->x=x;g->z=z;
 if(s==FZ_MEADOW&&z>=2214)fnEnter(g,FZ_DOOR);
 if(s==FZ_DOOR&&g->phase&&z<=564)fnEnter(g,FZ_HIVE);
 if(s==FZ_HIVE&&z>=2057)fnEnter(g,FZ_BRIDGE);
 if(s==FZ_BRIDGE&&(z>=1120||(z>843&&abs_i(x)>198)))fnEnter(g,FZ_SWIM);
 if(s==FZ_PAD&&z>=3510)fnEnter(g,FZ_ROOM);
}
static void fnStep(Last*g,int dx,int dz,u32 pad,u32 edge,int timed){
 if(g->done)return;
 int x=g->x,z=g->z;
 if(g->spin)g->spin--;
 if(g->burst)g->burst--;
 g->t++;g->elapsed++;
 if(g->area==FZ_LEAVES||timed){
  if(g->f<FN_END)g->f++;
  fnTimeline(g);
  if(g->f==FN_END)g->done=1;
 }else fnLive(g,dx,dz,pad,edge);
 g->run=g->x!=x||g->z!=z;
 if(g->run){g->stride+=2;g->face=crAngle(g->x-x,g->z-z,g->face);}
 if(g->area==FZ_SWIM){
  g->water.face=g->face;g->water.stride=g->stride;g->water.walk=g->run;
 }
}
static int fnPageAt(int f){
 int i=0;while(i+1<FN_N&&fnPage[i+1][0]<=f-FN_BOOK)i++;return i;
}
static int fnNext(int f){
 // The source holds the same view at 93503 and 93504.
 if(f==93503)return 93505;
 if(f>=93494&&f<93507)return f+1;
 if(f>=93474&&f<93498)return f+4; // close profile and beam clearance
 if(f>=93288&&f<93300)return f+4; // allow four ticks during the close pumpkin bounce
 if(f==92672)return 92680; // use the apex hold to prepare the post-impact view
 if(f==92694)return 92698;
 if(f==92698)return 92703; // one recorded impact flash before the first break
 if(f>=FN_END)return FN_END+1;
 if(f>=FN_BOOK)return FN_BOOK+fnPage[fnPageAt(f)+1][0];
 static const int marks[]={87855,87920,88008,88184,88228,88360,88387,88536,88624,88712,88772,88844,89001,89152,89240,89328,89460,89540,89680,89769,89856,89972,90084,90173,90276,90468,90612,90756,90996,91140,91219,91332,91498,91572,91668,91796,91860,92064,92097,92116,92130,92148,92226,92343,92460,92616,92694,92704,92850,92906,93045,93201,93318,93474,93630,93661,93747,93888,93906,93920,93942,FN_BOOK};
 int i=0;while(marks[i]<=f)i++;
 int gap=marks[i]-f,n=gap/(f>=93201&&f<93630&&(f<93298||f>=93474)?3:4);
 return f+(n>1?gap/n:gap);
}
