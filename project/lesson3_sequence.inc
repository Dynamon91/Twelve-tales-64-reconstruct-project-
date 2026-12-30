static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|128;
 if(t>=16&&t<26)Keys->Value=1;
 if(t>=26&&t<36)Keys->Value=2;
 if(t>=113&&t<154)Keys->Value=8;
 if(t>=154&&t<187)Keys->Value=28u<<24;
 if(t>=185&&t<191)Keys->Value|=1;
 if(t>=203&&t<225)Keys->Value=200u<<24;
 if(t==182||t==207)Keys->Value|=128;
 if(t==323||t==376)Keys->Value=32|1024;
 if(t==395)Keys->Value=16;
 if(t==613)Keys->Value=64;
}
