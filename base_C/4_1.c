/*
Ручьев Максим Владимирович 105 группа
Сдать решение задачи 04-R1-Задача 1
Ограничение времени:	1 с
Ограничение реального времени:	5 с
Ограничение памяти:	64M
Оставшиеся посылки:	14
Задача 04-R1: Задача 1
Дан код программы на языке Ассемблера. Вам необходимо восстановить семантику данной программы и выразить её в виде программы на языке Си.


extern io_get_udec, io_print_udec, io_newline

section .text

global main
main:
    call  io_get_udec
    call  f
    call  io_print_udec
    call  io_newline
    xor   eax, eax
    ret

f:
    cmp   eax, 0
    jnz   rec
    mov   eax, 1
    ret
rec:
    dec   eax
    call  f
    lea   eax, [eax + 2 * eax]
    ret
Известно, что входное число находится в диапазоне от 0 до 20 включительно.
*/

#include <stdio.h>
#include <stdint.h>

// Организуем ввод числа
int io_get_udec(void) {
    unsigned int value;
    scanf("%u", &value);
    return value;
}

// Вывод числа
void io_print_udec(unsigned int value) {
    printf("%u", value);
}

// Новая строка
void io_newline(void) {
    printf("\n");
}

unsigned int res(unsigned int val) {
    return val + 2 * val;   // lea eax, [eax + 2*eax]
}

unsigned int f(unsigned int n) {
    if (n == 0) {          // cmp eax, 0 / jnz rec
        return 1;          // mov eax, 1 / ret
    } else {
        n = n - 1;         // dec eax
        unsigned int result = f(n); // call f
        return res(result); 
    }
}

int main(void) {
    unsigned int num;
    num = io_get_udec();     // call io_get_udec
    
    unsigned int result = f(num); // call f
    
    io_print_udec(result); // call io_print_udec 
    io_newline();          // call io_newline
    return 0;              // xor eax, eax / ret
}

/*
Ввод Вывод
1   3
2   9
3   27
4   81
*/