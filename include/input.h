#pragma once

#include <stddef.h>

constexpr int INPUT_MAX_BUFFER_SIZE = 1024;

typedef enum InputResult {
    INPUT_OK,
    INPUT_INVALID,
    INPUT_EXIT,
    INPUT_ERROR
} InputResult;

bool input_read_line(char *buffer, size_t buffer_size);
InputResult input_read_int(int *value, int min, int max, size_t buffer_size);
