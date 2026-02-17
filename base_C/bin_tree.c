typedef struct bin_tree {
char info;
struct bin_tree *left;
struct bin_tree *right;
} node;

void preorder (node * r) {
if (r == NULL)
return;
if (r->info)
printf ("%c", r->info);
preorder (r->left);
preorder (r->right);
}

void postorder (node *r) {
if (r == NULL)
return;
postorder (r->left);
postorder (r->right);
if (r->info)
printf ("%c", r->info);
}
void inorder (node *r) {
if (r == NULL)
return;
inorder (r->left);
if (r->info)
printf ("%c", r->info);
inorder (r->right);
}

/*
r — указатель на корень дерева;
t — указатель на корень обрабатываемого (текущего)
поддерева;
stack — массив,на котором моделируется стек;
depth — глубина стека;
top — указатель вершины стека.
Стек требуется для ручного сохранения параметров функции,
локальных переменных и точки возврата (если рекурсивных
вызовов функции несколько).
В функции inorder нет локальных переменных, а второй из двух
рекурсивных вызовов хвостовой, что позволяет не сохранять его
параметры в стеке.
Поэтому сохраняется только параметр функции.

1. Инициализация. Сделать стек пустым, т.е. затолкнуть NULL на
дно стека: stack[0] = NULL; установить указатель стека на
дно стека: top = 0; установить указатель t на корень
дерева: t = r.
2. Конец ветви. Если t == NULL, перейти к 4.
3. Продолжение ветви. Затолкнуть t в стек:
stack[++top] = t; установить t = t->left и вернуться
к шагу 2.
4. К обработке правой ветви. Вытолкнуть верхний элемент
стека в t: t = stack[top]; top--; Если t == NULL,
выполнение алгоритма прекращается, иначе обработать
данные узла, на который указывает t, и перейти к шагу 5.
5. Начало обработки правой ветви. Установить t = t->right
и вернуться к шагу 2.

int inorder (node *r, char *order) {
node *t = r, *stack[depth]; // depth = ?
int top = 0, i = 0;
if (!t)
return 0;
stack[0] = NULL; // 1
while (1) {
while (t) { // 2
stack[++top] = t; // 3
t = t->left;
}
t = stack[top--]; // 4
if (t) {
order[i++] = t->info; // обработка
t = t->right; // 5
} else // t == NULL
break; // 4
}
return i;
}
*/

typedef struct bin_tree {
char info;
struct bin_tree *left;
struct bin_tree *right;
char left_tag;
char right_tag;
} threaded_node;

/*
Обычное дерево Прошитое дерево
P->left == NULL P->left_tag == 1, P->left == P_pred_in
P->left == Q P->left_tag == 0, P->left == Q
P->right == NULL P->right_tag == 1, P->right == P_next_in
P->right == Q P->right_tag == 0, P->right == Q
*/

//Прошитое двоичное дерево. Симметричный обход
threaded_node * next_in (threaded_node *p) {
threaded_node *q = p->right;
if (p->right_tag == 1)
return q;
while (q->left_tag == 0) //q != NULL
q = q->left; //q->left != NULL
return q;
}