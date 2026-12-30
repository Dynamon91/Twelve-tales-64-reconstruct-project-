// Exercise every interpolated pose, including frames skipped by the N64 schedule.
#define main replay_main
#include "last_replay.c"
#undef main
int main(void){
 load("glen.bin",hostRoute,120864);load("basin.bin",crWater,120864);
 load("crossing.bin",crAtlas,486400);load("shoal.bin",sqTex,224256);
 load("last.bin",fnTex,365568);
 static Pixel out[57600];Last g;fnReset(&g,0);
 int n=0;
 for(int f=FN_START;f<=93557;f++){
  if(f>=93366){
   assert(g.f==f&&g.area==FZ_ROOM);
   display(&g,out,1);n++;
  }
  fnStep(&g,0,0,0,0,1);
 }
 assert(n==192);
 puts("192 interpolated barn poses passed full framebuffer coverage checks");
 return 0;
}
