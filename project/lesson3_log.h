// Optional capture-only telemetry. No cart memory writes or game overlays.
#include <stddef.h>
typedef uint32_t u32;
#include "field.h"
static void log_lesson3(uint32_t *r,unsigned vi){
 static World *w;
 if(!w){
  for(int j=0x3f0000-16;j>=0x3ee000;j-=4){
   World *p=(World*)((char*)r+j);
   if(p->level==30&&p->target==70577){w=p;break;}
  }
 }
 if(w&&w->level==30)fprintf(stdout,"%u,%d,%d,%d,%d,%d,%d,%d,%d\n",vi,w->x,w->z,w->h,w->ticks,w->lesson,w->launched,w->book,w->wait);
}
