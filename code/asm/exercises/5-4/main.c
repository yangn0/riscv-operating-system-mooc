#include <stdio.h>

int main(){
    unsigned int a=0x87654321;
    unsigned int la=a&0x0000ffff;
    unsigned int ha=a>>16;
    printf("%x %x",la,ha);
    return 0;
}