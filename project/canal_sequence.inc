static int calls;
if(Control==0){
 int t=++calls;
 if(t==10) Keys->Value=32|4096|8192|512;
 if(t>=35&&t<49)Keys->Value=8;
 if(t>=65&&t<78)Keys->Value=2;
 if(t==66)Keys->Value|=128;
 if(t>=94&&t<109)Keys->Value=8;
 if(t==125)Keys->Value=32|1024;
 if(t>=148&&t<173)Keys->Value=4;
 if(t>=180&&t<207)Keys->Value=2;
 if(t==189)Keys->Value|=128;
 if(t>=224&&t<255)Keys->Value=1;
}
