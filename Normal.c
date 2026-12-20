#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"

void excute_Normal(Action action, MODE mode, Buffer *buffer, int c){

switch(action){  //vertical clamping missing

    case Normal_h:
        set_location(buffer, GLOBAL.row, GLOBAL.column-1);
        break;

    case Normal_j:
        set_location(buffer, GLOBAL.row+1, GLOBAL.column);
        break;

    case Normal_k:
        set_location(buffer, GLOBAL.row-1, GLOBAL.column);
        break;

    case Normal_l:
        set_location(buffer, GLOBAL.row, GLOBAL.column+1);
        break;

    case Normal_i:
        GLOBAL.Mode = Insert;
        break;

    case Normal_a:
        GLOBAL.Mode = Insert;
        set_location(buffer, GLOBAL.row, GLOBAL.column+1);
        break;

    case Normal_I:
        GLOBAL.Mode = Insert;
        set_location(buffer, GLOBAL.row, 0);
        break;

    case Normal_A:
        GLOBAL.Mode = Insert;
        set_location(buffer, GLOBAL.row, (buffer->lines)[GLOBAL.row].length);
        break;

    case Normal_o:
        if(buffer_insert_line(buffer, GLOBAL.row +1, "") == BUFFER_OK){
        GLOBAL.Mode = Insert;
        set_location(buffer, GLOBAL.row+1, 0);
        }
        break;

    case Normal_O:
        if(buffer_insert_line(buffer, GLOBAL.row , "") == BUFFER_OK){
        GLOBAL.Mode = Insert;
        set_location(buffer, GLOBAL.row, 0);
        }
        break;

    case Normal_x:  //not the best
        buffer_delete_char(buffer, GLOBAL.row, GLOBAL.column); //doesn't update location on purpose
        break;
    
    case Normal_dd:   //needs fix, not like vim
        buffer_delete_line(buffer, GLOBAL.row);
        if(GLOBAL.row == 0) set_location(buffer, 0,0);
        else set_location(buffer, GLOBAL.row-1, 0);
        break;

    case Normal_u:
        // udno
        //break;
    
    case Normal_ctrl_R:
        //redo
        //break;

    case Normal_command_prompt:
        GLOBAL.Mode = Command;
        break;

    //and so on
    default:

}
}


