#include <stdio.h>
#include <math.h>


int main(void){
    char c;
    scanf("%c", &c);
    while(c!= '\0'){
        if ((c>='a' && c<='z') || (c>='A' && c<='Z') || (c>='1' && c<='9')){
            c^=4;
            c&=(int)pow(2, 7)-3;
            if (c==63){
                printf("#");
            }
            else if (c==0){
                printf("@");
            }else{
                printf("%c", c);
            }
            
        }
        scanf("%c", &c);
    }
    return 0;
}