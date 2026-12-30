static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192;
 if(t>=40&&t<44)Keys->Value=32|(t>40?512:0);
 if(t>=68&&t<80)Keys->Value=1;
 if(t>=95&&t<100)Keys->Value=2;
 if(t>=110&&t<114)Keys->Value=32|(t>110?512:0);
 if(t>=133&&t<141)Keys->Value=8|(t==133?128:0);
}
