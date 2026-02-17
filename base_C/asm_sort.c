// Ручьев Максим Владимирович Проект №1

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Вероятность повторяющихся чисел
#define REPEAT_PROBABILITY 0.1
// Ширина диапазона случайного шага
#define MAX_STEP RAND_MAX


// Функция заполнения массива упорядоченными данными (по возрастанию) с случайным шагом
void fill_sorted(long long int* array, int n) {
    long long int current_value = (long long int)rand();

    for (int k = 0; k < 4; k++) {
        current_value *= (long long int)rand(); // Увеличение диапазона
    }

    // Генерация множителей для случайного шага
    float proc_1 = (float)rand() / RAND_MAX;
    float proc_2 = (float)rand() / RAND_MAX;
    float proc_3 = (float)rand() / RAND_MAX;
    float proc_4 = (float)rand() / RAND_MAX;
    float proc_5 = (float)rand() / RAND_MAX;
    /*
    proc_1= 0.001;
    proc_2 = 0.001;
    proc_3= 0.001;
    proc_4 = 0.001;
    */
    // Расчет случайного шага
    current_value = proc_5*(proc_1 * (proc_2 * (proc_3 * (proc_4 * (current_value - n * RAND_MAX)))));
    if (rand() % 2 == 0) {
        current_value = -current_value; 
    }
    int k = -1;
    //printf("\n%f %f %f %f\n", proc_1, proc_2, proc_3, proc_4);
    if(current_value<0){
        k=1;
    }
    for (int i = 0; i < n; i++) {
        if (i > 0 && ((float)rand() / RAND_MAX) <= REPEAT_PROBABILITY) {
            array[i] = current_value; // Возможное повторение предыдущего значения
        } else {
            // Генерация большого случайного числа для расчетов шага
            long long step = rand(); 
            current_value += step*k; // Увеличиваем текущее значение
            array[i] = current_value; // Заполнение массива
        }
    }
}

// Функция заполнения массива упорядоченными данными (по убыванию) с случайным шагом
void fill_reverse_sorted(long long int* array, int n) {
    long long int current_value = (long long int)rand();

    for (int k = 0; k < 4; k++) {
        current_value *= (long long int)rand(); // Увеличение диапазона
    }

    // Генерация множителей для случайного шага
    float proc_1 = (float)rand() / RAND_MAX;
    float proc_2 = (float)rand() / RAND_MAX;
    float proc_3 = (float)rand() / RAND_MAX;
    float proc_4 = (float)rand() / RAND_MAX;
    float proc_5 = (float)rand() / RAND_MAX;
    /*
    proc_1= 0.001;
    proc_2 = 0.001;
    proc_3= 0.001;
    proc_4 = 0.001;
    */
    // Расчет случайного шага
    current_value = proc_5*(proc_1 * (proc_2 * (proc_3 * (proc_4 * (current_value - n * RAND_MAX)))));
    if (rand() % 2 == 0) {
        current_value = -current_value; 
    }
    int k = -1;
    //printf("\n%f %f %f %f\n", proc_1, proc_2, proc_3, proc_4);
    if(current_value<0){
        k=1;
    }
    for (int i = 0; i < n; i++) {
        if (i > 0 && ((float)rand() / RAND_MAX) <= REPEAT_PROBABILITY) {
            array[i] = current_value; // Возможное повторение предыдущего значения
        } else {
            // Генерация большого случайного числа для расчетов шага
            long long step = rand(); 
            current_value -= step*k; // Увеличиваем текущее значение
            array[i] = current_value; // Заполнение массива
        }
    }
}

