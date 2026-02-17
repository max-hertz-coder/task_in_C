#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int key;
    int data;
    struct TreeNode *rightson;
    struct TreeNode *leftson;
} TreeNode;

TreeNode * search(TreeNode* p, int key){
    while (p!=NULL && p->key != key){
        if (key < p->key)
            p = p->leftson;
        else
            p = p->rightson;
    }
    return p;
}

TreeNode* creatNode(int key, int data){
    TreeNode* newNode = (TreeNode*) malloc(sizeof(TreeNode));
    newNode->data=data;
    newNode->key=key;
    newNode->leftson=NULL;
    newNode->rightson=NULL;
    return newNode;
}

TreeNode * insert(TreeNode* node,int key,int data){
    if (node==NULL){
        return creatNode(key, data);
    }
     if (key < node->key) {
        node->leftson = insert(node->leftson, key, data);
    } 
    else if (key > node->key) {
        node->rightson = insert(node->rightson, key, data);
    } 
    // Если узел с таким ключом найден, обновляем его данные
    else {
        node->data = data; // Обновление данных существующего узла
    }
    return node; // Возвращаем текущий узел (корень поддерева)
}


TreeNode* findMin(TreeNode* node){

    while(node->leftson!=NULL){
        node = node->leftson;
    }
    return node;
}


TreeNode* delete(TreeNode* node,int key){
    if (node==NULL){
        return node;
    }
    if (key<node->key){
        node->leftson = delete(node->leftson, key);
    }else if (key>node->key){
        node->rightson = delete(node->rightson, key);
    }else{
        if (node->leftson==NULL){
            TreeNode* tmp = node->rightson;
            free(node);
            return tmp;
        }else if (node->rightson==NULL){
            TreeNode* tmp = node->leftson;
            free(node);
            return tmp;
        }
        TreeNode * min = findMin(node->rightson);
        node->key = min ->key;
        node->data = min ->data;
        node -> rightson = delete(node->rightson, min->key);
    }
    return node;

}

int main(void){
    TreeNode* root = NULL;
    FILE *input = fopen("input.txt", "r");
    FILE *output = fopen("output.txt", "w");
    char command;
    int key, data;
    fscanf(input, "%c", &command);
    if (command=='F'){
        return 0;
    }else{
        while(command!='F'){
            if(command=='A'){
                fscanf(input, "%d %d", &key, &data);
                root = insert(root, key, data);
            }else if(command=='S'){
                fscanf(input, "%d", &key);
                TreeNode* result = search(root, key);
                if(result != NULL){
                    fprintf(output, "%d %d\n", result->key, result->data);
                }
            }else if(command == 'D'){
                fscanf(input, "%d", &key);
                root = delete(root, key);
            }
            fscanf(input, "%c", &command);
        }
    }
    return 0;
    fclose(input);
    fclose(output);
}