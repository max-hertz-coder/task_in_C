#include <stdio.h>

int main(void) {
    int ch;
    while ((ch = getchar()) != EOF) {
        char c = (char)ch;

        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {

            int code;
            if (c >= '0' && c <= '9'){
                code = (c - '0') + 1;
            }      
            else if (c >= 'a' && c <= 'z'){
                code = 11 + (c - 'a');
            }
            else{
                code = 37 + (c - 'A');
            }

            code ^= 8; 
            code &= ~(4); 

            if (code == 0){
                c = '@';
            }
            else if (code == 63){
                c = '#';
            }
            else if (code <= 10){
                c = '0' + (code - 1);
            }
            else if (code <= 36){
                c = 'a' + (code - 11);
            }
            else {
                c = 'A' + (code - 37);
            }

            putchar(c);
        }
    }
    return 0;
}
