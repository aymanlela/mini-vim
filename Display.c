#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "Display.h"
#include "Input.h"

char Status_Bar[STATUS_BAR_WIDTH +1] = {0};


void display_init(Buffer *buffer, GLOBALSTATE *state, const char *filename){
    state->display.first_visible_row = 0;
    state->display.first_visible_column = 0;

    clear_screen();
    display_draw_buffer(buffer, state);  //current buffer (empty or loaded from a file)
    display_status_bar(filename);
    display_position_cursor(state);
}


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

    if ((size_t)row >= buffer->line_count) printf("~");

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


void display_draw_from_line(Buffer *buffer, GLOBALSTATE *state, int row){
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

static void put_field(char *bar, int offset, int width, const char *value){
    if (value == NULL) return;
    int length = strlen(value);

    if (length > width) length = width;
    memcpy(bar + offset, value, length);
}


void display_status_bar(const char *filename){
    char mode[20];
    char coordinates[32];
    char modified[10];

    // Determine mode.
    switch (GLOBAL.Mode) {
        case Insert:  strcpy(mode, "-- INSERT --");  break;
        case Normal:  strcpy(mode, "-- NORMAL --");  break;
        case Command: strcpy(mode, "-- COMMAND --"); break;
        default:      strcpy(mode, "-- UNKNOWN --"); break;
    }

    // Modified state.
    if (GLOBAL.modified) strcpy(modified, "UNSAVED");
    else strcpy(modified, "SAVED");

    // Coordinates
    int row = GLOBAL.row + 1;
    int column = GLOBAL.column + 1;

    if(row < 0) row = 0;
    if(column < 0) column = 0;
    if (row > 999) row = 999;
    if (column > 999) column = 999;

    snprintf(coordinates, sizeof(coordinates), "%3d,%3d", row, column);

    // clear the bar
    memset(Status_Bar, ' ', STATUS_BAR_WIDTH);

    if (GLOBAL.Mode == Command) {
        put_field(Status_Bar, STATUS_BAR_WIDTH - (int)strlen(mode),
                  (int)strlen(mode), mode);
    }
    else {
        put_field(Status_Bar, 0,   20, mode);
        put_field(Status_Bar, 20,  40, filename);
        put_field(Status_Bar, 60,  40, GLOBAL.message);
        put_field(Status_Bar, 100, 10, coordinates);
        put_field(Status_Bar, 110, 10, modified);
    }
    Status_Bar[STATUS_BAR_WIDTH] = '\0';

    // Print.
    move_cursor(SCREEN_HEIGHT, 1);
    printf("%s", Status_Bar);
    printf("\033[K");
    fflush(stdout);
}


void display_update(Buffer *buffer, GLOBALSTATE *state, const char *filename){
    //hide curser:
    printf("\033[?25l");
    fflush(stdout); 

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
    //print the status bar
    display_status_bar(filename);
    // Restore the terminal cursor
    display_position_cursor(state);

    //show curser:
    printf("\033[?25h");
    fflush(stdout);
}