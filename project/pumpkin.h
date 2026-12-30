// The cage remains shut. The right crate alone can release the pumpkin.
static int barnBox(World*w,int x,int z){
 return barnDeck(x,z)&&(x<0||!w->pump);
}
static int cageTop(int x,int z){return abs_i(x)<67&&z>440;}
static int pumpkinX(World*w){return 36+abs_i(w->pump%100-50);}
static int pumpkinLift(World*w){
 int u=w->pump%32;
 return u*(32-u)/8;
}
static void pumpkinTick(World*w){
 if(w->level!=17||!w->pump)return;
 if(++w->pump>=1632)w->pump=32;
 if(w->cool)--w->cool;
 if(w->pump>24&&!w->cool&&w->h<25&&w->z<=422&&abs_i(w->z-383)<34&&abs_i(w->x-pumpkinX(w))<34){
  if(w->damage<3)++w->damage;
  w->cool=58;w->vx=w->x<pumpkinX(w)?-11:11;w->vz=-8;w->vy=9;
 }
}
