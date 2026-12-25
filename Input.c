#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "Input.h"


GLOBALSTATE GLOBAL = {
    .row = 0,
    .column = 0,
    .Mode = Normal,
    .prompt = {0},
    .pending = '\0',
    .display.first_visible_column = 0,
    .display.first_visible_row = 0,
    .redrawtype = REDRAW_NONE,
    .message = {0},
    .modified = 0,
    .quit_request = 0
};



Action interpret(int c){
    
    switch(GLOBAL.Mode){

        case Normal:
            return Normal_action(c);
        case Insert:
            return Insert_action(c);
        case Command:
            return Command_action(c); 
        default:
            return Action_None;
    }
}

Action Normal_action(int c){
    if (GLOBAL.pending != '\0') {
        if (GLOBAL.pending == 'd' && c == 'd') {
            GLOBAL.pending = '\0';
            return Normal_dd;
        }
        if (GLOBAL.pending == 'g' && c == 'g') {
            GLOBAL.pending = '\0';
            return Normal_gg;
        }

        // The two-key command was incomplete.
        GLOBAL.pending = '\0';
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
        case '0': return Normal_0;
        case '$': return Normal_$;
        case 'G': return Normal_G;
        case 'w': return Normal_w;
        case 'b': return Normal_b;
        case 'W': return Normal_W;
        case 'B': return Normal_B;
        case 'd': return Action_None;  //dd is computed above
        case 'g': return Action_None;  //gg is computed above 
        case VIM_KEY_CTRL_R: return Normal_ctrl_R; 
        case ':': return Normal_command_prompt; 
        default: return Action_None;
    }
}
//// currently skips first letter, becuase of mainloop flow
Action Command_action(int c){
    (void)c;
    move_cursor(24, 1);
    printf("\033[2K:");

    memset(GLOBAL.prompt, 0, sizeof(GLOBAL.prompt));

    if (vim_read_line(GLOBAL.prompt, sizeof(GLOBAL.prompt)) != 0)
        return Command_Invalid;

    if (strcmp(GLOBAL.prompt, "w") == 0) return Command_w;
    if (strcmp(GLOBAL.prompt, "q") == 0) return Command_q;
    if (strcmp(GLOBAL.prompt, "wq") == 0) return Command_wq;
    if (strcmp(GLOBAL.prompt, "q!") == 0) return Command_qnot;

    return Command_Invalid;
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