// Функция заполнения массива случайными числами с возможностью дублирования и отрицательных значений
void fill_random(long long int* array, int n) {
    for (int i = 0; i < n; i++) {
        long long int random_value = (long long int)rand();

        for (int k = 0; k < 4; k++) {
            random_value *= (long long int)rand(); // Увеличение диапазона
        }
    
        // Генерация множителей для случайного шага
        float proc_1 = (float)rand() / RAND_MAX;
        float proc_2 = (float)rand() / RAND_MAX;
        float proc_3 = (float)rand() / RAND_MAX;
        float proc_4 = (float)rand() / RAND_MAX;
        float proc_5 = (float)rand() / RAND_MAX;
        random_value = proc_5*(proc_1 * (proc_2 * (proc_3 * (proc_4 * (random_value - n * RAND_MAX)))));
        if (i > 0 && ((float)rand() / RAND_MAX) <= REPEAT_PROBABILITY) {
            random_value = array[i - 1]; // Возможное повторение предыдущего значения
        } else {
            // Случайно сделать число отрицательным с вероятностью 50%
            if (rand() % 2 == 0) {
                random_value = -random_value; 
            }
        }
        array[i] = random_value; // Заполнение массива
    }
}
void heapify(long long int *array, int n, int i, int *comparisons, int *movements) {
    int largest = i;
    int left = 2 * i + 1; // Левый дочерний узел
    int right = 2 * i + 2; // Правый дочерний узел

    // Если левый дочерний узел больше корня по модулю
    if (left < n) {
        (*comparisons)++;
        if (llabs(array[left]) < llabs(array[largest])) {
            largest = left;
        }
    }

    // Если правый дочерний узел больше, чем самый большой на данный момент по модулю
    if (right < n) {
        (*comparisons)++;
        if (llabs(array[right]) < llabs(array[largest])) {
            largest = right;
        }
    }

    // Если самый большой не корень
    if (largest != i) {
        // Перемещаем текущий корень в конец
        long long int swap = array[i];
        array[i] = array[largest];
        array[largest] = swap;
        (*movements) += 2; // Увеличиваем счетчик перемещений

        // Рекурсивно перестраиваем затронутое поддерево
        heapify(array, n, largest, comparisons, movements);
    }
}

void heap_sort(long long int *array, int n) {
    int comparisons = 0; // Счетчик сравнений
    int movements = 0;   // Счетчик перемещений

    // Построение кучи (перегруппировка массива)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(array, n, i, &comparisons, &movements);
    }

    // Один за другим извлекаем элементы из кучи
    for (int i = n - 1; i >= 0; i--) {
        // Перемещаем текущий корень в конец
        long long int temp = array[0];
        array[0] = array[i];
        array[i] = temp;
        movements += 2; // Один обмен и перемещение элемента

        // Вызываем heapify на уменьшенной куче
        heapify(array, i, 0, &comparisons, &movements);
    }

    printf("Heap Sort - Comparisons: %d, Movements: %d\n", comparisons, movements);
}


void shell_sort(long long int *array, int n) {
    int comparisons = 0; // Счетчик сравнений
    int movements = 0;   // Счетчик перемещений
    int flag = 0;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            long long int temp = array[i];
            int j;
            for (j = i; j >= gap; j -= gap) {
                comparisons++;
                if (llabs(array[j - gap]) < llabs(temp)) { // Сравнение по модулю
                    array[j] = array[j - gap];
                    movements++;
                } else {
                    flag =1;
                    break; // Если порядок правильный, прерываем цикл'
                }
            }
            array[j] = temp;
            if (flag == 0){
                movements++;
            }
            flag=0;
        }
    }

    printf("Shell Sort - Comparisons: %d, Movements: %d\n", comparisons, movements);
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void fill_sorted(long long int* array, int n);
void fill_reverse_sorted(long long int* array, int n);
void fill_random(long long int* array, int n);
void shell_sort(long long int* array, int n);
void heap_sort(long long int* array, int n);

