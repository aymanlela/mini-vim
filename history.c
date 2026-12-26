#include "history.h"
#include "editor.h"
#include "Input.h"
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

void snapshot_destroy(Snapshot *snapshot)
{
    if (snapshot == NULL) {
        return;
    }

    buffer_free(&snapshot->buffer);

    free(snapshot);
}
void stack_init(Stack *stack)
{
    if (stack == NULL) {
        return;
    }

    stack->head = 0;
    stack->count = 0;

    for (size_t i = 0; i < HISTORY_CAPACITY; i++) {
        stack->items[i] = NULL;
    }
}
int stack_push(Stack *stack, Snapshot *snapshot)
{
    if (stack == NULL || snapshot == NULL) {
        return 0;
    }

    size_t index;

    if (stack->count == HISTORY_CAPACITY) {

        snapshot_destroy(stack->items[stack->head]);

        stack->items[stack->head] = NULL;

        stack->head = (stack->head + 1) % HISTORY_CAPACITY;

        stack->count--;
    }

    index = (stack->head + stack->count) % HISTORY_CAPACITY;

    stack->items[index] = snapshot;

    stack->count++;

    return 1;
}

Snapshot *stack_pop(Stack *stack)
{
    if (stack == NULL || stack->count == 0) {
        return NULL;
    }

    size_t top = (stack->head + stack->count - 1)
                 % HISTORY_CAPACITY;

    Snapshot *snapshot = stack->items[top];

    stack->items[top] = NULL;

    stack->count--;

    return snapshot;
}
void stack_clear(Stack *stack)
{
    if (stack == NULL) {
        return;
    }
    for (size_t i = 0; i < stack->count; i++) {
        size_t index = (stack->head + i) % HISTORY_CAPACITY;
        snapshot_destroy(stack->items[index]);
        stack->items[index] = NULL;
    }
    stack->head = 0;
    stack->count = 0;
}
void history_init(History *history)
{
    if (history == NULL) {
        return;
    }

    stack_init(&history->undo_stack);
    stack_init(&history->redo_stack);
}
void history_clear(History *history)
{
    if (history == NULL) {
        return;
    }

    stack_clear(&history->undo_stack);
    stack_clear(&history->redo_stack);
}
int history_undo(History *history, Editor *editor)
{
    if (history == NULL || editor == NULL || editor->state == NULL) {
        return 0;
    }
    GLOBAL.message[0] = '\0';

    if (history->undo_stack.count == 0) {
        strcpy(GLOBAL.message, "Nothing to undo");
        return 0;
    }


    // 1. Save current editor state
    Snapshot *current = snapshot_create(
        &editor->buffer,
        editor->state->row,
        editor->state->column,
        editor->state->modified
    );

    if (current == NULL) {
        return 0;
    }

    // 2. Push current state into Redo
    if (!stack_push(&history->redo_stack, current)) {
        snapshot_destroy(current);
        return 0;
    }

    current = NULL;

    // 3. Get target snapshot from Undo
    Snapshot *target = stack_pop(&history->undo_stack);

    if (target == NULL) {
        Snapshot *failed = stack_pop(&history->redo_stack);
        snapshot_destroy(failed);
        return 0;
    }

    // 4. Swap Buffer
    Buffer temp_buffer = editor->buffer;

    editor->buffer = target->buffer;
    target->buffer = temp_buffer;

    // 5. Swap cursor row
    int temp_row = editor->state->row;

    editor->state->row = target->cursor_row;
    target->cursor_row = temp_row;

    // 6. Swap cursor column
    int temp_col = editor->state->column;

    editor->state->column = target->cursor_col;
    target->cursor_col = temp_col;

    // 7. Swap modified flag
    int temp_modified = editor->state->modified;

    editor->state->modified = target->modified;
    target->modified = temp_modified;

    // 8. Destroy old editor state
    snapshot_destroy(target);
    target = NULL;

    return 1;
}
int history_redo(History *history, Editor *editor)
{
    if (history == NULL || editor == NULL || editor->state == NULL) {
        return 0;
    }

    GLOBAL.message[0] = '\0';

    Stack *redo = &history->redo_stack;

    if (redo->count > HISTORY_CAPACITY || redo->head >= HISTORY_CAPACITY) {
        return 0;
    }
    if(redo->count == 0){
        strcpy(GLOBAL.message, "Nothing to redo");
        return 0;
    }

    size_t top = (redo->head + redo->count - 1)
                 % HISTORY_CAPACITY;

    if (redo->items[top] == NULL) {
        return 0;
    }

    // 1. Save current editor state
    Snapshot *current = snapshot_create(
        &editor->buffer,
        editor->state->row,
        editor->state->column,
        editor->state->modified
    );

    if (current == NULL) {
        return 0;
    }

    // 2. Push current state into Undo
    if (!stack_push(&history->undo_stack, current)) {
        snapshot_destroy(current);
        return 0;
    }

    current = NULL;

    // 3. Get target snapshot from Redo
    Snapshot *target = stack_pop(&history->redo_stack);

    // 4. Swap Buffer
    Buffer temp_buffer = editor->buffer;

    editor->buffer = target->buffer;
    target->buffer = temp_buffer;

    // 5. Swap cursor row
    int temp_row = editor->state->row;

    editor->state->row = target->cursor_row;
    target->cursor_row = temp_row;

    // 6. Swap cursor column
    int temp_col = editor->state->column;

    editor->state->column = target->cursor_col;
    target->cursor_col = temp_col;

    // 7. Swap modified flag
    int temp_modified = editor->state->modified;

    editor->state->modified = target->modified;
    target->modified = temp_modified;

    // 8. Destroy old editor state
    snapshot_destroy(target);
    target = NULL;

    return 1;
}

