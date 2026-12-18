#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"

GLOBALSTATE GLOBAL={0,0,Normal};
int process_key(Input *input){
    input->c = read_key();
    input->pending;  //not implemented yet
    return input->c;
}

Action interpret(Input *input){   
    if(GLOBAL.Mode == Normal) return Normal_action(input);
    else if(GLOBAL.Mode == Command) return Command_action(input);
    else return Insert_action(input);
}

Action Normal_action(Input *input){
    switch(input->c){
        case VIM_KEY_ESC: return Normal_esc; break;
        case 'j': return Normal_j; break;
        case 'h': return Normal_h; break;
        case 'k': return Normal_k; break;
        case 'l': return Normal_l; break;
        case VIM_KEY_DOWN: return Normal_j; break;
        case VIM_KEY_LEFT: return Normal_h; break;
        case VIM_KEY_UP: return Normal_k; break;
        case VIM_KEY_RIGHT: return Normal_l; break;
        case 'x': return Normal_x; break;
        case 'i': return Normal_i; break;
        case 'a': return Normal_a; break;
        case 'o': return Normal_o; break;
        case 'O': return Normal_O; break;
        case 'u': return Normal_u; break;
        case VIM_KEY_CTRL_R: return Normal_ctrl_R; break;
        case ':': return Normal_command_prompt; break;

        case 'd':
            /* check if the previus digit was also 'd'
            if yes: return Normal_dd;
            if no: return Normal_no_command;  
            */
            break;
        default: return Action_None;
    }
}

Action Command_action(Input *input){ 
    static char prompt[100];
    static int index = 0;
    if((input->c >= 32 && input->c <= 126) && index < 99){
        prompt[index] = input->c;
        index++;
    }  
    //  incase of backspace, delete and display after deleting a character
    //probably better to move this entire function into command.c
    if(input->c == VIM_KEY_ENTER){
        prompt[index] = '\0';
        // compare the string (from 0 to index) to known commands and switch case
        index = 0;
    }  
    return Action_None;
}

Action Insert_action(Input *input){
    switch(input->c){
        case VIM_KEY_ESC: return Insert_esc; break;
        case VIM_KEY_UP : return Insert_up; break;
        case VIM_KEY_DOWN : return Insert_down; break;
        case VIM_KEY_LEFT : return Insert_left; break;
        case VIM_KEY_RIGHT : return Insert_right; break;
        case VIM_KEY_BACKSPACE: return Insert_delete; break;
        case VIM_KEY_ENTER: return Insert_enter; break;
        default:
            if(input->c >= 32 && input->c <= 126) return Insert_character;
            return Action_None;  
    }
}

void travel_cursor(Buffer *buffer,int row, int col){  //zero_index
    if(buffer == NULL) return;

    int p1 = (col >= 0 && row >=0);
    int p2 = ((size_t)row < buffer->line_count);
    int p3 = 0;
    if(p2){
        p3 = ((size_t)col <= ((buffer->lines)[row]).length) ;
    }
    if(p1 && p2 && p3) {
        move_cursor(row +1,col +1);  //one_index
        GLOBAL.row = row;
        GLOBAL. column = col;
    }

}
