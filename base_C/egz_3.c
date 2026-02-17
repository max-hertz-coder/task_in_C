#include <stdio.h>

int main(void) {
    int n = 618527444;
    while (n > 0) {
        printf("%d", n % 3);
        n /= 3;
    }
}