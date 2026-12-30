static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|64;
 if(t>=16&&t<22)Keys->Value=8;
 if(t>=22&&t<30)Keys->Value=28u<<24;
 if(t>=44&&t<63)Keys->Value=228u<<24;
 if(t>=50&&t<59)Keys->Value|=242u<<16;
 if(t>=191&&t<694)Keys->Value=(unsigned)(t<203?42:t<245?28:t<298?14:t<317?28:t<429?14:t<484?28:t<558?14:t<595?28:t<664?14:84)<<24;
 if(t>=675&&t<698)Keys->Value|=228u<<16;
 if(t>=205&&t<212)Keys->Value|=14u<<16;
 if(t==195||t==613||t==635||t==662)Keys->Value|=128;
 if((t>=229&&t<273)||(t>=321&&t<528))Keys->Value|=64;
}
