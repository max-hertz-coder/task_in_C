// Ручьев максим Владимирович 105 гр. контест №4

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

/*Задача 04-10: Большие префиксы и суффиксы

На стандартном потоке ввода задаются две символьные строки, разделённые символом перевода строки.
Каждая из строк не превышает по длине 106.
В строках не встречаются пробельные символы.
На стандартный поток вывода напечатайте два числа, разделённых пробелом:
первое число — длина наибольшего префикса первой строки, являющегося суффиксом второй;
второе число — наоборот, длина наибольшего суффикса первой строки, являющегося префиксом второй.
Сравнение символов проводите с учётом регистра (т.е. символы 'a' и 'A' различны).
*/



int main(void){
    char st_1[107];
    char st_2[107];

    scanf("%s\n%s", &st_1, &st_2);
    return 0;
}



typedef struct Tree{
    int key;
    int data;
    struct Tree* left_son;
    struct Tree* right_son;
}Tree;








int p[2000002] = {0};

int pref(char *str){
    int len, index_2=0;
    len = strlen(str);
    for (int i = 1; i < len; i++) {
        index_2 = p[i - 1];
        printf("ind = %d, index_2 = %d   str[i] = %c str[index_2] = %c\n", i, p[i-1], str[i], str[index_2]);
        
        while (index_2 > 0 && (str[i] != str[index_2])){
            //printf("In while index_2 = %d str[i] = %c str[index_2] = %c\n", index_2, str[i], str[index_2]);
            index_2 = p[index_2 - 1];
            printf("In while index_2 = %d\n", index_2);
        }
        if (str[i] == str[index_2]){
            printf("bigger\n");
            index_2++;
        }
        p[i] = index_2;
    }
    for (int i = 0; i < len; i++) {
        printf("%d ", p[i]);
    }
    return p[len - 1];
}

int main(void){
    char s_1[10];
    scanf ("%s", s_1);
    printf("%d", pref(s_1));
    return 0;
}


/*int main(void){
    char s_1[2000002];
    // Нужна большая так как ее конкатенирую тс другой маленькой и ее размер увеличивается до 2000002
    char s_2[2000002];
    // Нужна большая так как ее конкатенирую тс другой маленькой и ее размер увеличивается до 2000002
    char s_3[1000001];
    // Нужна маленькой так как ее добавляют
    scanf ("%s", s_1);
    scanf ("%s", s_2);
    // Считываем строки
    strcpy(s_3, s_1);
    printf("%d ", pref(strcat(strcat(s_1, " "), s_2)));
    printf("%d", pref(strcat(strcat(s_2, " "), s_3)));
    return 0;
}

/*
dad
add
1 2

aaa
aa
2 2

avva
avva
4 4

don't_panic
nick_is_a_mastodon
3 3

monty_python
python_has_list_comprehensions
0 6
*/