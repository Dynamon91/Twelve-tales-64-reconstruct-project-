    static int calls;
    if(Control==0){
      int t=++calls;
      if(t==10) Keys->Value=32;
      if(t==22||t==33||t==45||t==56)Keys->Value=4096;
      if(t==74)Keys->Value=64;
      if(t==1003)Keys->Value=128;
      if(t>=1040&&t<1225)Keys->Value|=8;
      if(t<1245)fprintf(stderr,"poll %d %x\n",t,Keys->Value);
    }
