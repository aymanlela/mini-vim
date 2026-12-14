#include "buffer.h"
#include <stdlib.h>
#include <stdint.h>

BufferResult buffer_init(Buffer *buffer)
{
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    buffer->lines = NULL;
    buffer->line_count = 0;
    buffer->capacity = 0;

    buffer->lines = malloc(sizeof(Line));

    if (buffer->lines == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines[0].data = malloc(sizeof(char));

    if (buffer->lines[0].data == NULL) {
        free(buffer->lines);
        buffer->lines = NULL;

        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines[0].data[0] = '\0';
    buffer->lines[0].length = 0;
    buffer->lines[0].capacity = 1;

    buffer->line_count = 1;
    buffer->capacity = 1;

    return BUFFER_OK;
}


void buffer_free(Buffer *buffer)
{
    if (buffer == NULL) {
        return;
    }

    for (size_t i = 0; i < buffer->line_count; i++) {
        free(buffer->lines[i].data);
    }

    free(buffer->lines);

    buffer->lines = NULL;
    buffer->line_count = 0;
    buffer->capacity = 0;
}
BufferResult buffer_reserve(
    Buffer *buffer,
    size_t required_capacity
){
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }
    if (required_capacity <= buffer->capacity) {
        return BUFFER_OK;}
    size_t new_capacity = buffer->capacity;
    while (new_capacity < required_capacity) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required_capacity;
            break;
        }
        new_capacity *= 2;
    }
    if (new_capacity > SIZE_MAX / sizeof(Line)) {
    return BUFFER_OUT_OF_RANGE;
    }   
    Line *new_lines = realloc(
        buffer->lines,
        new_capacity * sizeof(Line)
    );
    if (new_lines == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines = new_lines;
    buffer->capacity = new_capacity;
    return BUFFER_OK;   
}
