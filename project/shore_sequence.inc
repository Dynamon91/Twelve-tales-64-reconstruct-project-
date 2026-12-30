static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|2;
 if(t>=22&&t<33) Keys->Value=8|(t==22?128:0);
 if(t>=45&&t<53) Keys->Value=8;
 if(t>=62&&t<74) Keys->Value=8|(t==62?128:0);
 if(t>=94&&t<100)Keys->Value=2;
 if(t>=110&&t<119)Keys->Value=4;
 if(t>=134&&t<140)Keys->Value=1;
}
