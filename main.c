#include <stdio.h>
#include <time.h>

#define PROGRAM_NAME "Daily Number"

#ifndef PROGRAM_VERSION
#define PROGRAM_VERSION "?"
#endif

/**
 * @return Today's (UTC+1) unique ID, or 0 in case of failure.
 */
static int getTodayUID(void)
{
    time_t now = time(NULL); // Gets current UTC time.
    if (now == (time_t)-1)
        return 0;

    now += 3600; // Fixed shift to UTC+1 (Paris, ignores DST).
                 // This way, a new ID will be returned at midnight in Paris (winter time).

    struct tm *t = gmtime(&now); // Breaks the shifted time down into year, month and day.
    if (t == NULL)
        return 0;

    return t->tm_year * 10000 + t->tm_mon * 100 + t->tm_mday;
}

int main(void)
{
    puts(PROGRAM_NAME " v" PROGRAM_VERSION);
    printf("%d\n", getTodayUID());
    return 0;
}