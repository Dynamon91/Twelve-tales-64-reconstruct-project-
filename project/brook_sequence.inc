static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|1024;
 if(t>=105&&t<328)Keys->Value=(unsigned)(t<156?28:t<194?42:t<225?56:t>=243&&t<262?28:42)<<24;
 if(t>=116&&t<129)Keys->Value|=228u<<16;
 if(t>=222&&t<231)Keys->Value|=214u<<16;
 if(t>=231&&t<240)Keys->Value|=42u<<16;
 if(t>=282&&t<294)Keys->Value|=228u<<16;
}
