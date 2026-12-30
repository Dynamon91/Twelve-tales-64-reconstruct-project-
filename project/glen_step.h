// Source frames 73176 ... 77307. Locations are local to this camera pass.
// All game states use a 25 Hz clock. f is the currently reached film cue.
// While waiting for a player action f stops, but world time continues.
typedef struct {
 int f,t,x,z,h,v,face,stride,walk,move,life,smash,stage,broken,ammo,taken;
 int burst,bx,bz,bh,spin,flip,wet,land,guide,visit,water,done,hitCount;
 int printIndex,walkLength;
 short tracks[16][2];
} Glen;
enum { GPUNCH=1, GSTOMP, GFLICK, GSPIN };
static const short glTeachers[][2]={{0,1120},{0,1120},{-160,1450},{160,1550},{340,1740},{-320,1770},{0,1120},{0,1120},{0,1120}};
static const short glObjectives[][3]={{-260,1480,0},{232,1520,0},{223,1790,77},{-175,1610,0},{-82,1650,0},{-170,1540,0},{120,1220,0}};
static const short glDrops[][2]={{65,1245},{154,1286},{200,1200},{128,1146},{31,1180}};
static const int strikes[]={74142,74990,75694,76318,76536,76574,76806};
static const int glMoves[]={GPUNCH,GSTOMP,GFLICK,GSPIN,GSPIN,GSPIN,GSTOMP};
static void glReset(Glen*g){
 *g=(Glen){.f=73176,.face=32};
}
static int glClose(Glen*g,int x,int z,int d){
 return (x-g->x)*(x-g->x)+(z-g->z)*(z-g->z)<=d*d;
}
static int glTargetX(Glen*g,int i){
 return glObjectives[i][0]+(i>=3&&i<=5?hiSin(g->t/2+17*i)/5:0);
}
static int glTargetZ(Glen*g,int i){
 return glObjectives[i][1]+(i>=3&&i<=5?hiSin(g->t/3+9*i)/8:0);
}
static int glLine(Glen*g){
 int f=g->f;
 static const int spans[][2]={{73495,73524},{73540,73562},{73566,73614},
  {73914,73947},{73962,74016},{74310,74368},{74375,74461},{74470,74504},
  {75215,75267},{75272,75370},{75373,75410},{75965,76046},{76051,76162},
  {76167,76202},{76889,76983},{77211,77253},{77257,77300}};
 for(int i=0;i<17;i++)if(f>=spans[i][0]&&f<spans[i][1])return i==14&&!g->ammo?-1:i;
 if(g->stage==2&&f>=74050)return 4;
 if(g->stage==3&&f>=74515)return 6;
 if(g->stage==4&&f>=75427)return 9;
 if(g->stage==5&&f>=76205&&f<76536)return 12;
 return -1;
}
// XZ key positions in the filmed path. Replay supplies steering and buttons
// through the same contact, jump and attack functions used by the gamepad.
static void glReplay(Glen*g,int *dx,int *dz,u32 *edge){
 static const int track[][3]={
  {73176,0,0},{73197,0,78},{73229,58,158},{73260,34,258},{73291,-9,363},
  {73310,-40,423},{73347,65,568},{73378,122,633},{73409,31,716},{73451,-10,895},{73489,0,1000},
  {73621,0,1000},{73672,-63,1057},{73720,-70,1120},{73768,-96,1180},{73866,-157,1364},
  {73899,-160,1410},{73920,-159,1378},{74024,-159,1378},{74076,-171,1390},{74128,-236,1448},
  {74164,-236,1448},{74195,-186,1455},{74231,-74,1463},{74280,83,1477},{74310,152,1496},
  {74611,152,1496},{74643,192,1450},{74700,124,1438},{74764,175,1452},{74822,102,1388},
  {74884,118,1344},{74960,232,1520},{75047,232,1520},{75103,235,1544},{75182,317,1678},
  {75399,317,1678},{75438,345,1732},{75493,333,1689},{75551,195,1605},{75613,122,1667},
  {75670,200,1768},{75708,200,1768},{75746,126,1808},{75821,-110,1743},{75921,-277,1700},
  {76194,-277,1700},{76241,-253,1671},{76282,-272,1610},{76318,-175,1610},{76361,-220,1577},
  {76417,-263,1691},{76485,-209,1620},{76536,-82,1650},{76574,-170,1540},
  {76630,-194,1655},{76700,-63,1430},{76761,145,1207},{76806,120,1220},
  {76850,120,1220},{76889,65,1245},{76924,154,1286},{76940,200,1200},
  {76957,128,1146},{76998,98,1089},{77048,16,1040},{77091,-80,1044},
  {77135,-47,1016},{77178,0,1020},{77280,0,1020},{77307,0,1064},{77308,0,1064}};
 int f=g->f+1;
 while(g->guide+1<(int)(sizeof track/sizeof track[0])-1&&track[g->guide+1][0]<f)g->guide++;
 const int *a=track[g->guide],*b=track[g->guide+1];
 int t=f-a[0],d=b[0]-a[0];
 *dx=clamp(a[1]+(b[1]-a[1])*t/d-g->x,-6,6);
 *dz=clamp(a[2]+(b[2]-a[2])*t/d-g->z,-6,6);
 *edge=0;
 static const int jumps[]={73286,73889,74025,74507,74637,74976,75427,75683,76792};
 for(int i=0;i<9;i++)if(f==jumps[i])*edge|=32768;
 if(f==74518||f==74649||f==74987||f==76803)*edge|=8192;
 if(f==74142||f==75438||f==75694||f==76318||f==76536||f==76574)*edge|=16384;
}
static int glLock(Glen*g){return g->stage==1||g->stage==8;}
static int glSolid(int x,int z){
 return (abs_i(x+338)<44&&abs_i(z-1364)<40)||(abs_i(x+87)<30&&abs_i(z-101)<28);
}
static int glBankDelta(int x){return clamp(x*2/5,-60,60);}
static void glStep(Glen*g,int dx,int dz,u32 edge,int replay){
 if(g->done)return;
 if(replay)glReplay(g,&dx,&dz,&edge);
 if(glLock(g)){dx=dz=0;edge=0;}
 g->t++;int f=g->f+1;
 if(g->burst)g->burst--;
 if(g->land)g->land--;
 if(g->flip)g->flip--;
 if(g->life&&!--g->life)g->move=0;
 if((edge&32768)&&!g->h&&!g->v){g->v=13;g->move=g->life=0;}
 if((edge&8192)&&g->h>0){g->v=-23;g->move=GSTOMP;g->life=12;}
 if((edge&16384)&&!g->life){
  g->move=g->h?GFLICK:(dx||dz)?GSPIN:GPUNCH;
  g->life=g->move==GSPIN?14:10;
 }
 g->walk=dx||dz;
 if(g->walk){
  g->face=dx>0?(dz>0?40:dz<0?56:48):dx<0?(dz>0?24:dz<0?8:16):dz>0?32:0;
  g->stride+=2;
 }
 if(g->move==GSPIN||g->move==GFLICK)g->spin+=7;else g->spin=0;
 int limit=g->stage?454:190;
 int x=clamp(g->x+dx,-limit,limit),z=clamp(g->z+dz,g->stage?920:0,g->stage?1880:1000);
 if(!glSolid(x,g->z))g->x=x;
 if(!glSolid(g->x,z))g->z=z;
 if(g->v||g->h){
  g->h+=g->v--;
  if(g->h<=0){g->h=g->v=0;g->land=6;}
 }
 int riverZ=g->z-glBankDelta(g->x);
 g->wet=riverZ>=357&&riverZ<447&&!g->h;
 if(g->walk&&!g->h&&g->z>=890){
  g->walkLength+=abs_i(dx)+abs_i(dz);
  if(g->walkLength>=29){
   g->walkLength=0;
   int n=g->printIndex++&15;
   g->tracks[n][0]=g->x+((n&1)?5:-5);
   g->tracks[n][1]=g->z;
  }
 }
 if(g->wet)g->water=1;
 int a=g->stage,tx=glTeachers[a][0],tz=glTeachers[a][1];
 if(!a){
  if(g->z<1000||abs_i(g->x)>130||g->h)f=clamp(f,73176,73488);
  else if(f>=73489)g->stage=1;
 }else if(a==1){
  if(f>=73621){g->stage=2;g->visit=0;}
 }else if(a<=5){
  int from=a==2?73914:a==3?74310:a==4?75215:75965;
  if(f>=from&&!g->visit){
   if(glClose(g,tx,tz,170))g->visit=1;else f=from-1;
  }
  if(g->visit&&!g->flip&&glClose(g,tx,tz,90)&&
   (g->move==GFLICK||(g->move==GSTOMP&&g->land==6)||g->move==GPUNCH))g->flip=25;
 }
 if(a>=2&&a<=6){
  int i=g->broken;
  int ox=glTargetX(g,i),oz=glTargetZ(g,i),oy=glObjectives[i][2];
  int ready=a==6||g->visit;
  int can=ready&&g->move==glMoves[i]&&glClose(g,ox,oz,i==1||i==6?53:80);
  if(g->move==GSTOMP)can=can&&g->land==6;
  if(g->move==GFLICK)can=can&&g->h>=46;
  if(can&&(!replay||f>=strikes[i])){
   g->burst=20;g->bx=ox;g->bz=oz;g->bh=oy;g->broken++;g->hitCount++;
   f=strikes[i];g->life=4;
   if(i<3||i>=5){g->stage++;g->visit=0;}
  }else if(f>=strikes[i])f=strikes[i]-1;
 }
 if(a==7){
  if(f>=76835)for(int i=0;i<5;i++){
   if(!(g->taken&(1<<i))&&glClose(g,glDrops[i][0],glDrops[i][1],22)&&g->h<25){g->ammo++;g->taken|=1<<i;}
  }
  if(f>=77178){
   if(glClose(g,0,1120,155))g->stage=8;else f=77177;
  }
 }
 if(f>=77307){f=77307;g->done=1;}
 g->f=f;
}
