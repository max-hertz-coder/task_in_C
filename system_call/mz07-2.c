#include <string.h>
#include <stdio.h>

int main(int argc, char **argv) {
    int mnog, red_flag , start, end, x;
    long long sum = 0;
    for (int i = 1; i < argc; i++) {
        //printf("len(%s) = %ld\n", argv[i], strlen(argv[i]));
        red_flag = 0;
        start = 0;
        end = 2;
        mnog = 1;
        x = 0;
        if (argv[i][strlen(argv[i]) - 1] == '-') {
            mnog = -1;
        } else if (argv[i][strlen(argv[i]) - 1] != '+') {
            red_flag = 1;
            continue;
        }
        if (argv[i][strlen(argv[i]) - 2] == 'k'){
            mnog*=1000;
            end = 3;
        }
        if (argv[i][0] == '-'){
            mnog *= -1;
            start = 1;
        } else if (argv[i][0] == '+'){
            start = 1;
        }
        //printf("start = %d konechn = %ld\n", start, (strlen(argv[i]) - end));
        for (int j = start; j <= (strlen(argv[i]) - end); j++) {
            //printf("argv[%d][%d] = %c\n", i, j, argv[i][j]);
            if (argv[i][j] < '0' || argv[i][j] > '9') {
                red_flag = 1;
                break;
            } else {
                x *= 10;
                x += argv[i][j] - '0';
                //printf("argv[%d][%d] = %d\n", i, j, x);
            }
        }
        if (!red_flag) {
            //printf("%d\n", x);
            sum += x * mnog;
        }
    }
    printf("%lld\n", sum);
    return 0;
}