void print_help() {
    printf("Help: This program initializes, fills, and sorts arrays, comparing two sorting methods (Shell Sort and Heap Sort).\n");
    printf("Usage: program_name <number_of_elements>\n");
    printf("Please provide a valid integer for the number of elements.\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        print_help();
        return 0;
    }

    char* endptr;
    int n = strtol(argv[1], &endptr, 10);
    
    if (*endptr != '\0') {
        print_help();
        return 0;
    }

    long long int* sorted_array = malloc(n * sizeof(long long int));
    long long int* reverse_sorted_array = malloc(n * sizeof(long long int));
    long long int* random_array1 = malloc(n * sizeof(long long int));
    long long int* random_array2 = malloc(n * sizeof(long long int));

    srand(time(NULL));
    fill_sorted(sorted_array, n);
    fill_reverse_sorted(reverse_sorted_array, n);
    fill_random(random_array1, n);
    fill_random(random_array2, n);

    printf("test №1: ");
    shell_sort(sorted_array, n);
    
    printf("test №1: ");
    heap_sort(sorted_array, n);

    printf("test №2: ");
    shell_sort(reverse_sorted_array, n);
    
    printf("test №2: ");
    heap_sort(reverse_sorted_array, n);

    printf("test №3: ");
    shell_sort(random_array1, n);
    
    printf("test №3: ");
    heap_sort(random_array1, n);

    printf("test №4: ");
    shell_sort(random_array2, n);
    
    printf("test №4: ");
    heap_sort(random_array2, n);

    // Free allocated memory
    free(sorted_array);
    free(reverse_sorted_array);
    free(random_array1);
    free(random_array2);

    return 0;
}


/*
int main(int argc, char* argv[]) {
    if (argc != 2) {
        print_help();
        return 0;
    }

    char* endptr;
    int n = strtol(argv[1], &endptr, 10);
    
    if (*endptr != '\0') {
        print_help();
        return 0;
    }

    long long int* sorted_array = malloc(n * sizeof(long long int));
    long long int* reverse_sorted_array = malloc(n * sizeof(long long int));
    long long int* random_array1 = malloc(n * sizeof(long long int));
    long long int* random_array2 = malloc(n * sizeof(long long int));

    srand(time(NULL));
    fill_sorted(sorted_array, n);
    fill_reverse_sorted(reverse_sorted_array, n);
    fill_random(random_array1, n);
    fill_random(random_array2, n);
    /*
    // Печать первоначальных массивов
    printf("Initial Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", sorted_array[i]);
    }
    printf("\n");
    printf("\n");
    // Сортировка методом Шелла
    printf("test №1 ");
    shell_sort(sorted_array, n);
    printf("Sorted Array (Shell): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", sorted_array[i]);
    }
    printf("\n");
    printf("\n");
    // Сортировка пирамидальной сортировкой
    printf("test №1 ");
    heap_sort(sorted_array, n);
    printf("Sorted Array (Heap): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", sorted_array[i]);
    }
    printf("\n");
    printf("\n");

    // Печать обратного массива
    printf("Initial Reverse Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", reverse_sorted_array[i]);
    }
    printf("\n");
    printf("\n");
    printf("test №2 ");
    shell_sort(reverse_sorted_array, n);
    
    printf("Reverse Array (Shell): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", reverse_sorted_array[i]);
    }
    printf("\n");
    printf("\n");
    
    // Сортировка пирамидальной сортировкой
    printf("test №2 ");
    heap_sort(reverse_sorted_array, n);
    /*
    printf("Reverse Sorted Array (Heap): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", reverse_sorted_array[i]);
    }
    printf("\n");
    printf("\n");


    // Печать обратного массива
    printf("Initial Random_1 Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array1[i]);
    }
    printf("\n");
    printf("\n");
    
    printf("test №3 ");
    shell_sort(random_array1, n);
    /*
    printf("Sorted Random_1 (Shell): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array1[i]);
    }
    printf("\n");
    printf("\n");
    
    // Сортировка пирамидальной сортировкой
    printf("test №3 ");
    heap_sort(random_array1, n);
    /*
    printf("Random_1 Sorted Array (Heap): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array1[i]);
    }
    printf("\n");
    printf("\n");

    // Печать обратного массива
    printf("Initial Random_2 Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array2[i]);
    }
    printf("\n");
    printf("\n");
    
    printf("test №4 ");
    shell_sort(random_array2, n);
    /*
    printf("Reverse Random_2 (Shell): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array2[i]);
    }
    printf("\n");
    printf("\n");
    
    // Сортировка пирамидальной сортировкой
    printf("test №4 ");
    heap_sort(random_array2, n);
    /*
    printf("Random_2 Sorted Array (Heap): ");
    for (int i = 0; i < n; i++) {
        printf("%lld ", random_array2[i]);
    }
    printf("\n");
    printf("\n");
    


    // Освобождение памяти
    free(sorted_array);
    free(reverse_sorted_array);
    free(random_array1);
    free(random_array2);

    return 0;
}
*/