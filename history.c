#include "history.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

Snapshot *snapshot_create(
    const Buffer *source,
    int cursor_row,
    int cursor_col,
    int modified
)
{
    if (source == NULL) {
        return NULL;
    }

    if (source->line_count > source->capacity) {
        return NULL;
    }

    if (source->line_count > 0 && source->lines == NULL) {
        return NULL;
    }

    if (source->line_count > SIZE_MAX / sizeof(Line)) {
        return NULL;
    /*
    This protects overflow when calculating the amount of memory required
    */
    }

    Snapshot *snapshot = malloc(sizeof(Snapshot));
    // We allocate space for the struct itself
    if (snapshot == NULL) {
        return NULL;
    }
    // Initialization the buffer 
    snapshot->buffer.lines = NULL;
    snapshot->buffer.line_count = 0;
    snapshot->buffer.capacity = 0;

    snapshot->cursor_row = cursor_row;
    snapshot->cursor_col = cursor_col;
    snapshot->modified = modified;

    if (source->line_count == 0) {
        return snapshot;
    }

    snapshot->buffer.lines = malloc(
        source->line_count * sizeof(Line)
    );// We allocate space for the lines


    if (snapshot->buffer.lines == NULL) {
        free(snapshot);
        return NULL;
    }

    snapshot->buffer.capacity = source->line_count;

    for (size_t i = 0; i < source->line_count; i++) {

        const Line *src_line = &source->lines[i];

        if (src_line->data == NULL ||
            src_line->length >= src_line->capacity) {
            buffer_free(&snapshot->buffer);
            free(snapshot);
            return NULL;
        }

        Line *dest_line = &snapshot->buffer.lines[i];

        dest_line->length = src_line->length;
        dest_line->capacity = src_line->length + 1;

        dest_line->data = malloc(dest_line->capacity);
        // We allocate space for each line
        if (dest_line->data == NULL) {
            buffer_free(&snapshot->buffer);
            free(snapshot);
            return NULL;
        }

        memcpy(
            dest_line->data,
            src_line->data,
            src_line->length + 1   //to copy '\0'
        );

        snapshot->buffer.line_count++;
    }

    return snapshot;
}