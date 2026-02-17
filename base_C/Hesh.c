#define MAX 701 /* размер хеш-таблицы */
struct htype {
int key; /* ключ */
int val; /* значение элемента данных */
struct htype *next; /* указатель на следующий элемент
цепочки */
struct htype *prvs; /* указатель на предыдущий элемент цепочки */
};
struct htype *index[MAX];

#define MAX 701 /* размер хеш-таблицы */
static inline int hash (int key) {
return key % MAX;
}
/* инициализация хеш-таблицы */
void init (void) {
int i;
for (i = 0; i < MAX; i++)
index[i] = NULL; /* массив начал цепочек */
}

/* Вычисление хеш-адреса и поиск по ключу k:
если элемент с ключом k найден, возвращаем указатель
на него, если нет, возвращаем NULL */
struct htype *search (int k) {
/* вычисление хеш-адреса */
int h = hash (k);
/* поиск ключа k */
if (index[h]) {
struct htype *p = index[h];
do {
if (p->key == k)
return p;
else
p = p->next;
} while (p);
}
return NULL;
}

/* Порождение нового элемента цепочки и возврат указателя
на него */
struct htype *new (void) {
struct htype *p;
p = malloc (sizeof (struct htype));
if (!p)
abort ();
p->key = -1;
p->val = 0;
p->next = NULL;
p->prvs = NULL;
return p;
}

/* Вычисление хеш-адреса и поиск по ключу k: если элемент с ключом k
найден, возвращаем значение true и указатель на найденный элемент;
если элемент не найден, возвращаем значение false и указатель на
последний элемент либо NULL, если цепочка пустая */
static bool search_internal (int k, struct htype **r) {
struct htype *p, *q;
if ((p = index[hash (k)]) != NULL) {
do {
if (p->key == k) {
*r = p;
return true;
}
else
q = p, p = p->next;
} while (p);
*r = q;
} else
*r = NULL;
return false;
}

void insert (int k, int v) {
struct htype *p, *q;
/* Если элемент с ключом k уже имеется в цепочке,
изменяем его значение на v */
if (search_internal (k, &p))
p->val = v;
else {
/* Если элемента с ключом k в цепочке нет */
/* порождение и инициализация нового элемента цепочки */
q = new ();
q->key = k;
q->val = v;
/* Включение порожденного элемента в цепочку */
if (p) {
p->next = q;
q->prvs = p;
} else
index[hash (k)] = q;
}
}

void delete (int k, int v) {
struct htype *p;
if (search_internal (k, &p)) {
if (p->prvs)
p->prvs->next = p->next;
else
index[hash (k)] = p->next;
if (p->next)
p->next->prvs = p->prvs;
free (p);
}
/* иначе ничего не нашли, удалять не нужно */
}

#define m 1999
struct htype {
int key; /* ключ */
int val; /* значение элемента данных */
} *index[m];
/* Поиск элемента */
struct htype *search (int k) {
int i = 0, j;
do {
j = hash (k, i);
if (index[j] && index[j]->key == k)
return index[j];
} while (index[j] && ++i < m);
return NULL;
}

/* Добавление элемента */
int insert (int k, int v) {
int i = 0, j;
do {
j = hash (k, i);
if (index[j] && index[j]->key == k) {
index[j]->val = v;
return j;
}
} while (index[j] && ++i < m);
/* Таблица может оказаться заполненной */
if (i == m)
return -1; /* Или расширим index */
index[j] = new ();
index[j]->key = k, index[j]->val = v;
return j;
}


/* Внутренний поиск: вернем индекс массива */
static int search_internal (int k) {
int i = 0, j;
do {
j = hash (k, i);
if (index[j] && index[j]->key == k)
return j;
} while (index[j] && ++i < m);
return -1;
}
/* Внешний поиск легко реализуется через внутренний */
struct htype *search (int k) {
int j = search_internal (k);
return j >= 0 ? index[j] : NULL;
}


#define SHADOW ((void *) (intptr_t) 1)
/* Удаление элемента */
void delete (int k) {
int j;
j = search_internal (k);
if (j < 0)
return;
/* Нельзя писать index[j] = NULL! */
free (index[j]);
index[j] = SHADOW;
}

#define SHADOW ((void *) (intptr_t) 1)
#define ISEMPTY(el) ((!el) || (el) == SHADOW)
static int search_internal (int k) {
int i = 0, j;
do {
j = hash (k, i);
if (!ISEMPTY (index[j]) && index[j]->key == k)
return j;
} while (index[j] && ++i < m);
return -1;
}


#define SHADOW ((void *) (intptr_t) 1)
#define ISEMPTY(el) ((!el) || (el) == SHADOW)
/* Добавление элемента */
int insert (int k, int v) {
int i = 0, j;
do {
j = hash (k, i);
if (! ISEMPTY (index[j]) && index[j]->key == k) {
index[j]->val = v;
return j;
}
} while (index[j] && ++i < m);
/* Таблица может оказаться заполненной (много вставок/удалений) */
if (i == m)
return -1; /* Или расширим index */
index[j] = new (); /* можно запомнить индекс последнего shadow
элемента и вставить вместо него */
index[j]->key = k, index[j]->val = v;
return j;
}