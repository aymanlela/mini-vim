#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"



void excute_Insert(Action action, MODE mode, Buffer *buffer, Input *input){

switch(action){

    Line *line;

    case Insert_up:
        travel_cursor(buffer, GLOBAL.row -1, GLOBAL.column);
        break;

    case Insert_down:
        travel_cursor(buffer, GLOBAL.row +1, GLOBAL.column);
        break;

    case Insert_left:
        travel_cursor(buffer, GLOBAL.row, GLOBAL.column -1);
        break;

    case Insert_right:
        travel_cursor(buffer, GLOBAL.row, GLOBAL.column +1);
        break;

    case Insert_character:
        buffer_insert_char(buffer,GLOBAL.row,GLOBAL.column,input->c);
        line = buffer_get_line(buffer, GLOBAL.row);
        printf("%s",(line->data) + GLOBAL.column);
        GLOBAL.column++;
        travel_cursor(buffer, GLOBAL.row, GLOBAL.column);
        break;

    case Insert_delete:
        buffer_delete_char(buffer,GLOBAL.row,GLOBAL.column);
        line = buffer_get_line(buffer, GLOBAL.row);
        printf("%s",(line->data) + GLOBAL.column); printf(" ");
        if(GLOBAL.column > 0) GLOBAL.column--;
        travel_cursor(buffer, GLOBAL.row, GLOBAL.column); 
        break;

    case Insert_esc:
        GLOBAL.Mode = Insert;
        break;

    case Insert_enter:
        
        break;

    default: return;
}
}


