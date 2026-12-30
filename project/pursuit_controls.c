#include <stdio.h>
typedef struct{unsigned Value;} Buttons;
static void input(int Control, Buttons *Keys){
#include "pursuit_sequence.inc"
}
int main(void){
 for(int i=0;i<10000;i++){Buttons b={0};input(0,&b);fwrite(&b,4,1,stdout);}
}
