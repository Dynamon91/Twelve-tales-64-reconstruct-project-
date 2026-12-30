// The eight lobes share one set of rings. Alternate radii form the grooves.
// The local front and rear halves use separate samples of the same pumpkin.
static void pumpkinBody(BrookCam*c,int x,int y,int z,int yaw,int tilt,int squash){
 L3Rig r=glRig(c,x,y,z,yaw,tilt);
 static const int height[]={0,5,21,34,41,38};
 static const int radius[]={2,23,33,27,13,1};
 BrookPoint prev[17],next[17];
 for(int j=0;j<6;j++){
  int h=height[j]*(64-squash)/64;
  int rad=radius[j]*(128+squash)/128;
  for(int i=0;i<=16;i++){
   int a=i*4-16,k=rad*(i&1?16:14)/16;
   int u=clamp(32+hiSin(a)*31/256,0,63);
   next[i]=l3Point(&r,hiSin(a)*k/256,71+h,-hiSin(a+16)*k/256,u,15-height[j]*15/41);
  }
  if(j)for(int i=0;i<16;i++){
   BrookPoint a=prev[i],b=prev[i+1],d=next[i+1],e=next[i];
   if((b.x-a.x)*(e.y-a.y)-(b.y-a.y)*(e.x-a.x)<0)
    bquad(c,a,b,d,e,i<8?FN_JACK:FN_RIND,15,j==1||(i==1&&j<3));
  }
  for(int i=0;i<=16;i++)prev[i]=next[i];
 }
 int stem=38*(64-squash)/64;
 glBand(&r,stem,stem+7,7,4,7,0,GL_LEAF,7);
 glBand(&r,stem+7,stem+13,4,2,7,0,GL_LEAF,7);
}
// Measured centers, diameter, floor contact line and estimated rotation.
// The corner camera cuts before the run across the barn. No interpolation
// across that cut or across the occlusion behind the lower crate.
typedef struct {int f;short x,y,w,floor,angle;} PumpkinPose;
static const PumpkinPose pumpkinPath[]={
 {92854,165,184,64,201,32},{92862,166,184,64,201,32},{92870,164,168,67,197,31},
 {92878,165,94,58,197,28},{92886,165,103,48,189,22},{92889,164,119,42,183,20},
 {92926,169,96,23,110,4},{92934,145,97,32,110,1},{92942,107,99,42,115,3},
 {92950,111,113,47,129,15},{92958,119,88,49,105,24},{92966,99,80,54,101,31},
 {92974,87,80,54,101,32},{92982,82,96,50,113,32},{92990,82,97,43,113,33},
 {92998,78,87,44,106,35},{93006,74,77,47,98,35},{93014,60,58,46,87,32},
 {93022,49,74,43,91,31},{93030,47,87,44,103,32},{93038,47,79,43,94,32},
 {93046,46,62,40,86,32},{93054,66,50,39,80,31},{93062,112,58,36,82,28},
 {93070,151,72,37,96,16},{93078,215,58,42,114,11},{93086,228,135,49,146,3},
 {93094,226,113,46,134,0},{93102,196,70,43,125,1},{93110,205,108,38,122,16},
 {93118,206,106,39,119,28},{93126,212,105,36,119,32},{93134,209,94,35,111,32},
 {93142,184,75,35,99,20},{93150,169,93,35,106,24},{93158,182,85,36,104,10},
 {93166,180,73,36,97,2},{93174,172,49,38,89,0},{93182,208,20,40,76,1},
 {93190,268,45,38,66,0},{93198,225,62,39,82,0},{93206,202,76,39,91,0},
 {93214,204,62,39,85,0},{93222,192,62,39,87,0},{93230,134,29,44,98,0},
 {93238,136,23,58,118,9},{93246,142,113,64,131,12},{93254,133,114,64,137,28},
 {93262,134,114,68,137,32},{93270,143,113,68,137,32},{93278,158,67,55,127,33},
 {93286,162,94,49,118,28},{93294,153,124,49,140,32},{93302,145,111,49,132,32},
 {93310,133,129,48,148,34},{93318,110,180,50,201,30},{93326,92,167,43,191,30},
 {93334,85,102,39,121,33},{93342,84,95,40,117,33},{93350,46,80,43,115,34},
 {93358,31,34,40,96,31},{93365,-14,48,40,87,30}
};
static int pumpkinMix(int a,int b,int t,int span){return a+(b-a)*t/span;}
static void pumpkinReplay(BrookCam*c,int f){
 if(f<92854||f>93365||(f>92889&&f<92926))return;
 int i=1;
 while(pumpkinPath[i].f<f)i++;
 const PumpkinPose*a=pumpkinPath+i-1,*b=a+1;
 int t=f-a->f,n=b->f-a->f;
 int x=pumpkinMix(a->x,b->x,t,n),y=pumpkinMix(a->y,b->y,t,n);
 int w=pumpkinMix(a->w,b->w,t,n),floor=pumpkinMix(a->floor,b->floor,t,n);
 int angle=pumpkinMix(a->angle,b->angle,t,n);
 int d=222*64/w,clearance=clamp(floor-y-w/3,0,90);
 BrookCam lens=*c;lens.x=0;lens.z=0;lens.aim=x;lens.y=0;
 lens.pitch=floor-47;
 l3Shade(&lens,0,d,clamp(27-clearance/5,10,27));
 lens.pitch=y-47;
 pumpkinBody(&lens,0,-20,d,angle,clamp((a->y-b->y)/9,-3,3),clearance<3?7:0);
}
