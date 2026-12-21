#include "file_io.h"
#include <stdio.h>
#include <errno.h>
#include <stdbool.h>

/* Convert Buffer errors into File errors */
static FileResult file_map_buffer_error(BufferResult result)
{
    if (result == BUFFER_OUT_OF_MEMORY) {
        return FILE_OUT_OF_MEMORY;
    }

    return FILE_BUFFER_ERROR;
}

FileResult file_load(
    Buffer *buffer,
    const char *filename
) {
    /* Step 1: Validate arguments */
    if (buffer == NULL || filename == NULL) {
        return FILE_INVALID_ARGUMENT;
    }

    /* Step 2: Open file */
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        // مش كل نل معناها ان الملف مش موجود ممكن يكون موجود بس حصل مشكله في الفتح او مش موجود اصلا فعلشان كده نستخدم رقم الايرور
        int error_code = errno;

        if (error_code == ENOENT) {
            // ده رقم الايررور بتاع عدم وجود الملف يعني نكمل البرنامج بس لما يعمل سيف نعمل ملف بالاسم اللي المستخدم كتبه ونحط فيه اللي كتبه 
            return FILE_NOT_FOUND;
        }

        return FILE_OPEN_ERROR;
    }

    FileResult status = FILE_OK;

    size_t line_index = 0;
    size_t column = 0;

    bool last_was_newline = false;
    // علشان احنا اول لو اخر حاجه كانت هي اضافة سطر جديد وبعدها مكنش في اصلا حرف فنمسح اخر سطر لانه كه فاضي 
    bool pending_cr = false;
    /*
    في الملفات اخر كل سطر بيكون 
    \r\n 
    \r فانا عامل متغير لو لقى 
    \n يتغير يبقى ترو ولو الحرف اللي بعده كان 
      ده يعني ينعمل سطر جديد لاننا في اخر السطر 
     \n طب لو ملقاش 
     هيحط \r ;pvt uh]d 
    */
    int ch;
    BufferResult buffer_result;

    /* Step 3: Read file */
    while ((ch = fgetc(file)) != EOF) {

        if (ch == '\0') {
            // دي فزلكه مني 
            status = FILE_UNSUPPORTED_CONTENT;
            break;
        }

        /* Handle pending CR */
        if (pending_cr) {
            if (ch == '\n') {

                buffer_result = buffer_insert_line(
                    buffer,
                    buffer->line_count,
                    ""
                );

                if (buffer_result != BUFFER_OK) {
                    status = file_map_buffer_error(buffer_result);
                    break;
                }

                line_index++;
                column = 0;
                last_was_newline = true;
                pending_cr = false;

                continue;
            }

            buffer_result = buffer_insert_char(
                buffer,
                line_index,
                column,
                '\r'
            );

            if (buffer_result != BUFFER_OK) {
                status = file_map_buffer_error(buffer_result);
                break;
            }

            column++;
            last_was_newline = false;
            pending_cr = false;
        }

        /* Handle CR */
        if (ch == '\r') {
            pending_cr = true;
            continue;
        }

        /* Handle LF */
        if (ch == '\n') {

            buffer_result = buffer_insert_line(
                buffer,
                buffer->line_count,
                ""
            );

            if (buffer_result != BUFFER_OK) {
                status = file_map_buffer_error(buffer_result);
                break;
            }

            line_index++;
            column = 0;
            last_was_newline = true;

            continue;
        }

        /* 
        ده يعني علشان لو اخيرا لاقيت حرف ولا حاجه 
        البروجيكت كله ايرور 
        
        */
        buffer_result = buffer_insert_char(
            buffer,
            line_index,
            column,
            (char)ch
        );

        if (buffer_result != BUFFER_OK) {
            status = file_map_buffer_error(buffer_result);
            break;
        }

        column++;
        last_was_newline = false;
    }

    if (status == FILE_OK && ferror(file)) {

        status = FILE_READ_ERROR;
    }

    if (status == FILE_OK && pending_cr) {
        /*
       '\r' لو اخر حرف كان 
      '\n نضيفه يعني علشان ملقناش بعده اخوه بتاع السطر الجديد 
        */
        buffer_result = buffer_insert_char(
            buffer,
            line_index,
            column,
            '\r'
        );

        if (buffer_result != BUFFER_OK) {
            status = file_map_buffer_error(buffer_result);
        }
        else {
            last_was_newline = false;
        }
    }


    if (status == FILE_OK && last_was_newline) {
        /*
        لو اخر عمليه حصلت كانت سطر جديد ومجاش بعده حرف معنى كده انه عمل سطر جديد فاضي فنمسحه
        */
        buffer_result = buffer_delete_line(
            buffer,
            buffer->line_count - 1
        );

        if (buffer_result != BUFFER_OK) {
            status = file_map_buffer_error(buffer_result);
        }
    }

    /* Step 7: Close file */
    if (fclose(file) != 0 && status == FILE_OK) {
        status = FILE_CLOSE_ERROR;
    }

    return status;
}


FileResult file_save(const Buffer *buffer, const char *filename)
{
    if (buffer == NULL || filename == NULL || filename[0] == '\0' ||
        buffer->lines == NULL || buffer->line_count == 0) {
        return FILE_INVALID_ARGUMENT;
    }

    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        return FILE_OPEN_ERROR;
    }

    FileResult result = FILE_OK;

    for (size_t i = 0; i < buffer->line_count; i++) {
        const Line *line = &buffer->lines[i];

        if (fwrite(line->data, 1, line->length, file) != line->length) {
            result = FILE_WRITE_ERROR;
            break;
        }
            if (fputc('\n', file) == EOF) {
                result = FILE_WRITE_ERROR;
                break;
            }
        
    }

    if (fclose(file) != 0 && result == FILE_OK) {
        result = FILE_CLOSE_ERROR;
    }

    return result;
}


