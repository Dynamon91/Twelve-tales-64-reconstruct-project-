static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192;
 if(t>=40&&t<44)Keys->Value=32|(t>40?512:0);
 if(t>=65&&t<82)Keys->Value=1;
 if(t>=88&&t<118)Keys->Value=2048|(t<99?9:t<113?6:0);
 if(t==126||t==161)Keys->Value=1024;
 if(t>=136&&t<146)Keys->Value=1;
 if(t>=165&&t<179)Keys->Value=2;
 if(t==187)Keys->Value=4096;
 if(t==211||t==212)Keys->Value=32|(t==212?64:0);
 if(t>=235&&t<254)Keys->Value=1|(t==235?128:0);
 if(t>=263&&t<285)Keys->Value=2;
}
