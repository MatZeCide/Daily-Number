#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>

#define PROGRAM_NAME "Daily Number"

#ifndef PROGRAM_VERSION
#define PROGRAM_VERSION "?"
#endif

#define MIN_NUMBER 10000u
#define MAX_NUMBER 99999u

/**
 * @param daysDelta Days shift relative to today (1 for tomorrow, -1 for yesterday...).
 * @return UID of the given day (UTC+1), or 0 in case of failure.
 */
static uint32_t getUIDFromToday(int daysDelta)
{
    time_t now = time(NULL); // Gets current UTC time.
    if (now == (time_t)-1)
        return 0;

    now += 3600; // Fixed shift to UTC+1 (Paris, ignores DST).
                 // This way, a new ID will be returned at midnight in Paris (winter time).

    now += daysDelta * 24 * 3600; // Applies the requested day offset.

    struct tm *t = gmtime(&now); // Breaks the shifted time down into year, month and day.
    if (t == NULL)
        return 0;

    return (uint32_t)t->tm_year * 10000u + (uint32_t)t->tm_mon * 100u + (uint32_t)t->tm_mday;
}

/**
 * Random number generator from a day's UID.
 * The same day's UID gives the same result on every platform.
 *
 * @param uid Input value, used as a seed.
 * @return A 32-bit random number.
 */
static uint32_t randomFromUID(uint32_t uid)
{
    uid += 0x9E3779B9u;
    uid = (uid ^ (uid >> 16)) * 0x85EBCA6Bu;
    uid = (uid ^ (uid >> 13)) * 0xC2B2AE35u;
    return uid ^ (uid >> 16);
}

/**
 * @param uid Input value, used as a seed.
 * @param min Minimum number (inclusive).
 * @param max Maximum number (inclusive) (must be >= min).
 * @return A number in [min, max], the same on every platform for the same UID.
 */
static uint32_t randomInRange(uint32_t uid, uint32_t min, uint32_t max)
{
    return randomFromUID(uid) % (max - min + 1u) + min;
}

static bool isOdd(uint32_t x)
{
    return x % 2;
}

int main(void)
{
    puts(PROGRAM_NAME " v" PROGRAM_VERSION);

    uint32_t uid = getUIDFromToday(0);
    if (uid == 0)
    {
        fputs("Error: Date unavailable\n", stderr);
        return 1;
    }

    printf("UID: %" PRIu32 "\n", uid);
    printf("Number: %" PRIu32 "\n", randomFromUID(uid));
    printf("Ranged: %" PRIu32 "\n", randomInRange(uid, MIN_NUMBER, MAX_NUMBER));

    uid = getUIDFromToday(55);
    if (uid == 0)
    {
        fputs("Error: Date unavailable\n", stderr);
        return 1;
    }

    printf("UID: %" PRIu32 "\n", uid);
    printf("Number: %" PRIu32 "\n", randomFromUID(uid));
    printf("Ranged: %" PRIu32 "\n", randomInRange(uid, MIN_NUMBER, MAX_NUMBER));
    return 0;
}