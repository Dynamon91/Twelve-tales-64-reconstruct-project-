static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=4096|16;
 if(t==11) Keys->Value=128;
}
