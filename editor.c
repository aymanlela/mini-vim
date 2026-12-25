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

static int action_needs_snapshot(MODE mode, Action action)
{
    if (mode == Normal) {
        return action == Normal_x ||
               action == Normal_dd ||
               action == Normal_o ||
               action == Normal_O;
    }

    return 0;
}


static int action_enters_insert(Action action)
{
    return action == Normal_i ||
           action == Normal_a ||
           action == Normal_I ||
           action == Normal_A ||
           action == Normal_o ||
           action == Normal_O;
}


static void save_snapshot(Editor *editor, Snapshot *snapshot)
{
    if (snapshot == NULL) {
        return;
    }

    stack_clear(&editor->history.redo_stack);

    if (!stack_push(&editor->history.undo_stack, snapshot)) {
        snapshot_destroy(snapshot);
    }
}
// static void save_snapshot(Editor *editor, Snapshot *snapshot)
// {
//     if (snapshot == NULL) {
//         return;
//     }

//     if (!stack_push(&editor->history.undo_stack, snapshot)) {
//         snapshot_destroy(snapshot);
//         return;
//     }

//     stack_clear(&editor->history.redo_stack);
// }

int editor_handle_key(Editor *editor, int key)
{
    if (editor == NULL || editor->state == NULL) {
        return 0;
    }

    MODE current_mode = editor->state->Mode;

    editor->state->redrawtype = REDRAW_NONE;

    Action action = interpret(key);

    int content_changed = 0;

    /* Normal Mode */
    if (current_mode == Normal) {

        Snapshot *before = NULL;

        int needs_snapshot =
            action_needs_snapshot(current_mode, action);

        int enters_insert = action_enters_insert(action);

        if (needs_snapshot || enters_insert) {

            before = snapshot_create(
                &editor->buffer,
                editor->state->row,
                editor->state->column,
                editor->state->modified
            );

            if (before == NULL) {
                return 0;
            }
        }

        if (action == Normal_u) {
            editor_undo(editor);
        }
        else if (action == Normal_ctrl_R) {
            editor_redo(editor);
        }
        else {
            content_changed = excute_Normal(
                action,
                current_mode,
                &editor->buffer,
                key
            );
        }

        /*
           If the action entered Insert Mode
           keep the snapshot until Insert Mode ends
        */
        if (editor->state->Mode == Insert && before != NULL) {

            editor->insert_before = before;
            editor->insert_changed = content_changed;
        }

        /*
           Normal operation that did not enter Insert Mode.
        */
        else if (before != NULL) {

            if (content_changed) {
                save_snapshot(editor, before);
            }
            else {
                snapshot_destroy(before);
            }
        }
    }

    /* Insert Mode */
    else if (current_mode == Insert) {

        content_changed = excute_Insert(
            action,
            current_mode,
            &editor->buffer,
            key
        );

        if (content_changed) {
            editor->insert_changed = 1;
        }

        /*
           Insert Mode has ended.
           Save one snapshot for the entire session.
        */
        if (editor->state->Mode != Insert) {

            if (editor->insert_changed) {
                save_snapshot(editor, editor->insert_before);
            }
            else {
                snapshot_destroy(editor->insert_before);
            }

            editor->insert_before = NULL;
            editor->insert_changed = 0;
        }
    }

    /* Command Mode */
    else if (current_mode == Command) {

        excute_Command(
            action,
            &editor->buffer,
            editor->filename
        );
    }

    display_update(
        &editor->buffer,
        editor->state,
        editor->filename
    );

    return 1;
}
