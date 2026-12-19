#include <stdio.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"
// just a view on how the file would look, file management / .c.h is still going

void excute_Normal(Action action, MODE mode, Buffer *buffer, Input *input){

switch(action){

    case Normal_h:

        break;
    case Normal_j:

        break;
    case Normal_k:

        break;
    case Normal_l:

        break;

    case Normal_i:
        GLOBAL.Mode = Insert;
        break;

    case Normal_command_prompt:

        break;

    //and so on
    default:











}
}


