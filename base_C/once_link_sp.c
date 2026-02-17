#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key;
    struct Node* next;
} Node;

Node* creatNode(int key){
    Node* newNode = malloc(sizeof(Node));
    newNode->key=key;
    newNode->next=NULL;
    return newNode;
}

Node* search(Node* node,int key){
    while(node!=NULL && node->key!=key){
        node = node->next;
    }
    return node;
}


Node* add(Node** start,int key){
    Node* head = *start;
    Node* tmp = creatNode(key);
    tmp->next=head;
    return tmp;
}

Node* delete(Node** start, int key){
    Node* node = *start;
    if (node->key !=key){
        Node* pred = NULL;
        while(node!=NULL && node->key!=key){
            pred = node;
            node = node->next;
        }
        if (node!=NULL){
            pred->next=node->next;
            free(node);
        }
        return *start;
    }
    Node* tmp = node->next;
    free(node);
    return tmp;
}

void prinf(Node *tmp, FILE* output){
    if(tmp==NULL){
        return;
    }
    if(tmp->next!=NULL){
        //printf("%d ", tmp->key);
        prinf(tmp->next, output);
        fprintf(output, "%d ", tmp->key);
        return;
    }else{
        //printf("%d", tmp->key);
        fprintf(output, "%d ", tmp->key);
        return;
    }

}

int main(void){
    FILE* input = fopen("input.txt", "r");
    FILE* output = fopen("output.txt", "w");
    int a;
    fscanf(input, "%d", &a);
    if (a==-1){
        return 0;
    }
    Node* head = creatNode(a);
    fscanf(input, "%d", &a);
    Node ** start = &head;
    while(a!=-1){
        head = add(start, a);
        start = &head;
        fscanf(input, "%d", &a);
    }
    fscanf(input, "%d", &a);
    while(a!=-1){
        while(search(head, a)!=NULL){
            head = delete(start, a);
        }
        start = &head;
        fscanf(input, "%d", &a);
    }
    Node* tmp = head;
    prinf(tmp, output);
    fclose(input);
    fclose(output);
}