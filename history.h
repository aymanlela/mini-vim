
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
void snapshot_destroy(Snapshot *snapshot);
typedef struct {
    Snapshot *items[HISTORY_CAPACITY];
    size_t head;
    size_t count;
} Stack;
void stack_init(Stack *stack);
int stack_push(Stack *stack, Snapshot *snapshot);
Snapshot *stack_pop(Stack *stack);
void stack_clear(Stack *stack);
void history_init(History *history);
void history_clear(History *history);
// the histrory itself not be cleaned as it not allocated
int history_undo(History *history, Editor *editor);
#endif
