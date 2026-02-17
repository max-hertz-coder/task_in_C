#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int
main(void)
{
    char x_str[65] = {};
    long long x, position;
    int red_flag = 0;
    while (scanf(" %s", x_str) != 0) {
        red_flag = 0;
        x = 0;
        position = 1;
        for (int i = strlen(x_str) - 1; i >=0 ; i--){
            if (x_str[i] == '1'){
                if (__INT64_MAX__ - position < x) {
                    printf("18446744073709551616\n");
                    red_flag = 1;
                    break;
                }
                x += position;
            } else if (x_str[i] == 'a') {
                if (((long long) (1ull << 63)) + position > x) {
                    printf("18446744073709551616\n");
                    red_flag = 1;
                    break;
                }
                x -= position;
            }
            if (__INT64_MAX__ / 3 < position || ((long long) (1ull << 63)) / 3 > position) {
                printf("18446744073709551616\n");
                red_flag = 1;
                break;
            }
            position *= 3;
        }
        if (!red_flag){
            printf("%lld\n", x);
        }
    }
    if (scanf("%s", x_str) != 0) {
        x = 0;
        position = 1;
        for (int i = strlen(x_str) - 1; i >=0 ; i--){
            if (x_str[i] == '1'){
                if (__INT64_MAX__ - position < x) {
                    printf("18446744073709551616\n");
                    red_flag = 1;
                    break;
                }
                x += position;
            } else if (x_str[i] == 'a') {
                if (((long long) (1ull << 63)) + position > x) {
                    printf("18446744073709551616\n");
                    red_flag = 1;
                    break;
                }
                x -= position;
            }
            if (__INT64_MAX__ / 3 < position || ((long long) (1ull << 63)) / 3 > position) {
                printf("18446744073709551616\n");
                red_flag = 1;
                break;
            }
            position *= 3;
        }
        if (!red_flag){
            printf("%lld\n", x);
        }
    }
    return 0;
}