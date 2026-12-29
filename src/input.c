#include "input.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool input_parse_int(const char *buffer, int *value);
static bool input_limit_check(int value, int min, int max);

static bool input_parse_int(const char *buffer, int *value)
{
    char *endPtr;
    errno = 0;
    long result = strtol(buffer, &endPtr, 10);

    if (errno == ERANGE) return false; // strtol overflow verification
    if (result < INT_MIN || result > INT_MAX) return false;
    if (endPtr == buffer || *endPtr != '\0') return false;

    *value = (int)result;

    return true;
}

static bool input_limit_check(int value, int min, int max)
{
    bool min_ok = value >= min;
    bool max_ok = value <= max;

    return min_ok && max_ok;
}

bool input_read_line(char *buffer, size_t buffer_size)
{
    if (buffer == nullptr) return false;
    if (buffer_size < 2 || buffer_size >= INT_MAX) return false;
    if (!fgets(buffer, buffer_size, stdin)) return false;

    size_t len = 0;
    while (buffer[len] != '\0') len++;

    // Clear buffer
    if (len > 0 && buffer[len - 1] != '\n')
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return false;
    }

    if (len > 0) buffer[len - 1] = '\0';

    return true;
}

bool input_read_int(int *value, int min, int max, size_t buffer_size)
{
    if (value == nullptr) return false;
    if (buffer_size < 2 || buffer_size >= INT_MAX) return false;

    int temp_value;
    char buffer[buffer_size];
    
    if (!input_read_line(buffer, buffer_size)) return false;
    if (!input_parse_int(buffer, &temp_value)) return false;
    if (!input_limit_check(temp_value, min, max)) return false;

    *value = temp_value;

    return true;
}
