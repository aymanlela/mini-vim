#ifndef Input_H
#define Input_H

typedef enum  {
    Normal,
    Insert,
    Command
}MODE;

typedef struct {
    int first_visible_row;
    int first_visible_column;
} DisplayState;

typedef enum {
    REDRAW_NONE,
    REDRAW_LINE,
    REDRAW_FROM_LINE,
    REDRAW_ALL
} RedrawType;

typedef struct{
    // location in buffer, 0-index
    int row;    
    int column;

    MODE Mode;
    char prompt[100];
    int pending;

    DisplayState display;
    RedrawType redrawtype;

    char message[100];
    int modified;

    int quit_request;
    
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
    Normal_I,
    Normal_A,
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
    Command_w,
    Command_q,
    Command_wq,
    Command_qnot,
    Command_Invalid  //filler action, does nothing

}Action;

Action interpret(int c);  //runs one of the following functions based on Mode
Action Normal_action(int c);
Action Command_action(int c);
Action Insert_action(int c); 


//don't know if this supposed to be in Input.h
//Action Perform_action(GLOBALSTATE *GLOBAL, int c);
//RedrawType excute(Action action, MODE Mode, Buffer *buffer, int c);

#endif 



