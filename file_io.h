
#ifndef FILE_IO_H
#define FILE_IO_H

#include "buffer.h"

typedef enum {
    FILE_OK,
    FILE_NOT_FOUND,
      //ده لما نشغل البرنامج وحطينا اسم مبف مش موجود فمهتمين بالنوع ده علشان من خلال ال الايدتور هنعمل ملف بالاسم ده ونخزن فيه اللي اتكتب 
    FILE_INVALID_ARGUMENT,  //لو حطت بوينر مثلا غلط 
    FILE_OPEN_ERROR,
    FILE_READ_ERROR,
    FILE_WRITE_ERROR,
    FILE_CLOSE_ERROR,
    FILE_OUT_OF_MEMORY, 
    // فشلت"malloc لو المساحه زادت اوي او 
    FILE_BUFFER_ERROR,
    // لو حصلت مشكله بسبب البافر نفسه 
    FILE_UNSUPPORTED_CONTENT
} FileResult;
FileResult file_load(
    Buffer *buffer,
    const char *filename
);
FileResult file_save(
    const Buffer *buffer,  
    // علشان اقرء بس معدلش اي حاجه 
    const char *filename
);
#endif


