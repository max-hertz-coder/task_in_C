#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


struct stack {
    int sp; /* Текущая вершина стека */
    int sz; /* Размер массива */
    char *stack;
} stack = { .sp = -1};


static int isempty (void) {
return stack.sp == -1;
}

static void push(char c) {
    if (stack.sz == stack.sp + 1) {
        stack.sz = 2*stack.sz + 1;
        stack.stack = (char *) realloc(stack.stack, stack.sz*sizeof(char));
    }
    stack.stack[++stack.sp] = c;
    }

static char pop(void) {
    if (stack.sp < 0) {
        fprintf(stderr, "Cannot pop: stack is empty\n");
        return 0;
    }
    return stack.stack[stack.sp--];
    }
    /*В этой функции делается проверка, на пустоту стека.
    Чтобы проверить пуст стек или нет, заведем еще одну функцию:*/
    static int isempty(void) {
    return stack.sp == -1;
    }


int main(void) {
    char c, op;
    while (c = getop()){
        /*переменная-буква выводится сразу*/
        if (isalpha(c))
            putchar(c);
        /*скобка заносится в стек операций */
        else if (c =='(')
            push(c);
        /*операция заносится в стек в зависимости от приоритета*/
        /*скобка заносится в стек операций */
        else if (c =='(')
            push(c);
        else if (isop(c)){
            while (!isempty()){
                op = pop();
                /*заносим в стек, если больший приоритет*/
                if (prio(c) > prio(op)){
                push(op);
                break;
                } else
                /*иначе выталкиваем операцию из стека*/
                putchar(op);
            }
            push(c);
        /*скобка выталкивает операции до парной скобки*/
        }else if (c == ')')
            while ((op=pop()) != '(')
        putchar(op);
    }
    /*вывод остатка операций из стека*/
    while (!isempty())
        putchar(pop());
    putchar('\n');
    return 0;
}