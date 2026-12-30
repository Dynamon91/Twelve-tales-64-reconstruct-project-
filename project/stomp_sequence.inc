static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|2048;
 if(t>=24&&t<50)Keys->Value=8;
 if(t>=235&&t<243)Keys->Value=2;
 if(t==250) Keys->Value=32|1024;
 if(t>=294&&t<310)Keys->Value=1;
 if(t==318)Keys->Value=32|1024;
}
