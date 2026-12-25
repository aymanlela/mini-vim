#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"
#include "Insert.h"



static int set_location_insert(Buffer *buffer, int row, int col)
{
    if (buffer == NULL || row < 0 || col < 0) return 0;
    if ((size_t)row >= buffer->line_count) return 0;
    if ((size_t)col > buffer->lines[row].length) return 0;

    GLOBAL.row = row;
    GLOBAL.column = col;

    return 1;
}

static int move_vertical_insert(Buffer *buffer, int direction)
{
    int target_row = GLOBAL.row + direction;

    if (target_row < 0 || (size_t)target_row >= buffer->line_count) return 0;

    int target_col = GLOBAL.column;
    size_t target_length = buffer->lines[target_row].length;

    if ((size_t)target_col > target_length) 
        target_col = (int)target_length;

    return set_location_insert(buffer, target_row, target_col);
}







int excute_Insert(Action action, MODE mode, Buffer *buffer, int c)
{
    (void)mode;
    int content_changed = 0;

    GLOBAL.message[0] = '\0';
    GLOBAL.redrawtype = REDRAW_NONE;

    switch(action) {

        case Insert_up:
            move_vertical_insert(buffer, -1);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_down:
            move_vertical_insert(buffer, 1);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_left:
            set_location_insert(buffer, GLOBAL.row, GLOBAL.column - 1);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_right:
            set_location_insert(buffer, GLOBAL.row, GLOBAL.column + 1);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_character:
            if (buffer_insert_char(buffer, GLOBAL.row, GLOBAL.column, c) == BUFFER_OK) {
                content_changed = 1;
                GLOBAL.column++;
                GLOBAL.redrawtype = REDRAW_LINE;
                GLOBAL.modified = 1;
                break;
            }

            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_delete:

            if (GLOBAL.column == 0 && GLOBAL.row > 0) {
                if (buffer_join_lines(buffer, GLOBAL.row - 1) == BUFFER_OK) {
                    content_changed = 1;
                    GLOBAL.row--;
                    GLOBAL.column = buffer->lines[GLOBAL.row].length;
                    GLOBAL.modified = 1;
                    GLOBAL.redrawtype = REDRAW_FROM_LINE;
                }
            }

            else if (GLOBAL.column > 0) {
                if (buffer_delete_char(buffer, GLOBAL.row, GLOBAL.column - 1) == BUFFER_OK) {
                    content_changed = 1;
                    GLOBAL.column--;
                    GLOBAL.modified = 1;
                    GLOBAL.redrawtype = REDRAW_LINE;
                }
            }
            break;

        case Insert_esc:
            GLOBAL.Mode = Normal;
            if (GLOBAL.column > 0)
                GLOBAL.column--;
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Insert_enter:
            if (buffer_split_line(buffer, GLOBAL.row, GLOBAL.column) == BUFFER_OK) {
                content_changed = 1;
                GLOBAL.row++;
                GLOBAL.column = 0;
                GLOBAL.redrawtype = REDRAW_ALL;
                GLOBAL.modified = 1;
                break;
            }

            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        default:
            GLOBAL.redrawtype = REDRAW_NONE;
            return 0;
    }

    return content_changed;
}
