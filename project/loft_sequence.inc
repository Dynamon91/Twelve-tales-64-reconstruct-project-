static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096;
 if(t>=40&&t<68)Keys->Value=8;
 if(t==92)Keys->Value=128;
 if(t==95)Keys->Value=32;
 if(t>=115&&t<124)Keys->Value=8;
 if(t>=180&&t<187)Keys->Value=2;
 if(t>=220&&t<227)Keys->Value=8|(t==220?128:0);
 if(t==255)Keys->Value=128;
 if(t>=280&&t<305)Keys->Value=2;
 if(t>=330&&t<351)Keys->Value=4;
 if(t>=380&&t<395)Keys->Value=1;
 if(t>=411&&t<420)Keys->Value=1|(t==411?128:0);
 if(t>=440&&t<463)Keys->Value=1;
 if(t>=490&&t<513)Keys->Value=8;
 if(t>=535&&t<547)Keys->Value=2;
 if(t>=568&&t<577)Keys->Value=4;
}
