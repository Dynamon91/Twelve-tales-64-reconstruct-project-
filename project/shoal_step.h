// One local coordinate system for the bridge, three rafts and two stone levels.
// Water is y=0. Positions are inferred in model units from the first recording.
enum {SQ_FIRST=80634,SQ_LAST=87787,SQ_WATER=0,SQ_RUN=1,SQ_AIR=2,SQ_HANG=3,SQ_PULL=4};
typedef struct {
 int f,t,x,z,y,v,mode,on,face,walk,stride,flags,spark,splash,stage,key;
 int lift,grip,reverse,gate,cool,done;
} Shoal;
typedef struct {short x,z,w,d,h;} SqDeck;
static const SqDeck sqDeck[]={
 {0,0,0,0,0},{0,0,97,82,18},{12,274,89,79,18},{36,535,86,75,18},
 {38,773,197,58,43},{38,975,197,160,133}};
static const short sqNuts[][3]={{10,278,2},{12,871,5}};
static int sqTop(int k,int t){
 return sqDeck[k].h+(k<4?hiSin(t+15*k)/82:0);
}
static int sqBank(int z){return clamp((-z-358)/3,0,90);}
static int sqInside(int k,int x,int z,int m){
 const SqDeck*p=&sqDeck[k];
 return abs_i(x-p->x)<=p->w+m&&abs_i(z-p->z)<=p->d+m;
}
static int sqSolid(int x,int z,int h){
 if(x>=325&&x<=492&&z>=-310&&z<=907){
  if(h>-74&&z>=-95&&z<=100)return 0;
  if(z<-95||z>100||h<-154)return 1;
 }
 if(h<-65){
  if(abs_i(x+310)<43&&abs_i(z-290)<65)return 1;
  if(abs_i(x-145)<38&&abs_i(z-700)<51)return 1;
 }
 return 0;
}
static void sqReset(Shoal*g,int raft){
 *g=(Shoal){.f=raft?82924:SQ_FIRST,.x=raft?0:240,.z=raft?0:-144,
  .y=raft?sqTop(1,0):-22,.mode=raft?SQ_RUN:SQ_WATER,.on=raft,.face=raft?32:16,.stage=raft};
}
static int sqLine(int f){
 if(f<=80653||(f>=83512&&f<83606))return 2;
 if((f>=81511&&f<81606)||(f>=86340&&f<86404))return 1;
 return 0;
}
// Timed mode uses measured event windows and interpolated positions. State
// transitions, splash bursts, display and single-use items are shared with live mode.
typedef struct {int frame;short x,z,h,mode,on;} SqKey;
#define WS(f,x,z,y) {f,x,z,y,SQ_WATER,0}
#define DS(f,x,z,k) {f,x,z,0,SQ_RUN,k}
#define JS(f,x,z,y) {f,x,z,y,SQ_AIR,0}
#define HS(f,x,z,k) {f,x,z,0,SQ_HANG,k}
#define PS(f,x,z,k) {f,x,z,0,SQ_PULL,k}
static const SqKey sqFilm[]={
 WS(80634,240,-144,-22),WS(80660,266,-128,-11),WS(80722,318,12,-13),
 JS(80745,300,75,7),JS(80756,298,105,66),WS(80777,272,153,-31),
 WS(80820,297,100,-13),WS(80863,316,18,-15),JS(80883,302,-30,3),
 JS(80892,307,-53,43),WS(80909,319,-87,-20),WS(80934,300,-145,-55),
 WS(80979,228,-204,-128),WS(81056,174,-86,-126),WS(81104,72,61,-140),
 WS(81172,-140,158,-121),WS(81240,-220,340,-149),WS(81298,-146,512,-131),
 WS(81386,-269,689,-104),WS(81472,-343,774,-146),WS(81538,-222,688,-99),
 WS(81590,-112,578,-22),WS(81634,21,602,-16),WS(81718,245,523,-20),
 WS(81734,266,487,-52),WS(81767,310,422,-95),WS(81874,258,163,-145),
 WS(81971,208,271,-122),WS(82070,283,185,-39),WS(82098,301,165,-15),
 JS(82123,304,120,1),JS(82135,312,100,51),WS(82153,311,60,-26),
 WS(82222,291,-39,-12),JS(82234,306,-60,7),JS(82242,306,-85,41),WS(82258,299,-121,-21),
 WS(82314,285,-157,-14),WS(82404,250,-199,-12),WS(82512,87,-340,-17),
 JS(82533,51,-352,4),JS(82543,36,-355,46),WS(82562,30,-337,-26),
 WS(82624,49,-296,-52),WS(82647,14,-246,-131),WS(82734,-24,-208,-113),
 WS(82793,-25,-130,-21),WS(82842,-12,-95,-12),HS(82861,-9,-91,1),
 PS(82889,-9,-91,1),DS(82904,0,-53,1),DS(82960,11,0,1),DS(83030,4,52,1),
 JS(83034,4,66,21),JS(83044,8,121,94),HS(83059,14,185,2),
 PS(83112,14,185,2),DS(83127,12,216,2),DS(83147,10,244,2),
 DS(83160,10,277,2),DS(83179,25,332,2),JS(83180,29,346,26),JS(83189,43,394,66),
 WS(83205,73,428,-17),WS(83212,90,418,-50),WS(83256,148,517,-128),
 WS(83315,259,421,-146),WS(83397,202,210,-85),WS(83479,81,73,-25),
 WS(83537,155,94,-18),WS(83604,254,175,-14),WS(83656,270,129,-38),
 WS(83718,303,-27,-12),JS(83727,294,-45,1),JS(83736,288,-64,51),
 WS(83757,296,-118,-27),WS(83807,309,-130,-85),WS(83864,299,-98,-19),
 JS(83904,291,-92,2),JS(83916,268,-84,53),WS(83933,224,-63,-23),
 JS(83982,117,-39,9),JS(83989,111,-21,48),WS(84010,109,-19,-25),
 WS(84044,75,-14,-65),WS(84079,22,18,-47),WS(84119,-53,51,-52),
 WS(84157,-85,26,-67),WS(84222,-132,-84,-44),WS(84236,-166,-112,-19),
 WS(84308,-97,-88,-17),JS(84322,-82,-70,2),JS(84330,-63,-55,43),
 WS(84352,-80,-91,-35),WS(84399,-55,-109,-13),HS(84404,-43,-91,1),
 PS(84412,-43,-91,1),DS(84429,-33,-52,1),DS(84484,26,-16,1),DS(84582,30,29,1),
 DS(84658,10,47,1),JS(84669,8,75,31),JS(84678,6,108,62),WS(84698,11,170,-16),
 WS(84722,22,186,-59),WS(84786,72,234,-36),WS(84814,55,258,-52),
 WS(84890,-89,256,-33),WS(84922,-116,179,-58),WS(84995,-125,81,-45),
 WS(85024,-30,84,-58),WS(85045,-8,104,-16),JS(85080,-6,111,12),
 JS(85088,1,123,62),WS(85106,61,160,-20),WS(85147,151,154,-15),
 JS(85172,120,169,10),JS(85185,99,187,59),WS(85200,113,196,-20),
 WS(85273,91,144,-53),WS(85353,70,95,-38),WS(85390,55,99,-12),
 JS(85424,51,95,12),JS(85436,42,45,79),DS(85453,36,9,1),DS(85542,9,21,1),
 DS(85557,6,62,1),JS(85564,4,77,32),JS(85575,7,128,98),HS(85593,8,185,2),
 PS(85656,8,185,2),DS(85674,10,224,2),DS(85713,20,310,2),
 JS(85718,21,330,27),JS(85731,33,401,106),HS(85744,41,451,3),
 PS(85808,41,451,3),DS(85825,44,483,3),DS(85849,32,517,3),DS(85888,38,580,3),
 JS(85892,36,611,28),JS(85903,28,673,106),DS(85918,26,727,4),DS(85951,21,767,4),
 JS(85958,24,782,50),JS(85970,25,795,120),HS(85980,25,805,5),
 PS(86031,25,805,5),DS(86047,20,833,5),DS(86070,12,871,5),
 DS(86125,101,1031,5),DS(86218,-107,995,5),DS(86287,-45,1100,5),
 JS(86304,-31,1121,146),JS(86314,-6,1166,175),WS(86337,62,1214,-24),
 WS(86373,173,1169,-64),WS(86401,229,1094,-132),WS(86470,287,956,-96),
 WS(86554,302,489,-122),WS(86601,310,255,-77),WS(86634,281,84,-21),
 WS(86683,240,-170,-13),WS(86715,197,-279,-47),WS(86744,190,-302,-20),
 JS(86773,154,-306,2),JS(86784,112,-309,58),WS(86803,52,-295,-22),
 WS(86874,14,-303,-72),WS(86902,-60,-327,-22),WS(86977,-94,-213,-15),
 JS(87015,-72,-147,21),JS(87026,-49,-133,60),WS(87039,-18,-120,-17),
 JS(87062,23,-117,9),JS(87071,52,-117,56),WS(87085,90,-121,-25),
 WS(87160,120,-91,-16),JS(87176,128,-83,9),JS(87187,138,-75,55),WS(87204,158,-83,-27),
 WS(87271,208,-151,-15),WS(87284,198,-168,-56),WS(87314,172,-212,-32),
 WS(87410,137,-268,-13),WS(87549,49,-337,-9),JS(87564,44,-355,10),
 JS(87575,40,-393,57),DS(87589,32,-427,6),DS(87619,43,-420,6),
 JS(87626,40,-400,32),JS(87635,29,-376,71),WS(87653,13,-315,-31),
 WS(87699,-14,-300,-15),JS(87707,-16,-311,1),JS(87718,-18,-359,75),
 DS(87733,-23,-430,6),DS(87760,-48,-546,6),DS(SQ_LAST,-60,-674,6)};
