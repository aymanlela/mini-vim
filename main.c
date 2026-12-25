#include <stdio.h>
#include "vim_io.h"
#include "editor.h"
#include "Display.h"

/* 
':' only switches the mode; Command_action then reads the whole line itself,
   so no key must be consumed here while in Command mode
    */
static int next_key(void)
{
    if (GLOBAL.Mode == Command) {
        return 0;
    }
    return read_key();
}

/* Typing a command echoes a newline that may scroll the terminal. */
static void redraw_screen(Editor *editor)
{
    display_draw_buffer(&editor->buffer, &GLOBAL);
    display_status_bar(editor->filename);
    display_position_cursor(&GLOBAL);
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Editor editor = {0};

    if (!editor_init(&editor, &GLOBAL)) {
        fprintf(stderr, "Error: out of memory\n");
        return 1;
    }

    if (!editor_load_file(&editor, argv[1])) {
        fprintf(stderr, "Error: cannot open '%s'\n", argv[1]);
        editor_destroy(&editor);
        return 1;
    }

    display_init(&editor.buffer, &GLOBAL, editor.filename);

    while (!GLOBAL.quit_request) {
        int was_command = (GLOBAL.Mode == Command);
        int key = next_key();

        if (key == VIM_KEY_EOF) {
            break;
        }

        if (!editor_handle_key(&editor, key)) {
            snprintf(GLOBAL.message, sizeof(GLOBAL.message),
                     "Error: out of memory");
            display_status_bar(editor.filename);
            display_position_cursor(&GLOBAL);
        }

        if (was_command) {
            redraw_screen(&editor);
        }
    }

    clear_screen();

    /* Still set if the input ended in the middle of an Insert session. */
    snapshot_destroy(editor.insert_before);
    editor_destroy(&editor);

    return 0;
}