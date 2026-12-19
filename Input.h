#ifndef Input_H
#define Input_H

#include <stdio.h>
#include "vim_io.h"
#include "buffer.h"

typedef struct{
    int c;
    int pending;
}Input;



typedef enum  {
    Normal,
    Insert,
    Command
}MODE;

typedef struct{
    // location in buffer, 0-index
    int row;    
    int column;
    // location on screen, 1-index
    int screen_row;
    int screen_column;

    MODE Mode;
} GLOBALSTATE;
extern GLOBALSTATE GLOBAL;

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
void set_location(Buffer *buffer,int row, int col);  //the location of the buffer where we update
#endif 