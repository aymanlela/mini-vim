#include "editor.h"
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