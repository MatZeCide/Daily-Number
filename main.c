#include <stdio.h>

#define PROGRAM_NAME "Daily Number"

#ifndef PROGRAM_VERSION
#define PROGRAM_VERSION "?"
#endif

int main(void)
{
    puts(PROGRAM_NAME " v" PROGRAM_VERSION);
    return 0;
}