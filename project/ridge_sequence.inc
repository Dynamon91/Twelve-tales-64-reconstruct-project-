static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|4;
 if(t>=2400&&t<2750&&t%29==0) Keys->Value=128;
 if(t>=3100&&t<3120) Keys->Value=4|(t==3105?128:0);
}
