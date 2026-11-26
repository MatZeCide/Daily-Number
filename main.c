#include <stdio.h>
#include <stdint.h>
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

/**
 * Deterministic pseudo-random number generator from a seed.
 * The same seed gives the same result on every platform.
 *
 * @param seed Input value (e.g. today's UID).
 * @return A 32-bit random value.
 */
static uint32_t randomFromSeed(uint32_t seed)
{
    seed += 0x9E3779B9u;
    seed = (seed ^ (seed >> 16)) * 0x85EBCA6Bu;
    seed = (seed ^ (seed >> 13)) * 0xC2B2AE35u;
    return seed ^ (seed >> 16);
}

int main(void)
{
    puts(PROGRAM_NAME " v" PROGRAM_VERSION);
    int seed = getTodayUID();
    printf("UID: %d\n", seed);
    printf("Number: %d\n", randomFromSeed(seed));
    return 0;
}