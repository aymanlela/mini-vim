#include <stdio.h>
#include "vim_io.h"
#include <ctype.h>
#include "Input.h"
#include "buffer.h"
#include "Normal.h"



static int set_location_normal(Buffer *buffer, int row, int col){
    if (buffer == NULL || row < 0 || col < 0) return 0;
    if ((size_t)row >= buffer->line_count) return 0;

    size_t length = buffer->lines[row].length;

    // Empty line: cursor must be at column 0.
    if (length == 0){
        if (col != 0) return 0;
    }

    // Nonempty line: cursor must be on an existing character.
    else if ((size_t)col >= length){
        return 0;
    }

    GLOBAL.row = row;
    GLOBAL.column = col;
    return 1;
}

static int set_location_insert(Buffer *buffer, int row, int col)
{
    if (buffer == NULL || row < 0 || col < 0) return 0;
    if ((size_t)row >= buffer->line_count) return 0;
    if ((size_t)col > buffer->lines[row].length) return 0;

    GLOBAL.row = row;
    GLOBAL.column = col;

    return 1;
}


static int move_vertical_normal(Buffer *buffer, int direction){  //direction is preferebly -1 or 1;

    int target_row = GLOBAL.row + direction;

    if(buffer == NULL || buffer->line_count == 0) return 0;
    if (target_row < 0 || (size_t)target_row >= buffer->line_count) return 0;

    int target_col = GLOBAL.column;
    size_t target_length = buffer->lines[target_row].length;

    if (target_length == 0) target_col = 0;
    else if ((size_t)target_col >= target_length){
        target_col = (int)target_length - 1;
    }

    return set_location_normal(buffer, target_row, target_col);
}



