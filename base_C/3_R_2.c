/*
Ручьев Максим ВЛадимирович


Сдать решение задачи 03-R1-Обратная задача 1
Ограничение времени:	1 с
Ограничение реального времени:	5 с
Ограничение памяти:	64M
Оставшиеся посылки:	16
Задача 03-R1: Обратная задача 1
Дан код программы на языке Ассемблера. Вам необходимо восстановить семантику данной программы и выразить её в виде программы на языке Си.


extern io_get_dec, io_print_udec, io_newline

section .text

global main
main:
    call      io_get_dec
    mov       ecx, eax

    mov       ebx, 1
    xor       eax, eax

.label:
    xor       eax, ebx
    xor       ebx, eax
    xor       eax, ebx

    add       ebx, eax
    loop      .label

    call      io_print_udec
    call      io_newline

    xor       eax, eax
    ret
                
Известно, что входное число находится в диапазоне от 1 до 40 включительно.

*/

#include <stdio.h>
#include <stdint.h>
// Организуем ввод числа
int io_get_dec(void) {
    int value;
    scanf("%u", &value);
    return value;
}
//Вывод ЧИсла
void io_print_udec(unsigned int value) {
    printf("%u", value);
}
//Новая строка
void io_newline(void) {
    printf("\n");
}


int main(void) {
    int n = io_get_dec();  // Получаем входное число (1-40)
    int a = 0;             // eax
    int b = 1;             // ebx

    for (int i = 0; i < n; i++) {
        // Обмен значений a и b с помощью XOR
        a ^= b;
        b ^= a;
        a ^= b;
        
        // b = a + b (новое число Фибоначчи)
        b += a;
    }

    io_print_udec(a);
    io_newline();

    return 0;
}