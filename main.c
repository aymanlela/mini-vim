#include <stdio.h>
#include "vim_io.h"
#include "buffer.h"
#include "Input.h"
#include "Insert.h"
#include "Normal.h"


int main(){
    clear_screen();
    Buffer the_buffer;
    buffer_init(&the_buffer);

    Input input;
    while((process_key(&input)) != 'q'){
        Action current_action = interpret(&input);
        if(GLOBAL.Mode == Insert) excute_Insert(current_action, GLOBAL.Mode, &the_buffer, &input);
        else if(GLOBAL.Mode == Normal) excute_Normal(current_action, GLOBAL.Mode, &the_buffer, &input);
        else if(GLOBAL.Mode == Command){};// excute_Command(current_action, GLOBAL.Mode, &the_buffer, &input);

    }
}
