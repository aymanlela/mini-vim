#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"
#include "history.h"
#include "Input.h"

typedef struct Editor {
    Buffer buffer;
    History history;
    GLOBALSTATE *state;
} Editor;

int editor_init(Editor *editor, GLOBALSTATE *state);

void editor_destroy(Editor *editor);

int editor_undo(Editor *editor);

int editor_redo(Editor *editor);

#endif