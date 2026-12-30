#ifndef BOX_FIT
#include "box_track.h"
#endif
static void boxView(int f,int*k,int*d,int*yaw){
#ifdef BOX_FIT
 const int *p=delta;
#else
 int i=(f-93366)/4;
 const signed char*p=boxTrack[i];
#endif
 *d=clamp(*d+p[0],153,680);
 k[4]+=p[1];k[5]+=p[2];*yaw+=p[3];
}
