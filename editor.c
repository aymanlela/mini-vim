#include "editor.h"
#include "file_io.h"
#include "Normal.h"
#include "Insert.h"
#include "Command.h"
#include "Display.h"
int editor_init(Editor *editor, GLOBALSTATE *state)
{
    if (editor == NULL || state == NULL) {
        return 0;
    }

    editor->state = state;

    BufferResult result = buffer_init(&editor->buffer);

    if (result != BUFFER_OK) {
        editor->state = NULL;
        return 0;
    }

    history_init(&editor->history);

    return 1;
}
void editor_destroy(Editor *editor)
{
    if (editor == NULL) {
        return;
    }

    history_clear(&editor->history);

    buffer_free(&editor->buffer);

    editor->state = NULL;
}
    int editor_load_file(Editor *editor, const char *filename)
{
    if (editor == NULL || editor->state == NULL ||
        filename == NULL || filename[0] == '\0') {
        return 0;
    }

    FileResult result = file_load(&editor->buffer, filename);

    if (result != FILE_OK && result != FILE_NOT_FOUND) {
        return 0;
    }

    editor->filename = filename;

    editor->state->row = 0;
    editor->state->column = 0;
    editor->state->modified = 0;
    editor->state->redrawtype = REDRAW_ALL;

    return 1;
}
int editor_undo(Editor *editor)
{
    if (editor == NULL || editor->state == NULL) {
        return 0;
    }

    int result = history_undo(&editor->history, editor);

    if (result) {
        editor->state->redrawtype = REDRAW_ALL;
    }

    return result;
}
int editor_redo(Editor *editor)
{
    if (editor == NULL || editor->state == NULL) {
        return 0;
    }

    int result = history_redo(&editor->history, editor);

    if (result) {
        editor->state->redrawtype = REDRAW_ALL;
    }

    return result;
}
