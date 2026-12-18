#include <stdio.h>
#include "vim_io.h"

typedef struct{
    int c;
    int pending;

}Input;
typedef enum  {
    Normal,
    Insert,
    Command
}MODE;
MODE Mode = Normal;

typedef enum{        // Actions, returned to Normal/Insert/Command .c so they can excute the command
    Action_None,
    Normal_esc,
    Normal_h,  // also arrow keys will move the cursor like hjkl
    Normal_j,
    Normal_k,
    Normal_l,
    Normal_x,
    Normal_dd,
    Normal_i,
    Normal_a,
    Normal_o,
    Normal_O,
    Normal_u,
    Normal_ctrl_R,
    Normal_command_prompt,
    Insert_character,
    Insert_esc,
    Insert_up,      // vim allows moving the cursor in Insert mode using arrow keys
    Insert_down,
    Insert_left,
    Insert_right,
    Insert_enter,
    Insert_delete,
    Command_filler  //filler action, does nothing

}Action;

int process_key(Input *input);  // instead of read_key, returns the readed character for while loop
Action interpret(Input *input);  //runs one of the following functions based on Mode
Action Normal_action(Input *input);
Action Command_action(Input *input);
Action Insert_action(Input *input); 







int process_key(Input *input){
    input->c = read_key();
    input->pending;  //not implemented yet
    return input->c;
}

Action interpret(Input *input){   
    if(Mode == Normal) return Normal_action(input);
    else if(Mode == Command) return Command_action(input);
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

