
#ifndef HISTORY_H
#define HISTORY_H

#include "buffer.h"

#define HISTORY_CAPACITY 150

typedef struct {
    Buffer buffer;
    int cursor_row;
    int cursor_col;
    int modified;
} Snapshot;

typedef struct {
    Snapshot *items[HISTORY_CAPACITY];
    int head;
    int count;
} Stack;

typedef struct {
    Stack undo_stack;
    Stack redo_stack;
} History;

Snapshot *snapshot_create(
    const Buffer *source,
    int cursor_row,
    int cursor_col,
    int modified
);

#endif
