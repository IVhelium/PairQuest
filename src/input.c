#include "input.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool input_parse_int(const char *buffer, int *value);
static bool input_limit_check(int value, int min, int max);
static bool input_string_equals(const char *first, const char *second);
static bool input_is_exit_command(const char *buffer);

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

static bool input_string_equals(const char *first, const char *second)
{
    if (first == nullptr || second == nullptr) return false;

    size_t len = 0;

    while (first[len] != '\0' && second[len] != '\0')
    {
        if (first[len] != second[len]) return false;
        len++;
    }

    return first[len] == second[len];
}

static bool input_is_exit_command(const char *buffer)
{
    if (buffer == nullptr) return false;

    return input_string_equals(buffer, "exit") || input_string_equals(buffer, "Exit") ||
           input_string_equals(buffer, "EXIT") || input_string_equals(buffer, "Quit");
}

bool input_read_line(char *buffer, size_t buffer_size)
{
    if (buffer == nullptr) return false;
    if (buffer_size < 2 || buffer_size >= INPUT_MAX_BUFFER_SIZE) return false;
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

InputResult input_read_int(int *value, int min, int max, size_t buffer_size)
{
    if (value == nullptr || min > max) return INPUT_ERROR;
    if (buffer_size < 2 || buffer_size >= INPUT_MAX_BUFFER_SIZE) return INPUT_ERROR;

    int temp_value;
    char buffer[buffer_size];

    if (!input_read_line(buffer, buffer_size)) return INPUT_ERROR;
    if (input_is_exit_command(buffer)) return INPUT_EXIT;
    if (!input_parse_int(buffer, &temp_value)) return INPUT_INVALID;
    if (!input_limit_check(temp_value, min, max)) return INPUT_INVALID;

    *value = temp_value;

    return INPUT_OK;
}