int excute_Normal(Action action, MODE mode, Buffer *buffer, int c){

    (void)mode;
    int content_changed = 0;
    // to tell editor if change made SUCCEEDED
    GLOBAL.message[0] = '\0';
    GLOBAL.redrawtype = REDRAW_NONE;

switch(action){  

    case Normal_h:
        set_location_normal(buffer, GLOBAL.row, GLOBAL.column - 1);
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_j:
        move_vertical_normal(buffer, 1);
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_k:
        move_vertical_normal(buffer, -1);
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_l:
        set_location_normal(buffer, GLOBAL.row, GLOBAL.column + 1);
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_i:
        GLOBAL.Mode = Insert;
        GLOBAL.pending = '\0';
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_a:
        GLOBAL.Mode = Insert;
        GLOBAL.pending = '\0';

        if (buffer->lines[GLOBAL.row].length > 0)
            set_location_insert(buffer, GLOBAL.row, GLOBAL.column + 1);
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_I:
    {
        Line *line = &buffer->lines[GLOBAL.row];
        int col = 0;

        while ((size_t)col < line->length &&
            isspace((unsigned char)line->data[col])){
            col++;
        }
        set_location_insert(buffer, GLOBAL.row, col);
        GLOBAL.Mode = Insert;
        GLOBAL.pending = '\0';
        GLOBAL.redrawtype = REDRAW_NONE;
        break;
    }

        case Normal_j:
            move_vertical_normal(buffer, 1);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

    case Normal_o:
        if(buffer_insert_line(buffer, GLOBAL.row +1, "") == BUFFER_OK){
            content_changed = 1; // to tell editor if change made SUCCEEDED
            GLOBAL.Mode = Insert;
            GLOBAL.pending = '\0';
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

    case Normal_O:
        if(buffer_insert_line(buffer, GLOBAL.row , "") == BUFFER_OK){
            content_changed = 1; // to tell editor if change made SUCCEEDED
            GLOBAL.Mode = Insert;
            GLOBAL.pending = '\0';

            if (buffer->lines[GLOBAL.row].length > 0)
                set_location_insert(buffer, GLOBAL.row, GLOBAL.column + 1);

            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Normal_I:
        {
            Line *line = &buffer->lines[GLOBAL.row];
            int col = 0;

        if (buffer_delete_char(buffer, GLOBAL.row, GLOBAL.column) == BUFFER_OK){
            content_changed = 1; // to tell editor if change made SUCCEEDED
            if ((size_t)GLOBAL.column >= line->length && GLOBAL.column > 0){
                GLOBAL.column--;
            }

            set_location_insert(buffer, GLOBAL.row, col);
            GLOBAL.Mode = Insert;
            GLOBAL.pending = '\0';
            GLOBAL.redrawtype = REDRAW_NONE;
            break;
        }

        case Normal_A:
            GLOBAL.Mode = Insert;
            GLOBAL.pending = '\0';
            set_location_insert(buffer, GLOBAL.row,
                (buffer->lines)[GLOBAL.row].length);
            GLOBAL.redrawtype = REDRAW_NONE;
            break;
        }
        content_changed = 1; // to tell editor if change made SUCCEEDED

        case Normal_o:
            if (buffer_insert_line(buffer, GLOBAL.row + 1, "") == BUFFER_OK) {
                content_changed = 1;
                // to tell editor if change made SUCCEEDED
                GLOBAL.Mode = Insert;
                GLOBAL.pending = '\0';
                set_location_insert(buffer, GLOBAL.row + 1, 0);
                GLOBAL.modified = 1;
                GLOBAL.redrawtype = REDRAW_FROM_LINE;
            }
            break;

        case Normal_O:
            if (buffer_insert_line(buffer, GLOBAL.row, "") == BUFFER_OK) {
                content_changed = 1;
                // to tell editor if change made SUCCEEDED
                GLOBAL.Mode = Insert;
                GLOBAL.pending = '\0';
                set_location_insert(buffer, GLOBAL.row, 0);
                GLOBAL.modified = 1;
                GLOBAL.redrawtype = REDRAW_FROM_LINE;
            }
            break;

        case Normal_x:
        {
            Line *line = &buffer->lines[GLOBAL.row];

            if (line->length == 0) {
                GLOBAL.redrawtype = REDRAW_NONE;
                break;
            }

            if ((size_t)GLOBAL.column >= line->length) {
                GLOBAL.redrawtype = REDRAW_NONE;
                break;
            }

            if (buffer_delete_char(buffer, GLOBAL.row, GLOBAL.column) == BUFFER_OK) {
                content_changed = 1;
                // to tell editor if change made SUCCEEDED

                if ((size_t)GLOBAL.column >= line->length && GLOBAL.column > 0) {
                    GLOBAL.column--;
                }

                GLOBAL.redrawtype = REDRAW_LINE;
                GLOBAL.modified = 1;
                break;
            }

            GLOBAL.redrawtype = REDRAW_NONE;
            break;
        }

        case Normal_dd:
        {
            int deleted_row = GLOBAL.row;

            if (buffer_delete_line(buffer, deleted_row) != BUFFER_OK) {
                GLOBAL.redrawtype = REDRAW_NONE;
                break;
            }

            content_changed = 1;
            // to tell editor if change made SUCCEEDED
            // Choose the row where the cursor should go.
            if ((size_t)deleted_row >= buffer->line_count)
                deleted_row = (int)buffer->line_count - 1;

            // The buffer must always contain at least one line.
            if (deleted_row < 0) {
                GLOBAL.redrawtype = REDRAW_NONE;
                break;
            }

            // Move to the first non-whitespace character.
            Line *line = &buffer->lines[deleted_row];
            size_t col = 0;

            while (col < line->length &&
                isspace((unsigned char)line->data[col])) {
                col++;
            }

            // An empty or whitespace-only line puts the cursor at column 0.
            if (col >= line->length)
                col = 0;

            set_location_normal(buffer, deleted_row, (int)col);

            GLOBAL.redrawtype = REDRAW_FROM_LINE;
            GLOBAL.modified = 1;
            break;
        }

        case Normal_u:
            // Undo will be handled by Editor.
            break;

        case Normal_ctrl_R:
            // Redo will be handled by Editor.
            break;

        case Normal_command_prompt:
            GLOBAL.Mode = Command;
            GLOBAL.pending = '\0';
            GLOBAL.redrawtype = REDRAW_NONE;
            break;

        case Action_None:
            if (c == 'd')
                GLOBAL.pending = 'd';
            break;

        default:
            GLOBAL.redrawtype = REDRAW_NONE;
            return 0;
    }

    case Normal_0:
        GLOBAL.column = 0;
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_$:
    {
        size_t length = buffer->lines[GLOBAL.row].length;
        if(length > 0) set_location_normal(buffer, GLOBAL.row, (int) length -1);
        else set_location_normal(buffer, GLOBAL.row, 0);
        
        GLOBAL.redrawtype = REDRAW_NONE;
        break;
    }

    case Normal_gg:
        GLOBAL.row = 0;
        GLOBAL.column = 0;
        GLOBAL.redrawtype = REDRAW_NONE;
        break;

    case Normal_G:
    {
        size_t line_count = buffer ->line_count;
        size_t length;

        if(line_count > 0){
            GLOBAL.row = (int) (line_count -1);
            length = buffer->lines[GLOBAL.row].length;
        }
        else {
            GLOBAL.row = 0; 
            length = 0;      
        }
        
        if(length > 0) GLOBAL.column = (int)(length -1);
        else GLOBAL.column = 0;

        GLOBAL.redrawtype = REDRAW_NONE;
        break;
    }

    case Normal_u:
        // in editor
        break;
    
    case Normal_ctrl_R:
        // in editor
        break;

    case Normal_command_prompt:
        GLOBAL.Mode = Command;
        GLOBAL.pending = '\0';
        GLOBAL.redrawtype = REDRAW_NONE;
        break;
    
    case Action_None:
        if(c == 'd') GLOBAL.pending = 'd';
        else if(c == 'g') GLOBAL.pending = 'g';
        //else if(): for all other 2 character commands
        else GLOBAL.pending = '\0';
        break;

    default:
        GLOBAL.redrawtype = REDRAW_NONE;
        return 0;

    return content_changed;
}
return content_changed;
}
