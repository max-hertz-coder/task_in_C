#include <stdio.h>
#include <stdlib.h>

struct A {
  union {
    char x[97];
    double y[12];
  } u;
  char arr[];
} A;

int main(void) {
  struct A *a = malloc(152);
  a->arr[47] = 'a';
  printf("%c\n", a->arr[47]);
  return 0;
}
