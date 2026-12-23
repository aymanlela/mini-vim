#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"

GLOBALSTATE GLOBAL={
    .row = 0,
    .column = 0,
    .Mode = Normal,
    .prompt = '\0',
    .pending = '\0',
    .display.first_visible_column = 0,
    .display.first_visible_row = 0,
    .redrawtype = REDRAW_NONE,
    .message = '\0'
};



Action interpret(int c){   
    if(GLOBAL.Mode == Normal) return Normal_action(c);
    else if(GLOBAL.Mode == Command) return Command_action();
    else return Insert_action(c);
}

Action Normal_action(int c){
    if(GLOBAL.pending != '\0'){
        if(GLOBAL.pending == 'd'){
            GLOBAL.pending = '\0';
            if(c == 'd') return Normal_dd;
            else return Action_None;
            }
        //else if(GLOBAL.pending == )   *scan for all two character commands (bonus)

    }
    switch(c){
        case VIM_KEY_ESC: return Normal_esc; break;
        case 'j': return Normal_j;
        case 'h': return Normal_h; 
        case 'k': return Normal_k; 
        case 'l': return Normal_l; 
        case VIM_KEY_DOWN: return Normal_j; 
        case VIM_KEY_LEFT: return Normal_h; 
        case VIM_KEY_UP: return Normal_k; 
        case VIM_KEY_RIGHT: return Normal_l; 
        case 'x': return Normal_x; 
        case 'i': return Normal_i; 
        case 'a': return Normal_a; 
        case 'I': return Normal_I; 
        case 'A': return Normal_A; 
        case 'o': return Normal_o; 
        case 'O': return Normal_O; 
        case 'u': return Normal_u; 
        case 'd': return Action_None;  //dd is computed above 
        case VIM_KEY_CTRL_R: return Normal_ctrl_R; 
        case ':': return Normal_command_prompt; 
        default: return Action_None;
    }
}
//// currently skips first letter, becuase of mainloop flow
Action Command_action(){ 
    for(int i = 0; i < sizeof(GLOBAL.prompt); i++){
        GLOBAL.prompt[i] = '\0';
    }
    if(vim_read_line(GLOBAL.prompt, sizeof(GLOBAL.prompt)) != 0) return Command_Invalid;
    GLOBAL.prompt[strcspn(GLOBAL.prompt, "\r\n")] = '\0'; 
        if(!strcmp(GLOBAL.prompt,"w")) return Command_w;
        else if(!strcmp(GLOBAL.prompt,"q")) return Command_q;
        else if(!strcmp(GLOBAL.prompt,"wq")) return Command_wq;
        else if(!strcmp(GLOBAL.prompt,"q!")) return Command_qnot;
        else return Command_Invalid;
}

Action Insert_action(int c){
    switch(c){
        case VIM_KEY_ESC: return Insert_esc; 
        case VIM_KEY_UP : return Insert_up; 
        case VIM_KEY_DOWN : return Insert_down; 
        case VIM_KEY_LEFT : return Insert_left; 
        case VIM_KEY_RIGHT : return Insert_right; 
        case VIM_KEY_BACKSPACE: return Insert_delete; 
        case VIM_KEY_ENTER: return Insert_enter; 
        default:
            if(c >= 32 && c <= 126) return Insert_character;
            return Action_None;  
    }
}

void set_location(Buffer *buffer,int row, int col){  //zero_index
    if(buffer == NULL) return;

    int p1 = (col >= 0 && row >=0);
    int p2 = ((size_t)row < buffer->line_count);
    int p3 = 0;
    if(p2){
        p3 = ((size_t)col <= ((buffer->lines)[row]).length) ;
    }
    if(p1 && p2 && p3) {
        GLOBAL.row = row;
        GLOBAL.column = col;
    }
}
