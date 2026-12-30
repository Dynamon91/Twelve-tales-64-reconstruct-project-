    static int calls;
    if(Control==0){
      int t=++calls;
      if(t==10) Keys->Value=32;
      if(t==25||t==35||t==45)Keys->Value=4096;
      if(t==80)Keys->Value=64;
      if(t>=120&&t<126)Keys->Value=2;
      if(t==162)Keys->Value=128;
      if(t==165)Keys->Value=32;
      if(t==365)Keys->Value=128;
      if(t==368)Keys->Value=64;
      if(t>=570&&t<588)Keys->Value=1;
      if(t==572||t==585)Keys->Value|=64;
      if(t>=780&&t<791)Keys->Value=2;
      if(t>=820&&t<830)Keys->Value=8;
    }
