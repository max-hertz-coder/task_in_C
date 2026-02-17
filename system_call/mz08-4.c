#include <stdio.h>
#include <time.h>
#include <string.h>

int main(void) {
    int year;
    if (scanf("%d", &year) != 1) return 0;

    int count = 0;

    struct tm cur;
    memset(&cur, 0, sizeof(cur));
    cur.tm_year  = year - 1900;
    cur.tm_mon   = 0;
    cur.tm_mday  = 1;
    cur.tm_hour  = 12;   // безопасно против DST
    cur.tm_isdst = -1;

    int day_index  = 0;  // 1..365(366)
    int next_bonus = 1;  // 1,2,4,8,...

    while (1) {
        // Подготовить поля tm_* и решить, продолжаем ли цикл
        if (mktime(&cur) == (time_t)-1 || cur.tm_year != year - 1900) {
            break; // выходим из бесконечного цикла
        }

        day_index++;

        int is_weekend = (cur.tm_wday == 0 || cur.tm_wday == 6); // вс=0, сб=6
        if (is_weekend) ++count;

        // Бонусный выходной на степенях двойки
        if (day_index == next_bonus) {
            if (!is_weekend) ++count; // бонус только в будний
            next_bonus <<= 1;
        }

        // Следующий календарный день
        cur.tm_mday += 1;
        cur.tm_isdst = -1; // пересчитать DST на следующей итерации
    }

    printf("%d\n", count);
    return 0;
}
