#include <stdio.h>
#include <stdlib.h>
#include <stddef.h> // для size_t
#include <ctype.h>

/*
Очередь (queue) — это линейный список информации, работа с
которой происходит по принципу FIFO.
Для списка можно использовать статический массив: количество
элементов массива (MAX) — наибольшей допустимой длине
очереди.
Работа с очередью осуществляется с помощью двух функций:
qstore() — поместить элемент в конец очереди;
qretrieve() — удалить элемент из начала очереди;
и двух глобальных переменных:
spos — индекс первого свободного элемента очереди, его
значение < MAX;
rpos — индекс очередного элемента, подлежащего
удалению: “кто первый?”
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct queue {
  char/*T*/ *store;     // where T is the data type you're working with
  size_t size;  // the physical array size
  size_t count; // number of items in queue
  size_t head;  // location to pop from
  size_t tail;  // location to push to
};

struct queue q;

q.store = malloc( sizeof *q.store * SIZE );

if( q.store ){
  q.size = SIZE;
  q.count = q.head = q.tail = 0;
}

int push( struct queue q, T new_value )
{
  if ( q.count == q.size )
  {
    // queue full, handle as appropriate
    return 0;
  }
  else
  {
    q.store[q.tail] = new_value;
    q.count++;
    q.tail = ( q.tail + 1 ) % q.size;
  }
  return 1;
}

int pop( struct queue q, T *value )
{
  if ( q.count == 0 )
  {
    // queue is empty, handle as appropriate
    return 0;
  }
  else
  {
    *value = q.store[q.head];
    q.count--;
    q.head = ( queue.head + 1 ) % q.size;
  }

  return 1;
}

//

int queue[MAX]; // Заведите enum
int spos = 0, rpos = 0;
int qstore (int q) {
if (spos == MAX) {
/* Можно расширить очередь, см. реализацию стека */
printf ("Очередь␣переполнена\n");
return 0;
}
queue[spos++] = q;
return 1;
}
int qretrieve (void) {
if (rpos == spos) { // Очередь пуста
return -1;
}
return queue[rpos++];
int queue[MAX]; // Заведите enum
int spos = 0, rpos = 0;
int qretrieve (void) {
if (rpos == spos) {
printf ("Очередь␣пуста␣\n");
return -1;
}
if (rpos == MAX - 1) {
rpos = 0;
return queue[MAX – 1];
}
return queue[rpos++];
}
Зацикл