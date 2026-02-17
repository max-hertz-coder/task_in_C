#include <stdio.h>
#include <stdlib.h>
typedef struct ldr { /* дескриптор ведущего узла */
char key;
int count;
struct ldr *next;
struct trl *trail;
} leader;
typedef struct trl { /* дескриптор ведомого узла */
struct ldr *id;
struct trl *next;
} trailer;
leader *head, *tail; /* два вспомогательных узла */
int lnum; /* счётчик ведущих узлов */
leader *find (char w) {
leader *h = head;
/* барьер на случай отсутствия w */
tail->key = w;
while (h->key != w)
h = h->next;
if (h == tail) {
/* генерация нового ведущего узла */
tail = malloc (sizeof (leader));
/* старый tail становится новым элементом списка */
lnum++;
h->count = 0;
h->trail = NULL;
h->next = tail;
}
return h;
}

void init_list() {
    leader *p, *q;
    trailer *t;
    char x, y;
    head = (leader *) malloc (sizeof (leader));
    tail = head;
    lnum = 0; /* начальная установка */
    while (1) {
        if (scanf ("%c␣%c", &x, &y) != 2)
            break;
        /* включение пары в список */
        p = find (x);
        q = find (y);
        /* коррекция списка */
        t = malloc (sizeof (trailer));
        t->id = q;
        t->next = p->trail;
        p->trail = t;
        q->count += 1;
    }
}

void sort_list() {
    leader *p, *q;
    trailer *t;
    /* В выходной список включаются все узлы с count == 0 */
    p = head;
    head = NULL; /* голова выходного списка */
    while (p != tail) {
        q = p;
        p = q->next;
        if (q->count == 0) {
            /* включение q в выходной список */
            q->next = head;
            head = q;
        }
    }
    q = head; /* есть ведущий узел -> head != NULL */
    while (q != NULL) {
        printf ("%c\n", q->key);
        lnum--;
        t = q->trail;
        q = q->next;
        while (t != NULL) {
            p = t->id;
            p->count -= 1;
            if (p->count == 0) {
                p->next = q; // достаточно для
                q = p; // правильной сортировки
            }
            t = t->next;
        }
    }
    /* lnum == 0 */
}

int main (void) {
init_list ();
sort_list ();
return 0;
}