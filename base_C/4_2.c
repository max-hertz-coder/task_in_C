/*
Ручьев Максим Владимирович 105 группа

Сдать решение задачи 04-R2-Задача 2
Ограничение времени:	1 с
Ограничение реального времени:	5 с
Ограничение памяти:	64M
Оставшиеся посылки:	15
Задача 04-R2: Задача 2
Дан код программы на языке Ассемблера. Вам необходимо восстановить семантику данной программы и выразить её в виде программы на языке Си.


extern io_get_dec, io_get_char
extern io_print_dec, io_newline

section .data
    a dd f1, f2, 0, f3, 0, f4

section .text

global main
main:
    push      ebp
    call      io_get_dec
    push      eax
    call      io_get_char
    push      eax
    call      io_get_dec
    mov       ebx, eax
    pop       ecx
    pop       eax
    sub       cl, 42
    movzx     ebp, cl
    lea       ebp, [a + 4 * ebp]
    call      [ebp]
    call      io_print_dec
    call      io_newline
    pop       ebp
    xor       eax, eax
    ret

f1:
    imul      eax, ebx
    ret

f2:
    add       eax, ebx
    ret

f3:
    sub       eax, ebx
    ret

f4:
    cdq
    idiv      ebx
    ret
Известно, что на вход программе подаются два целых числа, разделенных символом. Числа по модулю не превосходят 20000, а символ таков, что все операции с памятью, производимые данной программой корректны.
*/


#include <stdio.h>

// Функция для ввода десятичного числа (аналог io_get_dec)
int io_get_dec(void) {
    int num;
    scanf("%d", &num);
    return num;
}

// Функция для ввода символа (аналог io_get_char)
char io_get_char(void) {
    char c;
    // Пропускаем пробелы перед символом операции
    do {
        c = getchar();
    } while (c == ' ' || c == '\t' || c == '\n');
    return c;
}

// Функция для вывода десятичного числа (аналог io_print_dec)
void io_print_dec(int num) {
    printf("%d", num);
}

// Функция для вывода перевода строки (аналог io_newline)
void io_newline(void) {
    printf("\n");
}

// Остальной код программы остается без изменений
int f1(int a, int b) {
    return a * b;
}

int f2(int a, int b) {
    return a + b;
}

int f3(int a, int b) {
    return a - b;
}

int f4(int a, int b) {
    return a / b;
}

int (*a[])(int, int) = {f1, f2, NULL, f3, NULL, f4};

int main(void) {
    int first_num = io_get_dec();
    char op = io_get_char();
    int second_num = io_get_dec();
    
    int index = op - 42;
    int (*func)(int, int) = a[index];
    int result = func(first_num, second_num);
    
    io_print_dec(result);
    io_newline();
    
    return 0;
}


/*
Ввод Вывод
5*3  15
4*8  32
4+8  12
8-4  4
8/4  2
*/