#pragma once

#include <stddef.h>

bool input_read_line(char *buffer, size_t buffer_size);
bool input_read_int(int *value, int min, int max, size_t buffer_size);
