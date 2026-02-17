
// Ручьев Максим Владимирович Проект №1

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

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
    (*comparisons)++;
    if (left < n) {
        if (llabs(array[left]) < llabs(array[largest])) {
            largest = left;
        }
    }

    // Если правый дочерний узел больше, чем самый большой на данный момент по модулю
    (*comparisons)++;
    if (right < n) {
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

    printf("\nПирамидальная соритровка - Сравнений: %d, Перестановок: %d\n", comparisons, movements);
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

    printf("\nСортировка Шелла - Сравнения: %d, Перестановки: %d\n", comparisons, movements);
}


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define REPEAT_PROBABILITY 0.1
#define MAX_STEP RAND_MAX

void fill_sorted(long long int* array, int n);
void fill_reverse_sorted(long long int* array, int n);
void fill_random(long long int* array, int n);
void heap_sort(long long int *array, int n);
void shell_sort(long long int *array, int n);
void print_help(const char *file_name);

// Функция вывода справки
void print_help(const char *file_name) {
    printf("Использование: %s [ОПЦИИ]\n", file_name);
    printf("Опции:\n");
    printf("  -H, --help                Показать это сообщение и выйти\n");
    printf("  -S, --size <размер>      Указать размер массива (обязательный параметр)\n");
    printf("  -SL, --shell_sort         Использует сортировку методом Шелла\n");
    printf("  -HP, --heap_sort          Использует пирамидальную сортировку\n");
    printf("  -SH, --shell_and_heap_sort Использует сначала сортировку методом Шелла, затем пирамидальную сортировку\n");
    printf("  -SP, --sorted             Заполнение по возрастанию\n");
    printf("  -SR, --reverse            Заполнение по убыванию\n");
    printf("  -R, --random              Случайное заполнение\n");
    printf("  -NP, --no_print           Не печатать массив до и после сортировки\n");
    printf("Пример запуска и выполнения:\n./a.out -S 100 -NP -SP -SH\nСортировка Шелла - Сравнения: 503, Перестановки: 0\nПирамидальная соритровка - Сравнений: 1384, Перестановок: 1284\n");
}

// Главная функция
int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Ошибка ввода данных: недостаточно аргументов.\n");
        print_help(argv[0]);
        return 1;
    }

    int n = -1;
    int sort_type = -1; // 0 - Shell, 1 - Heap, 2 - Both
    int fill_type = -1; // 0 - Sorted, 1 - Reverse, 2 - Random
    int print_type = 1; // 0 - No Print, 1 - Full Print, 2 - Short Print

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-H") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-S") == 0 || strcmp(argv[i], "--size") == 0) {
            n = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-SL") == 0 || strcmp(argv[i], "--shell_sort") == 0) {
            sort_type = 0;
        } else if (strcmp(argv[i], "-HP") == 0 || strcmp(argv[i], "--heap_sort") == 0) {
            sort_type = 1;
        } else if (strcmp(argv[i], "-SH") == 0 || strcmp(argv[i], "--shell_and_heap_sort") == 0) {
            sort_type = 2;
        } else if (strcmp(argv[i], "-SP") == 0 || strcmp(argv[i], "--sorted") == 0) {
            fill_type = 0;
        } else if (strcmp(argv[i], "-SR") == 0 || strcmp(argv[i], "--reverse") == 0) {
            fill_type = 1;
        } else if (strcmp(argv[i], "-R") == 0 || strcmp(argv[i], "--random") == 0) {
            fill_type = 2;
        } else if (strcmp(argv[i], "-NP") == 0 || strcmp(argv[i], "--no_print") == 0) {
            print_type = 0;
        }
    }

    if (n <= 0) {
        printf("Ошибка: размер массива должен быть больше нуля.\n");
        return 1;
    }

    if (sort_type == -1) {
        printf("Ошибка: не указан тип сортировки.\n");
        return 1;
    }

    long long int* array = malloc(n * sizeof(long long int));
    if (array == NULL) {
        printf("Ошибка: не удалось выделить память.\n");
        return 1;
    }

    // Заполнение массива
    if (fill_type == 0) {
        fill_sorted(array, n);
    } else if (fill_type == 1) {
        fill_reverse_sorted(array, n);
    } else {
        fill_random(array, n);
    }

    // Печать массива до сортировки
    if (print_type > 0) {
        int print_size = (print_type == 2 && n > 10) ? 10 : n;
        printf("Массив до сортировки:\n");
        for (int i = 0; i < print_size; i++) {
            printf("%lld ", array[i]);
        }
        printf("\n");
    }

    // Выбор и выполнение сортировки
    switch (sort_type) {
        case 0: // Сортировка методом Шелла
            shell_sort(array, n);
            break;
        case 1: // Пирамидальная сортировка
            heap_sort(array, n);
            break;
        case 2: // Оба метода
            {
                long long int* temp_array = malloc(n * sizeof(long long int));
                memcpy(temp_array, array, n * sizeof(long long int));
                shell_sort(temp_array, n);
                free(temp_array);
                heap_sort(array, n);
            }
            break;
    }

    // Печать массива после сортировки
    if (print_type > 0) {
        int print_size = n;
        printf("Массив после сортировки:\n");
        for (int i = 0; i < print_size; i++) {
            printf("%lld ", array[i]);
        }
        printf("\n");
    }

    free(array); // Освобождение памяти
    return 0;
}
