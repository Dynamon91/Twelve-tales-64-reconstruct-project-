// Optional capture-only telemetry. No cart memory writes or game overlays.
#include <stddef.h>
typedef uint32_t u32;
#include "field.h"
static void log_brook(uint32_t *r,unsigned vi){
 static World *w;
 if(!w){
  for(int j=0x3f0000-16;j>=0x3ee000;j-=4){
   World *p=(World*)((char*)r+j);
   if(p->level==28&&p->z==0&&p->x==76&&p->called&&p->friendX==28){w=p;break;}
  }
 }
 if(w&&w->level==28)fprintf(stdout,"%u,%d,%d,%d,%d,%d,%d,%d,%d\n",vi,w->x,w->z,w->h,w->ticks,w->stageTime,w->hit,w->flash,w->burst);
}
