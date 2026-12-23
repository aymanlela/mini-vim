#include <stdio.h>
#include "vim_io.h"
#include "buffer.h"
#include "Display.h"
#include "Input.h"

void display_init(Buffer *buffer, GLOBALSTATE *state)
{
    state->display.first_visible_row = 0;
    state->display.first_visible_column = 0;

    clear_screen();
    display_draw_buffer(buffer, state);  //current buffer (empty or loaded from a file)
    //display_status_bar()
    display_position_cursor(state);
}


// still to be added in display_render
static void hide_terminal_cursor(void);
static void show_terminal_cursor(void);

void display_position_cursor(GLOBALSTATE *state){ //converts buffer cordinates to screen cordinates
    int screen_row = state->row - state->display.first_visible_row + 1;
    int screen_column = state->column - state->display.first_visible_column + 1;

    move_cursor(screen_row, screen_column);
}

int display_is_curser_visible(GLOBALSTATE *state){  // 1 if curser in visible screen
    int first_row = state->display.first_visible_row;
    int first_column = state->display.first_visible_column;
    int visible_row = state->row - first_row;
    int visible_column = state->column - first_column;

    if (visible_row < 0 || visible_row >= TEXT_ROWS) return 0;
    if (visible_column < 0 || visible_column >= TEXT_WIDTH) return 0;

    return 1;
}

void display_draw_line(Buffer *buffer, GLOBALSTATE *state, int row){
    // if line not in buffer, print '~', else print the entire buffer line
    int screen_row = row - state->display.first_visible_row + 1;
    if (screen_row < 1 || screen_row > TEXT_ROWS) return;

    move_cursor(screen_row, 1);

    if (row >= buffer->line_count) printf("~");

    else{
        Line *line = &buffer->lines[row];
        size_t start = state->display.first_visible_column;
        size_t length = 0;

        if (start < line->length){
            length = line->length - start;
            if (length > TEXT_WIDTH) length = TEXT_WIDTH;
        }
        if (length > 0){
            fwrite(line->data + start, 1, length, stdout);
        }
    }
    printf("\033[K"); //prints " " to the end of terminal window
}

void display_draw_from_line(Buffer *buffer, GLOBALSTATE *state, int row)
{
    int last_visible_row = state->display.first_visible_row + TEXT_ROWS - 1;

    for (int i = row; i <= last_visible_row; i++){
        display_draw_line(buffer, state, i);
    }
}

void display_draw_buffer(Buffer *buffer, GLOBALSTATE *state){
    int first_row = state->display.first_visible_row;

    for (int i = 0; i < TEXT_ROWS; i++){
        display_draw_line(buffer, state, first_row + i);
    }
}





void display_update(Buffer *buffer, GLOBALSTATE *state)
{
    int old_first_row = state->display.first_visible_row;
    int old_first_column = state->display.first_visible_column;

    // Check whether the cursor is visible.
    if (!display_is_curser_visible(state)){

        // adjust screen vertically.

        if (state->row < state->display.first_visible_row){
            state->display.first_visible_row = state->row;
        }
        else if (state->row >= state->display.first_visible_row + TEXT_ROWS){
            state->display.first_visible_row = state->row - TEXT_ROWS + 1;
        }

        // adjust screen horizontally.
        if (state->column < state->display.first_visible_column){
            state->display.first_visible_column = state->column;
        }
        else if (state->column >= state->display.first_visible_column + TEXT_WIDTH){
            state->display.first_visible_column = state->column - TEXT_WIDTH + 1;
        }
    }


    // Determine if scrolling occurred.
    if (old_first_row != state->display.first_visible_row ||
        old_first_column != state->display.first_visible_column){
        state->redrawtype = REDRAW_ALL;
    }

    // Perform the requested redraw.
    switch (state->redrawtype){
        case REDRAW_NONE:
            break;

        case REDRAW_LINE:
            display_draw_line(buffer, state, state->row);
            break;

        case REDRAW_FROM_LINE:
            display_draw_from_line(buffer, state, state->row);
            break;

        case REDRAW_ALL:
            display_draw_buffer(buffer, state);
            break;
    }

    // Restore the terminal cursor.
    display_position_cursor(state);
}



/*
the full image currently:
_ added REDRAWTYPE to GLOBAL
_ added displaystate to GLOBAL
_ added message to GLOBAL

_ not needed: excute_action will return RedrawType object, same as all 3 excute functions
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
    * is_curser_visible(): checks if curser is in the visible screen
    * display_update():  responsible for everything and scrolling
        1. Check whether the cursor is still visible  (is_curser_visible())
        2. If not, adjust the visible region.
        3. If the visible region changed, force REDRAW_ALL.
        4. Redraw according to GLOBAL.RedrawType.
        5. Update the status bar.
        6. Position the terminal cursor.
*/