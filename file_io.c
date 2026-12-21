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
        int error_code = errno;

        if (error_code == ENOENT) {
            return FILE_NOT_FOUND;
        }

        return FILE_OPEN_ERROR;
    }

    FileResult status = FILE_OK;

    size_t line_index = 0;
    size_t column = 0;

    bool last_was_newline = false;
    bool pending_cr = false;

    int ch;
    BufferResult buffer_result;

    /* Step 3: Read file */
    while ((ch = fgetc(file)) != EOF) {

        if (ch == '\0') {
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

        /* Insert normal character */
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

    /* Step 4: Check read error */
    if (status == FILE_OK && ferror(file)) {
        status = FILE_READ_ERROR;
    }

    /* Step 5: Handle pending CR at EOF */
    if (status == FILE_OK && pending_cr) {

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

    /* Step 6: Handle trailing newline */
    if (status == FILE_OK && last_was_newline) {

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

