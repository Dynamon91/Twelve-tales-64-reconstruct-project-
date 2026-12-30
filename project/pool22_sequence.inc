static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|1;
 if(t>=20&&t<35) Keys->Value=8;
 if(t>=235&&t<251) Keys->Value=1|(t==235?128:0);
 if(t>=265&&t<282) Keys->Value=8;
 if(t>=287&&t<370) Keys->Value=64|(t<316?1:2);
 if(t>=392&&t<396) Keys->Value=2|(t==392?128:0);
}
