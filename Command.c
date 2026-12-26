#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "Input.h"
#include "buffer.h"
#include "Command.h"
#include "file_io.h"


void excute_Command(Action action, Buffer *buffer, const char *filename){
    GLOBAL.Mode = Normal;

switch(action){
    case Command_w:
    {
        FileResult result = file_save(buffer, filename);
        switch(result){
            case FILE_OK:
                strcpy(GLOBAL.message, "saved successfully");
                GLOBAL.modified = 0;
                break;
            
            case FILE_OPEN_ERROR:
                strcpy(GLOBAL.message, "Error: Can't open the file"); 
                break;

            case FILE_WRITE_ERROR:
                strcpy(GLOBAL.message, "Error: Can't write file");  
                break;

            case FILE_CLOSE_ERROR:
                strcpy(GLOBAL.message, "Error: Can't close file");
                break;

            case FILE_OUT_OF_MEMORY:
                strcpy(GLOBAL.message, "Error: Out of memory"); 
                break;

            case FILE_INVALID_ARGUMENT:
                strcpy(GLOBAL.message, "Error: Invalid file argument");
                break;

            case FILE_BUFFER_ERROR:
                strcpy(GLOBAL.message, "Error: Buffer operation failed");
                break;

            default:
                strcpy(GLOBAL.message, "Unknown error occurred");
        }
        break;
    }

    case Command_q:
        
        if(GLOBAL.modified){
            strcpy(GLOBAL.message, "Error: Unsaved changes");
            break;
        }
        GLOBAL.quit_request = 1;
        break;


    case Command_qnot:
        GLOBAL.quit_request = 1;
        break;


    case Command_wq:
    {
        FileResult result = file_save(buffer, filename);
        switch(result){
            case FILE_OK:
                GLOBAL.quit_request = 1;
                break;
            
            case FILE_OPEN_ERROR:
                strcpy(GLOBAL.message, "Error: Can't open the file for writing"); 
                break;

            case FILE_WRITE_ERROR:
                strcpy(GLOBAL.message, "Error");  //still don't know what to do here
                break;

            case FILE_CLOSE_ERROR:
                strcpy(GLOBAL.message, "Error: File didn't close successfully");
                break;

            case FILE_OUT_OF_MEMORY:
                strcpy(GLOBAL.message, "Error: File out of memory"); //same here
                break;

            case FILE_INVALID_ARGUMENT:
                strcpy(GLOBAL.message, "Error: Invalid file argument");
                break;
                
            case FILE_BUFFER_ERROR:
                strcpy(GLOBAL.message, "Error: Buffer operation failed");
                break;

            default:
                strcpy(GLOBAL.message, "Unknown error occurred");
        }
        break;
    }

    case Command_Invalid:
        strcpy(GLOBAL.message, "Error: Invalid Command");
        move_cursor(24 + 1, 1);
        printf("\033[J");
        fflush(stdout);
        break;

    default:
        strcpy(GLOBAL.message, "Error: Unknown Command");
        move_cursor(24 + 1, 1);
        printf("\033[J");
        fflush(stdout);
        return;
}
}
