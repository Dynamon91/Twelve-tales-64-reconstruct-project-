#ifndef SWIM_CALIBRATION
#include "swim_track.h"
#endif
static void swimCamera(SqView*v,Last*g){
 int f=g->f,high=clamp(f-91115,0,45);
#ifdef SWIM_CALIBRATION
 const int *d=delta;
#else
 int t=clamp(f-90173,0,1040),i=t/10,r=t%10,d[4];
 for(int j=0;j<4;j++)d[j]=(swimCorrections[i][j]*(10-r)+swimCorrections[i+(i<104)][j]*r)/10;
#endif
 int back=clamp((v->sub?218:253)+high*3+d[0],155,459);
 int h=v->sub?clamp(-63+d[1],-145,-21):clamp(83+high*7+d[1],32,460);
 int foot=(v->sub?111:107)+d[2];
 v->dist=back;v->c.z=1400-back;v->c.y=h;
 v->c.pitch=foot-47-(h-g->h)*222/back;
 v->yaw+=d[3];
}
