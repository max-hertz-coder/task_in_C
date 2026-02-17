#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* fibocci(char* s, int count){
    int n_0=0, n_1=1, n_new, ukaz=0;
    char* str = (char*)malloc(2*count);
    if(s[0]){
        str[ukaz++]=s[0];
        str[ukaz++]=' ';
    }
    for(int i=1; i<count; i++){
        //printf("char = %c,pos = %d, n_1 = %d\n",s[i], i, n_1);
        while (i > n_1)
        {
            n_new=n_1+n_0;
            n_0=n_1;
            n_1=n_new;
            //printf("n_0 = %d, n_1 = %d, n_new = %d\n", n_0, n_1, n_new);
        }

        if (i == n_1){
            str[ukaz++]=s[i];
            str[ukaz++]=' ';
        }else{
            str[ukaz++]=s[i];
        }
    }
    char* rez = (char*)malloc(ukaz-1);
    for(int i=0;i<ukaz;i++){
        rez[i]=str[i];
        printf("%c", rez[i]);
    }
    return rez;
}

int main(void){
    char* s = (char*)malloc(1001);
    int i=1;
    scanf("%c", &s[0]);
    while(s[i-1]!='\n'){
            scanf("%c", &s[i]);
            //printf("%c", s[i]);
            i++;
    }
    /*for (int j=0; j<i;j++){
        printf("%c", s[j]);
    }*/
    char* str = fibocci(s, i);
    return 0;
}