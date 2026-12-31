// Temporary 320 x 180 RGBA5551 targets in 4 MiB RDRAM. The first pair
// reuses the cartridge decoder and dialogue scratch, the ninth uses FN_READY.
// No source frames are embedded. The N64 builds every target from geometry.
static Pixel*motionBuffer(int n){
 static const u32 starts[]={
  0x80040000u,0x8005c200u,0x800ca000u,0x800e6200u,0x80166000u,
  0x801dc000u,0x801f8200u,0x8029e000u,0x80380000u,0x803a5000u,0x803c1200u
 };
 return (Pixel*)starts[n];
}
// Store one extra pose in two non-contiguous unused ranges. The split
// is on row 128 so both pieces remain aligned to complete cache lines.
#define MC_TOP ((unsigned long long*)0x80078400u)
#define MC_FOOT ((unsigned long long*)0x80103000u)
static void motionSplit(Pixel*frame,int save){
 unsigned long long*buf=(unsigned long long*)frame;
 if(save){
  for(int j=0;j<10240;j++)MC_TOP[j]=buf[j];
  for(int j=0;j<4160;j++)MC_FOOT[j]=buf[10240+j];
 }else{
  for(int j=0;j<10240;j++)buf[j]=MC_TOP[j];
  for(int j=0;j<4160;j++)buf[10240+j]=MC_FOOT[j];
 }
}
static void motionAhead(int layer){
 // Render the last view first. Release FN_READY for reuse after the split.
 if(layer==4){motionSplit(FN_READY,1);return;}
 int index=layer<4?layer:layer-5;
 int n=index/4,f=layer<4?93507:93495+n+(n>=9);
 Shoal local={0};
 SqView v={.c={.out=layer<4?FN_READY:motionBuffer(n)},.g=&local};
 landingPass(&v,f,1<<(index%4));
}
