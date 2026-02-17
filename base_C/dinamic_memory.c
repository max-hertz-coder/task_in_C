/*Поскольку результат операции sizeof имеет тип size_t и равен
длине операнда в байтах, в качестве size можно использовать
результат операции sizeof.*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *p;
p = (char *) malloc (1000 * sizeof (char));
int *p;
p = malloc (50 * sizeof (int));


int main (void) {
    int t;
    char *s = malloc (80 * sizeof (char));
    if (!s) {
    fprintf (stderr, "требуемая␣память␣не␣выделена\n");
    return 1; /* исключительная ситуация */
    }
    fgets (s, 80, stdin); s[strlen (s) - 1] = '\0';
    // посимвольный вывод перевернутой строки на экран
    for (t = strlen(s) - 1; t >= 0; t--)
    putchar (s[t]);
    free (s);
    return 0;
}

/*

Состав функций динамического распределения памяти
(заголовочный файл <stdlib.h>).
void *malloc (size_t size);
void free (void *p);
void *realloc (void *p, size_t size);
void *calloc(size_t num, size_t size);
Функция void *realloc (void *p, size_t size) сначала
выполняет free (p), а потом p = malloc (size), возвращая
новое значение указателя p. При этом значения первых size
байтов новой и старой областей совпадают.
*/

#include <stdio.h>
#include <stdlib.h>
int main (void) {
int *p = (int*) malloc (sizeof(int));
int *q = (int*) realloc (p, sizeof(int));
*p = 1;
*q = 2;
if (p == q)
printf ("%d %d\n", *p, *q);
return 0;
}

// $ clang -O2 realloc.c && ./a.out
// 1 2