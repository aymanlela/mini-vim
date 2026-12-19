#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"



void excute_Insert(Action action, MODE mode, Buffer *buffer, Input *input){

switch(action){


    case Insert_up:
        set_location(buffer, GLOBAL.row -1, GLOBAL.column);
        break;

    case Insert_down:
        set_location(buffer, GLOBAL.row +1, GLOBAL.column);
        break;

    case Insert_left:
        set_location(buffer, GLOBAL.row, GLOBAL.column -1);
        break;

    case Insert_right:
        set_location(buffer, GLOBAL.row, GLOBAL.column +1);
        break;

    case Insert_character:
        if(buffer_insert_char(buffer, GLOBAL.row, GLOBAL.column, input->c) == BUFFER_OK){
            GLOBAL.column++;
        }
        break;

    case Insert_delete:

        if(GLOBAL.column == 0 && GLOBAL.row > 0){
            if(buffer_join_lines(buffer, GLOBAL.row-1) == BUFFER_OK){
                GLOBAL.row--;
                GLOBAL.column = buffer->lines[GLOBAL.row].length;
            }
        }

        else if(GLOBAL.column > 0){
            if(buffer_delete_char(buffer,GLOBAL.row,GLOBAL.column-1) == BUFFER_OK){
                GLOBAL.column--;
            }
        }
        break;

    case Insert_esc:
        GLOBAL.Mode = Normal;
        break;

    case Insert_enter:
        if(buffer_split_line(buffer, GLOBAL.row, GLOBAL.column) == BUFFER_OK){
        GLOBAL.row++;
        GLOBAL.column = 0;
        }
        break;

    default: return;
}
}







/*
useful in display.c :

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
        buffer_insert_char(buffer, GLOBAL.row, GLOBAL.column, input->c);

        GLOBAL.column++;

        line = buffer_get_line(buffer, GLOBAL.row);

        move_cursor(GLOBAL.row + 1, 1);
        printf("%s", line->data);
        printf("\033[K");

        move_cursor(GLOBAL.row + 1, GLOBAL.column + 1);

        break;

    case Insert_delete:

        if(GLOBAL.column == 0){


        }

        else if(GLOBAL.column > 0){
        GLOBAL.column--;
        buffer_delete_char(buffer,GLOBAL.row,GLOBAL.column-1);
        line = buffer_get_line(buffer, GLOBAL.row);
        printf("%s",(line->data) + (GLOBAL.column)); printf(" ");
        travel_cursor(buffer, GLOBAL.row, GLOBAL.column); 
        }

        break;
*/