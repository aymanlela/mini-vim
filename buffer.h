#ifndef BUFFER_H
#define BUFFER_H
#include <stddef.h>
typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} Line;
#endif 