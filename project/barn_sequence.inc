static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096;
 if(t>=40&&t<68)Keys->Value=8;
 if(t==92)Keys->Value=128;
 if(t==95)Keys->Value=32;
 if(t>=115&&t<124)Keys->Value=8;
 if(t>=177&&t<209)Keys->Value=8;
 if(t==198)Keys->Value|=128;
 if(t==226)Keys->Value=128;
 if(t>=247&&t<262)Keys->Value=4;
 if(t>=280&&t<287)Keys->Value=1;
 if(t>=295&&t<306)Keys->Value=8;
 if(t>=310&&t<317)Keys->Value=8|(t==310?128:0);
 if(t==345)Keys->Value=128;
 if(t==348)Keys->Value=32;
}
