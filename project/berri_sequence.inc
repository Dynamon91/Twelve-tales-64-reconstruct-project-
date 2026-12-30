static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|8192;
 if(t==35) Keys->Value=1;
 if(t==55) Keys->Value=128;
 if(t>=90&&t<102) Keys->Value=8;
 if(t>=125&&t<129) Keys->Value=32|(t>125?64:0);
 if(t==156||t==193||t==225)Keys->Value=256;
 if(t>=164&&t<173)Keys->Value=8;
 if(t>=200&&t<209)Keys->Value=2;
 if(t>=237&&t<247)Keys->Value=1|(t==237?128:0);
 if(t>=270&&t<282)Keys->Value=4;
}
