#include <time.h>
#include <stdio.h>
#include <string.h>

enum
{
    NS_SUMMER_TIME = -1,
    YEAR_ROTATE = 1900,
    MONDAY = 1,
    AFTER_DAY = 256,
    START_YEAR = 2021,
    START_MDAY = 26,
    START_MOUNTH = 5,
    START_HOUR = 11,
    START_MINUTE = 14,
    PERIOD_SEC = (29 * 24 * 60 + 12 * 60 + 44) * 60,
    TREE_WEEKS_ROTATE = 21,
    HOUR_IN_DAY = 24,
    SEC_IN_HOUR = 3600,
    DAY_ON_WEEK = 7
};

int
main(void)
{
    int year;
    scanf("%d", &year);

    struct tm time, start_point;
    memset(&time, 0, sizeof(time));
    time.tm_isdst = NS_SUMMER_TIME;
    time.tm_year = year - YEAR_ROTATE;
    time.tm_mon = 0;
    time.tm_mday = 1;
    time_t after = timegm(&time) + AFTER_DAY * HOUR_IN_DAY * SEC_IN_HOUR;

    memset(&start_point, 0, sizeof(start_point));
    start_point.tm_isdst = NS_SUMMER_TIME;
    start_point.tm_year = START_YEAR - YEAR_ROTATE;
    start_point.tm_mday = START_MDAY;
    start_point.tm_mon = START_MOUNTH - 1;
    start_point.tm_hour = START_HOUR;
    start_point.tm_min = START_MINUTE;
    time_t moon = timegm(&start_point);

    while (moon > after) {
        moon -= PERIOD_SEC;
    }
    while (moon <= after) {
        moon += PERIOD_SEC;
    }

    moon += HOUR_IN_DAY * SEC_IN_HOUR;
    struct tm t;
    gmtime_r(&moon, &t);
    t.tm_hour = 12;
    t.tm_min = 0;
    t.tm_sec = 0;
    time_t base = timegm(&t);
    int add = (MONDAY - t.tm_wday + DAY_ON_WEEK) % DAY_ON_WEEK;
    time_t event = base + (add + TREE_WEEKS_ROTATE) * HOUR_IN_DAY * SEC_IN_HOUR;

    gmtime_r(&event, &t);
    printf("%04d-%02d-%02d\n", t.tm_year + YEAR_ROTATE, t.tm_mon + 1, t.tm_mday);
    return 0;
}
