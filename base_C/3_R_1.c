#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    unsigned int a = 0, b = 1, c;  // Инициализация первых двух чисел Фибоначчи

    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }

    printf("%u\n", (n == 1) ? a : b);  // Вывод n-ого числа Фибоначчи

    return 0;  // Успешное завершение программы
}
