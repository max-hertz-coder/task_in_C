struct BT_node {
    int key;
    struct BT_node *left;
    struct BT_node *right;
    struct BT_node *parent;
}

struct BT_node *Btsearch (struct BT_node *root, int k)
{
    struct BT_node *p = root;
    while (p && p->key != k)
    if (k < p->key)
    p = p->left;
    else
    p = p->right;
    return p;
}

struct BT_node *Btmin (struct BT_node *root)
{
struct BT_node *p = root;
while (p->left)
p = p->left;
return p;
}

struct BT_node *Btsucc (struct BT_node *node) {
    struct BT_node *p = node, *q;
    /* 1 случай: правое поддерево узла не пусто. */
    if (p->right){
        return Btmin (p->right);
    }
    /* 2 случай: правое поддерево узла пусто, идём по родителям до тех пор, пока
    не найдём родителя, для которого наше поддерево левое. */
    q = p->parent;
    while (q && p == q->right) {
        p = q;
        q = q->parent;
    }
    return q;
}

struct BT_node * Btinsert (struct BT_node *root,
struct BT_node *node) {
struct BT_node *p, *q;
p = root, q = NULL;
while (p) {
q = p;
p = (node->key < p->key) ? p->left : p->right;
}
node->parent = q;
if (q == NULL)
root = node;
else if (node->key < q->key)
q->left = node;
else
q->right = node;
return root;
}

struct BT_node * BTdelete (struct BT_node **root,
struct BT_node *n) {
    struct BT_node *x, *y;
    /* Шаг 1: y -- указатель на удаляемый узел n */
    y = (! n->left || ! n->right) ? n : BT_succ (n);
    /* Шаг 2: x -- указатель на ребенка y либо NULL */
    x = y->left ? y->left : y->right;
    /* Шаг 3: если x есть, вырезаем y из родителей */
    if (x)
    x->parent = y->parent;
    /* Шаг 3: если у y нет родителя, x -- новый корень */
    if (! y->parent)
    *root = x;
    else {
        /* Шаг 3: x присоединяется к y->parent */
        if (y == y->parent->left)
        y->parent->left = x;
        else
        y->parent->right = x;
    }
    /* Шаг 4: если удалялся не узел n, а succ(n),
    необходимо заменить данные узла n на данные узла
    succ(n) */
    if (y != n)
    n->key = y->key;
    /* функция возвращает указатель удаленного узла, что
    даёт возможность использовать этот узел в других
    структурах либо очистить занимаемую им память */
    return y;
}