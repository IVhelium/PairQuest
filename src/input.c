#include "input.h"
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

bool input_read_line(char *buffer, size_t buffer_size)
{
    if (buffer == nullptr) return false;
    if (!fgets(buffer, buffer_size, stdin)) return false;

    int len = 0;
    while (buffer[len] != '\0') len++;

    // Clear buffer
    if (len > 0 && buffer[len - 1] != '\n')
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF){}

        return false;
    }

    if (len > 0 ) buffer[len - 1] = '\0';

    return true;
}

bool input_limit_check(int value, int min, int max)
{
    bool min_ok = value >= min;
    bool max_ok = value <= max;

    return min_ok && max_ok;
}

bool input_read_int(int *value, size_t buffer_size)
{
    char buffer[buffer_size];
    if (!input_read_line(buffer, sizeof(buffer))) return false;

    char *endPtr;
    long result = strtol(buffer, &endPtr, 10);

    if (result > INT_MIN || result > INT_MAX) return false;
    if (endPtr == buffer || *endPtr != '\n') return false;

    *value = (int)result;

    return true;
}
