#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"
#include "history.h"
#include "Input.h"

typedef struct Editor {
    Buffer buffer;
    History history;
    GLOBALSTATE *state;
    const char *filename;
    Snapshot *insert_before;
    int insert_changed;
} Editor;
int editor_init(Editor *editor, GLOBALSTATE *state);

int editor_load_file(Editor *editor, const char *filename);

int editor_handle_key(Editor *editor, int key);

void editor_destroy(Editor *editor);

int editor_undo(Editor *editor);

int editor_redo(Editor *editor);

#endif