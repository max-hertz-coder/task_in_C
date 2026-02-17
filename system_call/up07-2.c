#include <time.h>
#include <stdio.h>
#include <string.h>

enum
{
    STD_TIME = 12,
    COUNT_MOUNTH = 12,
    YEAR_ROTATE = 1900,
    WEEK_DAY = 7,
    NS_SUMMER_TIME = -1,
    THURSDAY = 4,
};

int
main(void)
{
    int year, month = 0;
    struct tm tt;
    scanf("%d", &year);
    memset(&tt, 0, sizeof(tt));
    tt.tm_isdst = NS_SUMMER_TIME;
    tt.tm_hour = STD_TIME;
    tt.tm_year = year - YEAR_ROTATE;
    for (int i = 0; i < COUNT_MOUNTH; i++) {
        tt.tm_mon = i;
        tt.tm_mday = 1;
        mktime(&tt);
        tt.tm_mday += (THURSDAY - tt.tm_wday + WEEK_DAY) % WEEK_DAY;
        mktime(&tt);
        tt.tm_mday += WEEK_DAY;
        mktime(&tt);
        if (tt.tm_mday % 3 != 0) {
            printf("%d %d\n", tt.tm_mon + 1, tt.tm_mday);
        }
        month = tt.tm_mon;
        tt.tm_mday += 2 * WEEK_DAY;
        mktime(&tt);
        if (tt.tm_mday % 3 != 0 && tt.tm_mon == month) {
            printf("%d %d\n", tt.tm_mon + 1, tt.tm_mday);
        }
    }
    return 0;
}
