// The uncovered brown floor to the left of the turning character.
// Sample inside the floor seam, well away from the recording margins.
#include <stdio.h>
#include <assert.h>
int main(void){
 static unsigned char rgb[180][320][3];
 for(int i=0;i<=132;i++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
 puts("static const LOFT_MATERIAL Pixel loftBoards[32*16]={");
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
  if(i==2){
   for(int j=0;j<3;j++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
   // The lit forehead between the near ear and eye, then its shaded edge.
   puts("static const LOFT_MATERIAL Pixel loftAuburn[64*16]={");
   for(int v=0;v<16;v++)for(int u=0;u<64;u++){
    int x=182+u*28/64,y=41+v*20/16;
    int color=0;
    for(int k=0;k<3;k++){
     int l=rgb[y][x][k],edge=rgb[45+v/2][225][k];
     int shadow=u<12?12-u:u>39?u-39:0;
     int t=(l*(24-shadow)+edge*shadow)/24;
     color=color*32+t/8;
    }
    printf("0x%04x,%s",color*2+1,u%8==7?"\n":"");
   }
   puts("};");
   // Lit and shadowed fur on the side of the muzzle during the turn.
   puts("static const LOFT_MATERIAL Pixel loftCream[64*16]={");
   for(int v=0;v<16;v++)for(int u=0;u<64;u++){
    int x=179+u*28/64,y=61+v*15/16+(u*4/64);
    unsigned char*q=rgb[y][x];
    printf("0x%04x,%s",(q[0]>>3)*2048+(q[1]>>3)*64+(q[2]>>3)*2+1,u%8==7?"\n":"");
   }
   puts("};");
   for(int j=0;j<3;j++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
  }
  puts(i==0?"static const LOFT_MATERIAL Pixel loftGlove[]={":i==1?"static const LOFT_MATERIAL Pixel loftBlack[]={":"static const LOFT_MATERIAL Pixel loftGold[]={");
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
 puts("static const LOFT_MATERIAL Pixel loftPlaster[]={");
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
 // Sample six clear, narrow strips of plaster and green skirting. Interpolate
 // over the runner and extend to the left as the camera passes the timber.
 for(int i=163;i<=168;i++)assert(fread(rgb,1,sizeof rgb,stdin)==sizeof rgb);
 puts("static const LOFT_MATERIAL Pixel loftLime[64*32]={");
 static const int strip[]={32,52,84,184,218,269};
 for(int v=0;v<32;v++){
  int bands[6][3]={0};
  for(int a=0;a<6;a++){
   int h=143+(strip[a]-160)*5/32;
   int y=(v*h)/32+1;
   for(int k=0;k<3;k++)for(int j=-2;j<=2;j++)bands[a][k]+=rgb[y][strip[a]+j][k];
  }
  for(int u=0;u<64;u++){
   int x=u*5;
   if(x<strip[0])x=strip[0];
   if(x>strip[5])x=strip[5];
   int a=1,t=0;
   while(strip[a]<x)a++;
   int len=strip[a]-strip[a-1],s=x-strip[a-1];
   for(int k=0;k<3;k++)t=t*32+(bands[a-1][k]*(len-s)+bands[a][k]*s)/(40*len);
   printf("0x%04x,%s",2*t+1,u%8==7?"\n":"");
  }
 }
 puts("};");
 // The exposed paving on the left at touchdown. Follow the grout angle.
 puts("static const LOFT_MATERIAL Pixel loftStone[32*16]={");
 for(int v=0;v<16;v++)for(int u=0;u<32;u++){
  int x=29+2*u,y=126+v*2+u/3;
  const unsigned char*q=rgb[y][x];
  printf("0x%04x,%s",(q[0]>>3)*2048+(q[1]>>3)*64+(q[2]>>3)*2+1,u%8==7?"\n":"");
 }
 puts("};");
}
