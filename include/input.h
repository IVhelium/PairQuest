#pragma once

#include <stddef.h>

bool input_read_line(char *buffer, size_t buffer_size);
bool input_limit_check(int value, int min, int max);
bool input_read_int(int *value, size_t buffer_size);
