// The uncovered brown floor to the left of the turning character.
// Sample inside the floor seam, well away from the recording margins.
#include <stdio.h>
#include <assert.h>
int main(void){
 static unsigned char rgb[180][320][3];
 for(int i=0;i<=132;i++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
 puts("static const Pixel loftBoards[32*16]={");
 for(int v=0;v<16;v++){
  for(int u=0;u<32;u++){
   int x=36+2*u,y=46+v*5;
   int t=0;
   for(int k=0;k<3;k++){
    int sum=0;
    for(int j=-1;j<=1;j++)sum+=rgb[y+j][x][k]+rgb[y+j][x+1][k];
    t=t*32+(sum/48);
   }
   printf("0x%04x,",t*2+1);
  }
  puts("");
 }
 puts("};");
 // Interior patches on the glove, shoe and yellow back panel.
 for(int i=0;i<3;i++){
  if(i==2)for(int j=0;j<6;j++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
  puts(i==0?"static const Pixel loftGlove[]={":i==1?"static const Pixel loftBlack[]={":"static const Pixel loftGold[]={");
  for(int v=0;v<(i==0?8:4);v++)for(int u=0;u<64;u++){
   int x=i==0?182+u/6:i==1?186+u/9:185+u/12;
   int y=i==0?117+v:i==1?137+v:90+v;
   const unsigned char*p=rgb[y][x];
   printf("0x%04x,%s",(p[0]>>3)*2048+(p[1]>>3)*64+(p[2]>>3)*2+1,u%8==7?"\n":"");
  }
  puts("};");
 }
 // Record four clear vertical bands as the camera tilts up. Interpolate
 // between their measured colors to avoid baking props into the wall.
 int tone[4][24][3]={0};
 for(int f=139;f<=162;f++){
  assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
  if(f!=153&&f!=159&&f!=162)continue;
  for(int n=0;n<4;n++){
   if((n==0&&f!=162)||(n==1&&f!=153)||(n>1&&f!=159))continue;
   for(int y=0;y<24;y++)for(int k=0;k<3;k++){
    int x=n==0?38:n==1?209:n==2?214:278;
    int row=3+y*173/23;
    if(n==0&&row<39)row=39;
    for(int j=-2;j<=2;j++)tone[n][y][k]+=rgb[row+j][x][k];
   }
  }
 }
 puts("static const Pixel loftPlaster[]={");
 for(int v=0;v<24;v++)for(int u=0;u<64;u++){
  int stops[]={0,27,46,63},j=1,pixel=0;
  while(u>stops[j])j++;
  int span=stops[j]-stops[j-1],s=u-stops[j-1];
  for(int k=0;k<3;k++){
   int c=(tone[j-1][v][k]*(span-s)+tone[j][v][k]*s)/(5*span);
   pixel=pixel*32+(c>>3);
  }
  printf("0x%04x,%s",2*pixel+1,u%8==7?"\n":"");
 }
 puts("};");
}
