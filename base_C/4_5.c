#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node *next;
} Node;

void push(Node **head, int data){
    Node *tmp = (Node*) malloc(sizeof(Node));
    tmp->value=data;
    tmp->next=(*head);
    (*head)=tmp;
}

void merge(Node *a, Node *b, Node **c){
    Node *tmp=NULL;
    *c=NULL;
    if(a==NULL){
        *c=b;
        return;
    }
    if(b==NULL){
        *c=a;
        return;
    }

    if (a->value < b->value) {
        *c = a;
        // Переходим к следующему элементу в a
        a = a->next;
    } else {
        *c = b;
        b = b->next;
    }
    tmp = *c;
    while (a && b) {
        if (a->value < b->value) {
            tmp->next = a;
            // Переходим к следующему элементу в a
            a = a->next;
        } else {
            tmp->next = b;
            b = b->next;
        }
        tmp = tmp->next;
    }
    // Если остались элементы в a
    if (a) {
        tmp->next = a;        // Добавляем оставшиеся элементы a
    }

    // Если остались элементы в b
    if (b) {
        tmp->next = b;        // Добавляем оставшиеся элементы b
    }
}

void split(Node *src, Node **low, Node **high){
    Node *fast = NULL;
    Node *slow = NULL;
    if (src == NULL || src->next==NULL){
        (*low)=src;
        (*high)=NULL;
        return;
    }

    slow = src;
    fast = src->next;

    while(fast!=NULL){
        fast = fast->next;
        if(fast!=NULL){
            fast = fast->next;
            slow = slow->next;
        }
    }
    (*low)=src;
    (*high)=slow->next;
    slow->next=NULL;
}

void mergeSort(Node **head){
    Node *low = NULL;
    Node *high = NULL;

    if((*head == NULL) || ((*head)->next==NULL)){
        return;
    }
    split(*head, &low, &high);
    mergeSort(&low);
    mergeSort(&high);
    merge(low, high, head);
    return;
}

int main(void) {
    // Голова списка
    Node *head = NULL;
    // Чтение чисел из консоли
    FILE *input = fopen("input.txt", "r");
    FILE *output = fopen("output.txt", "w");
    int number;
    // Цикл для ввода
    while (fscanf(input, "%d", &number) != EOF) {
        // Добавляем элемент в начало списка
        push(&head, number);
    }

    mergeSort(&head);

    Node* node = head;
    while (node != NULL) {
        // Печатаем значения узлов
        fprintf(output, "%d ", node->value);
        // Переходим к следующему узлу
        node = node->next;
    }
    // Закрываем файлы
    fclose(input);
    fclose(output);
    return 0;
}
