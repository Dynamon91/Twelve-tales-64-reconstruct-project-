#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define M64P_CORE_PROTOTYPES 1
#include "m64p_frontend.h"
#include "m64p_debugger.h"
#include "m64p_config.h"
#include "lesson3_log.h"
void logmsg(void*p,int l,const char*s){if(l<=2)fprintf(stderr,"%s\n",s);}
static unsigned limit;
void tick(unsigned f){
 uint32_t *r=DebugMemGetPointer(M64P_DBG_PTR_RDRAM),*vi=DebugMemGetPointer(4),*ai=DebugMemGetPointer(6);
 static unsigned last,prev;
 if(getenv("LESSON3_LOG"))log_lesson3(r,f);
 if(getenv("BANK_CHECK")&&f==160){
  FILE *bank=fopen("/tmp/decoded30","wb");
  fwrite((char*)r+0x220000,1,972800,bank);
  fwrite((char*)r+0x90000,1,241728,bank);
  fclose(bank);
 }
 static FILE *vid,*out,*au;
 if(!vid){vid=fopen("/tmp/vi.bin","wb");out=fopen("/tmp/fieldframes","wb");au=fopen("/tmp/audioTest","wb");}
 if(vi[1]==0x110000||vi[1]==0x140000){
  void *p=(char*)r+vi[1]+19200;
  fwrite(p,115200,1,vid);
  if(last!=vi[1]){last=vi[1];fwrite(p,115200,1,out);}
 }
 if(ai[0]!=prev){
  if(getenv("LESSON3_LOG"))fprintf(stderr,"audio buffer change at VI %u\n",f);
  if(!prev&&ai[0]==0x202000)fwrite((char*)r+0x200000,1,5120,au);
  if(getenv("REWARD_RUN")&&f>200&&prev==0x202000&&ai[0]==0x200000){static int once;if(!once++)fwrite((char*)r+0x204000,1,5120,au);}
  prev=ai[0];fwrite((char*)r+prev,1,5120,au);
 }
 if(f>=limit)exit(0);
}
int main(int argc,char**argv){
 limit=atoi(argv[2]);uint8_t *rom=malloc(1<<26);
 if(fread(rom,1,1<<26,fopen(argv[1],"rb"))!=(1<<26))return 1;
 if(CoreStartup(0x020001,"/tmp","/tmp/mupen64plus-core-master/data",0,logmsg,0,0))return 2;
 m64p_handle h;ConfigOpenSection("Core",&h);int x=1;ConfigSetParameter(h,"R4300Emulator",M64TYPE_INT,&x);
 if(CoreDoCommand(M64CMD_ROM_OPEN,1<<26,rom))return 3;
 CoreDoCommand(M64CMD_SET_FRAME_CALLBACK,0,tick);
 int speed=0;CoreDoCommand(M64CMD_CORE_STATE_SET,M64CORE_SPEED_LIMITER,&speed);
 return CoreDoCommand(M64CMD_EXECUTE,0,NULL);
}
