#include <stdio.h>
#include "vim_io.h"
#include "buffer.h"
#include "Display.h"

void display_init(Buffer *buffer, GLOBALSTATE *state){
    state->display.first_visible_row = 0;
    state->display.first_visible_column = 0;

    state->row = 0;
    state->column = 0;

    clear_screen();

    // Draw the initial screen.
    display_redraw_buffer(buffer, state);

    // Draw the status bar.
    display_statusbar(state);

    // Position the terminal cursor.
    position_cursor(state);
}


// still to be added in display_render
static void hide_terminal_cursor(void);
static void show_terminal_cursor(void);


void display_update(Buffer *buffer, GLOBALSTATE *state){
    int old_first_row = state->display.first_visible_row;
    int old_first_column = state->display.first_visible_column;

    is_curser_visible(state);

    // If the viewport changed, the entire visible buffer
    // must be redrawn.
    if (old_first_row != state->display.first_visible_row ||
        old_first_column != state->display.first_visible_column){
        state->redrawtype = REDRAW_ALL;
    }

    // Perform the requested redraw.
    display_redraw(buffer, state);

    // Update the status bar.
    display_statusbar(state);

    // Restore the terminal cursor to its correct position.
    position_cursor(state);
}

/*void display_position_cursor(DisplayState *display) {

    int screen_row =
        GLOBAL.row - display->first_visible_row + 1;

    int screen_column =
        GLOBAL.column - display->first_visible_column + 1;

    move_cursor(screen_row, screen_column);
}



/*
the full image currently:
_ added REDRAWTYPE to GLOBAL
_ added displaystate to GLOBAL
_added message to GLOBAL

_ excute_action will return RedrawType object, same as all 3 excute functions
_ Command.c will modify GLOBAL.message

_ display.c: gets the RedrawType, and decides what to be reprinted on screen:
        * reprint nothing
        * reprint the entire line that has been editted
        * reprint from the line that has been editted to the end of the visible buffer
        * reprint the entire visible buffer
_ visible buffer: 24 lines, 80 columns, any action or update on the buffer is in the visible region only
_ display functions:
    * display_init(): before the main loop
    * display_redraw_line() reprints an entire line
    * display_redraw_from_line() reprints from editting line to the last of visible buffer
    * display_redraw_buffer() redraws the entire visible buffer
    * display_redraw(): gets RedrawType and based on it chooses one of the three redraw functions (if else)
    => if a line is empty and is in the visible screen: print ~
    * Display_statusbar(): displays status bar
    * position_cursor(): places terminal cursor
    * display_update():  responsible for everything and scrolling
        1. Check whether the cursor is still visible  (is_curser_visible())
        2. If not, adjust the visible region.
        3. If the visible region changed, force REDRAW_ALL.
        4. Redraw according to GLOBAL.RedrawType.
        5. Update the status bar.
        6. Position the terminal cursor.
*/