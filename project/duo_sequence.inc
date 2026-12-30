static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|256;
 if(t==53) Keys->Value=32|64;
 if(t==100)Keys->Value=32|1024;
 if(t>=146&&t<155)Keys->Value=2;
 if(t>=170&&t<182)Keys->Value=1;
 if(t>=192&&t<205)Keys->Value=8;
 if(t>=216&&t<226)Keys->Value=4;
}
