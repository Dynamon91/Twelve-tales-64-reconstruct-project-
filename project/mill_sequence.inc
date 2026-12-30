static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|8;
 if(t>=990&&t<999)Keys->Value=8;
 if(t>=1010&&t<1019)Keys->Value=8|(t==1010?128:0);
 if(t>=1030&&t<1038)Keys->Value=8;
 if(t>=1055&&t<1060)Keys->Value=1;
 if(t>=1070&&t<1082)Keys->Value=4;
}
