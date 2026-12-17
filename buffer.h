#ifndef BUFFER_H
#define BUFFER_H
#include <stddef.h>
typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} Line;
typedef struct {
    Line *lines;
    size_t line_count;
    size_t capacity;
} Buffer;
typedef enum {
    BUFFER_OK,
    BUFFER_INVALID_ARGUMENT,
    BUFFER_OUT_OF_RANGE,
    BUFFER_OUT_OF_MEMORY
} BufferResult;
BufferResult buffer_init(Buffer *buffer);
void buffer_free(Buffer *buffer);
BufferResult buffer_reserve(
    Buffer *buffer,
    size_t required_capacity
);
BufferResult line_reserve(Line * line ,size_t required_capacity);
Line *buffer_get_line(
    Buffer *buffer,
    size_t index
);
BufferResult buffer_insert_char(
    Buffer *buffer,
    size_t line_index,
    size_t column,
    char ch
);
BufferResult buffer_delete_char(
    Buffer *buffer,
    size_t line_index,
    size_t column
);
BufferResult buffer_get_char(
    Buffer *buffer,
    size_t line_index,
    size_t column,
    char *out_char
);
BufferResult buffer_insert_line(
    Buffer *buffer,
    size_t index,
    const char *text
);
BufferResult buffer_delete_line(
    Buffer *buffer,
    size_t index
);
BufferResult buffer_split_line(
    Buffer *buffer,
    size_t line_index,
    size_t column
);
BufferResult buffer_join_lines(
    Buffer *buffer,
    size_t line_index
);
#endif 