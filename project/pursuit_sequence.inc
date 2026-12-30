static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|1;
 if(t>=20&&t<35) Keys->Value=8;
 if(t>=235&&t<251) Keys->Value=1|(t==235?128:0);
 if(t>=265&&t<282) Keys->Value=8;
 if(t>=287&&t<330) Keys->Value=64|1;
 if(t>=330&&t<835){
  static const int dir[]={4,2,8,1};
  Keys->Value=64|dir[((t-330)/16)%4];
 }
 if(t>=835&&t<860)Keys->Value=64|2;
 if(t>=877&&t<881) Keys->Value=2|(t==877?128:0);
}
