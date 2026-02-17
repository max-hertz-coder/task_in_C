#include <stdio.h>
inline static int max (int a, int b) {
return a > b ? a : b;
}
int main (void) {
int x = 5, y = 17;
printf ("Maximum␣of␣%d␣and␣%d␣is␣%d\n",
x, y, max (x, y));
return 0;
}

//При типичной реализации inline программа будет
//преобразована как

#include <stdio.h>
inline static int max (int a, int b) {
return a > b ? a : b;
}
int main (void) {
int x = 5, y = 17;
printf ("Maximum␣of␣%d␣and␣%d␣is␣%d\n",
x, y, (x > y ? x : y));
return 0;
}