#undef WS
#undef DS
#undef JS
#undef HS
#undef PS
static int sqHeight(const SqKey*a,int t){
 if(!a->on)return a->h;
 int h=a->on==6?sqBank(a->z):sqTop(a->on,t);
 return h-(a->mode==SQ_HANG||a->mode==SQ_PULL?46:0);
}
static void sqTrack(Shoal*g){
 int f=g->f;
 while(g->key+1<(int)(sizeof(sqFilm)/sizeof(*sqFilm))-1&&f>=sqFilm[g->key+1].frame)g->key++;
 const SqKey*a=sqFilm+g->key,*b=sqFilm+(g->key+1);
 g->x=crNearest(a->x,b->x,a->frame,b->frame,f);
 g->z=crNearest(a->z,b->z,a->frame,b->frame,f);
 g->mode=a->mode;g->on=a->on;
 int A=sqHeight(a,g->t),B=sqHeight(b,g->t);
 if(a->mode==SQ_RUN&&b->mode==SQ_AIR)B=A;
 if(a->mode==SQ_WATER&&b->mode==SQ_AIR)B=-9;
 g->y=crNearest(A,B,a->frame,b->frame,f);
 if(a->mode==SQ_RUN&&a->on==6)g->y=sqBank(g->z);
 if(a->mode==SQ_AIR){
  int t=f-a->frame,d=b->frame-a->frame;
  g->y+=t*(d-t)/6;
 }
 if(g->mode==SQ_PULL)g->lift=clamp(16*(f-a->frame)/(b->frame-a->frame),0,16);
}
static void sqLatch(Shoal*g,int k){
 g->mode=SQ_HANG;g->on=k;g->v=0;g->lift=0;
 g->z=sqDeck[k].z-sqDeck[k].d-9;
 g->y=sqTop(k,g->t)-46;g->face=32;
}
static void sqMove(Shoal*g,int dx,int dz,u32 pad,u32 edge){
 int k=g->on,a=g->mode;
 if(g->cool)g->cool--;
 if(a==SQ_HANG||a==SQ_PULL){
  const SqDeck*p=sqDeck+k;
  g->x=clamp(g->x+dx/2,p->x-p->w+7,p->x+p->w-7);
  if(a==SQ_HANG){
   g->y=sqTop(k,g->t)-46;
   if(edge&16384){g->mode=SQ_AIR;g->v=-1;g->on=0;g->cool=18;g->z-=12;}
   else if(edge&32768){g->mode=SQ_PULL;g->lift=0;}
  }else{
   int t=++g->lift;
   g->y=sqTop(k,g->t)-46+clamp(5*t,0,46);
   g->z=p->z-p->d-9+clamp(t-6,0,10)*4;
   if(t>=16)g->mode=SQ_RUN;
  }
  return;
 }
 if(a==SQ_WATER){
  dx=clamp(dx,-4,4);dz=clamp(dz,-4,4);
  if((edge&32768)&&g->y>=-22){g->mode=SQ_AIR;g->v=13;g->y=-3;}
  else g->y=clamp(g->y+(pad&8192?-4:pad&32768?5:0),-175,-11);
 }else if(a==SQ_RUN&&(edge&32768)){
  g->mode=SQ_AIR;g->v=15;g->on=0;
 }
 int x=clamp(g->x+dx,-495,615),z=clamp(g->z+dz,-738,1360);
 if(!sqSolid(x,g->z,g->y))g->x=x;
 if(!sqSolid(g->x,z,g->y))g->z=z;
 if(g->mode==SQ_RUN){
  if(k==6&&g->z<=-358){g->y=sqBank(g->z);return;}
  if(k<6&&sqInside(k,g->x,g->z,1)){g->y=sqTop(k,g->t);return;}
  g->mode=SQ_AIR;g->v=0;g->on=0;
 }
 if(g->mode==SQ_AIR){
  int old=g->y;
  g->y+=g->v--;
  for(int i=5;i>=1;i--){
   int h=sqTop(i,g->t);
   if(g->v<=0&&old>=h-2&&g->y<=h&&sqInside(i,g->x,g->z,1)){
    g->on=i;g->mode=SQ_RUN;g->v=0;g->y=h;return;
   }
  }
  if(g->z<=-358&&g->y<=sqBank(g->z)){
   g->on=6;g->mode=SQ_RUN;g->v=0;g->y=sqBank(g->z);return;
  }
 }
 if(!g->cool&&dz>0&&g->v<=0)for(int i=1;i<=5;i++){
  const SqDeck*p=sqDeck+i;int h=sqTop(i,g->t),dist=g->z-(p->z-p->d);
  if(abs_i(g->x-p->x)<p->w+2&&dist>=-18&&dist<12&&g->y<h&&g->y>=h-57){
   sqLatch(g,i);return;
  }
 }
 if(g->mode==SQ_AIR&&g->y<=-8){g->mode=SQ_WATER;g->y=-15;g->v=0;}
 if(g->mode==SQ_WATER){
  for(int i=1;i<=3;i++)if(sqInside(i,g->x,g->z,0)&&g->y>-49)g->y=-49;
  if(sqInside(4,g->x,g->z,0)||sqInside(5,g->x,g->z,0)){
   g->x-=dx;g->z-=dz;
  }
  if(g->z<-368){g->z=-368;g->y=-10;}
 }
}
static void sqStep(Shoal*g,int dx,int dz,u32 pad,u32 edge,int timed){
 if(g->done)return;
 int mode=g->mode,x=g->x,z=g->z,depth=g->y;
 g->t++;
 if(g->spark)g->spark--;
 if(g->splash)g->splash--;
 if(timed){g->f++;sqTrack(g);}
 else sqMove(g,dx,dz,pad,edge);
 g->walk=g->x!=x||g->z!=z;
 if(g->walk){g->stride+=2;g->face=crAngle(g->x-x,g->z-z,g->face);}
 if(g->mode==SQ_HANG||g->mode==SQ_PULL)g->face=32;
 if(g->mode==SQ_WATER&&(mode==SQ_AIR||(depth>=-40&&g->y<-40)))g->splash=20;
 if(g->mode==SQ_RUN){
  if(g->on<=5&&g->on>g->stage)g->stage=g->on;
  for(int i=0;i<2;i++){
   int a=g->x-sqNuts[i][0],b=g->z-sqNuts[i][1];
   if(!(g->flags&(1<<i))&&g->on==sqNuts[i][2]&&a*a+b*b<=22*22){
    g->flags|=1<<i;g->spark=15;
   }
  }
 }
 if(!timed){
  if(g->stage==5&&g->mode==SQ_WATER)g->stage=6;
  if(g->stage==6&&g->z<-358&&g->on==6)g->stage=7;
  if(g->stage==7&&g->z<=-666)g->done=1;
  if(g->stage>=7)g->f=clamp(87735+(-g->z-430)/4,87735,SQ_LAST);
  else if(g->stage==6)g->f=clamp(86338+g->gate++,86338,87564);
  else if(g->stage==5)g->f=86138;
  else if(g->on==4)g->f=85944;
  else if(g->on==3)g->f=85848;
  else if(g->on==2)g->f=85674;
  else if(g->on==1)g->f=83014;
  else g->f=g->stage?85060:clamp(SQ_FIRST+g->t,80634,82613);
 }else g->done=g->f==SQ_LAST;
}
