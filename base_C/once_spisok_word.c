#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char a;
    int pos;
    struct Node* next;
    struct Node* prev;
}Node;

Node* creatNode(char a){
    Node* newNode = malloc(sizeof(Node));
    newNode->a=a;
    if (a!=' '){
        newNode->pos=1;
    }
    newNode->next=NULL;
    newNode->prev=NULL;
    return newNode;
}

Node* add(Node** start, char a, int k){
    Node* head = *start;
    Node* tmp = creatNode(a);
    tmp->pos=k;
    tmp->next=head;
    head ->prev=tmp;
    return tmp;
}

Node* pop_char(Node** end, Node** start){
    if (start == NULL || end == NULL || *end == NULL) {
        return NULL;
    }
    int count = (*end)->pos/2;
    Node* current = *end;

    // Traverse to the desired position
    for (int i = 0; i < count; i++) {
        current = current->next;
    }

    //printf("Removing char = %c\n", current->a);

    if (current->prev != NULL) { 
        current->prev->next = current->next;
    } else { 
        *start = current->next;
    }

    if (current->next != NULL) { 
        current->next->prev = current->prev;
    }

    free(current); 
    return *start;
}

Node* pop(Node* head){
    Node* tmp = head;
    while(tmp!=NULL && tmp->next!=NULL){
        //printf("my pos = %d, my sym = %c ||, next pos = %d, next char = %c\n", tmp->pos, tmp->a, tmp->next->pos,  tmp->next->a);
        int b = tmp->next->pos;
        //printf("first rule %d, second - %d %% 2 = %d\n", tmp->pos, b, b%2);
        if(tmp->pos==0 && ((b % 2) != 0)){
            //printf("Search word\n");
            Node* head = pop_char(&(tmp->next), &head);
            //printf("delete char\n");
        }

        tmp = tmp->next;
        //printf("what\n");
    }
    //printf("yes\n");
    return head;
}


int main(void){
    FILE* input = fopen("words.in", "r");
    FILE* output = fopen("words.out", "w");
    char a;
    fscanf(input, "%c", &a);
    if (a == '.'){
        fprintf(output, ".");
        fclose(input);
        fclose(output);
        return 0;
    }
    Node* head = creatNode(a);
    //printf("create Node\n");
    int k;
    k=head->pos;
    while(a!='.'){
        fscanf(input, "%c", &a);
        if(a!=' ' && a!='.'){
            k++;
        }else{
            k=0;
        }
        Node** start = &head;
        head = add(start, a, k);
        //printf("add Node %c\n", a);        
    }
    head = pop(head);
    //printf("all pop\n"); 
    Node * tmp = head;
    if (tmp==NULL){
        //printf("ochika\n");
        return 0;
    }
    Node *pred = NULL;
    while(tmp!=NULL){
        pred = tmp;
        tmp=tmp->next;
    }
    tmp=pred;
    int flag = 0;
    while(tmp!=NULL){
        //printf("%c", tmp->a);
        if(tmp->a!=' '){
            flag++;
        }
        if(((tmp->a==' ') && (tmp->next!=NULL) && (tmp->next->a==' ')) || flag==0){
            tmp=tmp->prev;
        }else{
            fprintf(output, "%c", tmp->a);
            tmp=tmp->prev;
        }
    }
    return 0;
}
