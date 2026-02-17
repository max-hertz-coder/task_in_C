#include <stdio.h>


int main(void) {
	// your code goes here
    double x, y;
    scanf("%lf %lf", &x, &y);
    if (x < 2 || x > 5 || y < 1 || y > 7){
        printf("0");
        return 0;
    }
    else if(x >= 3 && x <= 5 && y >= 1 && y <= 3){
        double y_1;
        y_1 = x - 2;
        if(y_1 > y){
            printf("0");
            return 0;
        }

    }
    printf("1");
    return 0;
}

