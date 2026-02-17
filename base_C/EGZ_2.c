#include <stdio.h>
#include <stdlib.h>

unsigned int step(int i){
    unsigned int rez=1;
    for(int j = 0; j<i;j++){
        rez*=32;
    }
    return rez;
}

int main(void){
    unsigned char N[4];
    unsigned int k, m=0;
    scanf("%u", &k);
    for (int i = 3; i>=0; i--){
        N[i]=k%32;
        printf("%d ", N[i]);
        k/=32;
    }
    printf("\n");

    for (int i = 0; i<4;i++){
        m+=N[i]*step(i);
        printf("%d\n", N[i]);
    }
    printf("%u", m);
    return 0;
}