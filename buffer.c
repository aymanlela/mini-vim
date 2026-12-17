#include "buffer.h"
#include <stdlib.h>
#include <stdint.h>

BufferResult buffer_init(Buffer *buffer)
{
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    buffer->lines = NULL;
    buffer->line_count = 0;
    buffer->capacity = 0;

    buffer->lines = malloc(sizeof(Line));

    if (buffer->lines == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines[0].data = malloc(sizeof(char));

    if (buffer->lines[0].data == NULL) {
        free(buffer->lines);
        buffer->lines = NULL;

        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines[0].data[0] = '\0';
    buffer->lines[0].length = 0;
    buffer->lines[0].capacity = 1;

    buffer->line_count = 1;
    buffer->capacity = 1;

    return BUFFER_OK;
}


void buffer_free(Buffer *buffer)
{
    if (buffer == NULL) {
        return;
    }

    for (size_t i = 0; i < buffer->line_count; i++) {
        free(buffer->lines[i].data);
    }

    free(buffer->lines);

    buffer->lines = NULL;
    buffer->line_count = 0;
    buffer->capacity = 0;
}
BufferResult buffer_reserve(
    Buffer *buffer,
    size_t required_capacity
){
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }
    if (required_capacity <= buffer->capacity) {
        return BUFFER_OK;}
    size_t new_capacity = buffer->capacity;
    while (new_capacity < required_capacity) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required_capacity;
            break;
        }
        new_capacity *= 2;
    }
    if (new_capacity > SIZE_MAX / sizeof(Line)) {
    return BUFFER_OUT_OF_RANGE;
    }   
    Line *new_lines = realloc(
        buffer->lines,
        new_capacity * sizeof(Line)
    );
    if (new_lines == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    buffer->lines = new_lines;
    buffer->capacity = new_capacity;
    return BUFFER_OK;   
}

 BufferResult line_reserve(
    Line *line,
    size_t required_capacity
)
{
    if (line == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    if (required_capacity <= line->capacity) {
        return BUFFER_OK;
    }

    size_t new_capacity = line->capacity;

    if (new_capacity == 0) {
        new_capacity = 1;
    }

    while (new_capacity < required_capacity) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required_capacity;
            break;
        }

        new_capacity *= 2;
    }

    char *new_data = realloc(
        line->data,
        new_capacity
    );

    if (new_data == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    line->data = new_data;
    line->capacity = new_capacity;

    return BUFFER_OK;
}
Line *buffer_get_line(
    Buffer *buffer,
    size_t index
){
    if (buffer==NULL) return NULL; 
    if(index >= buffer->line_count) return NULL;

}
BufferResult buffer_insert_char(
    Buffer *buffer,
    size_t line_index,
    size_t column,
    char ch
)
{
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    if (ch == '\0' || ch == '\n') {
        return BUFFER_INVALID_ARGUMENT;
    }

    Line *line = buffer_get_line(buffer, line_index);

    if (line == NULL) {
        return BUFFER_OUT_OF_RANGE;
    }

    if (column > line->length) {
        return BUFFER_OUT_OF_RANGE;
    }

    if (line->length > SIZE_MAX - 2) {
        return BUFFER_OUT_OF_RANGE;
    }

    size_t required_capacity = line->length + 2;

    BufferResult result = line_reserve(
        line,
        required_capacity
    );

    if (result != BUFFER_OK) {
        return result;
    }

    memmove(
        &line->data[column + 1],
        &line->data[column],
        line->length - column + 1
        //  زودنا واحد علشان "\0"
    );

    line->data[column] = ch;

    line->length++;

    return BUFFER_OK;
}
BufferResult buffer_delete_char(
    Buffer *buffer,
    size_t line_index,
    size_t column
)
{
    if (buffer == NULL) {
        return BUFFER_INVALID_ARGUMENT;}
    Line *line =buffer_get_line(buffer,line_index);
    if (line==NULL){
        return BUFFER_OUT_OF_RANGE;
    }
    if (column >= line->length) {
        return BUFFER_OUT_OF_RANGE;
    }
    memmove(
        &line->data[column],
        &line->data[column + 1],
        line->length - column    
    );
    line->length--; 
    // علشان نقصنا حرف 

    return BUFFER_OK;
}
BufferResult buffer_get_char(
    Buffer *buffer,
    size_t line_index,
    size_t column,
    char *out_char
//     
//  علشان ممكن ميرجعش حرف اصلا فساعتها هيخزن حاجه تانيه فبنخلي الحرف في متغير منفصل ونعمل عليه تشيك من ناتج الداله نفسه
// // 
){
    if (buffer == NULL || out_char == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    Line *line = buffer_get_line(buffer, line_index);

    if (line == NULL) {
        return BUFFER_OUT_OF_RANGE;
    }

    if (column >= line->length) {
        return BUFFER_OUT_OF_RANGE;
    }
*out_char=line->data[column]; 
}
BufferResult buffer_insert_line(
    Buffer *buffer,
    size_t index,
    const char *text
)
// حطيت نص تيكيست علشان لما اجي قدام افصل سطر من النص احط نص السطر اللي على اليمين في السطر الجديد فا ابعت محتواه مع الداله
{
    if (buffer == NULL || text == NULL) {
        return BUFFER_INVALID_ARGUMENT;
    }

    if (index > buffer->line_count) {
        return BUFFER_OUT_OF_RANGE;
    }

    if (buffer->line_count == SIZE_MAX) {
        return BUFFER_OUT_OF_RANGE;
    }

    size_t text_length = strlen(text);

    if (text_length == SIZE_MAX) {
        return BUFFER_OUT_OF_RANGE;
    }

    size_t required_capacity = text_length + 1;

    char *new_data = malloc(required_capacity);
    // علشان لو الحجز نفسه فشل مكونش غيرت الترتيب ولا لعبت في حاجه 
    if (new_data == NULL) {
        return BUFFER_OUT_OF_MEMORY;
    }

    memcpy(new_data, text, required_capacity);
// لأننا بننسخ النص إلى مساحة ذاكرة جديدة منفصلة
// "memmove"اما لما كنا ننحرك الاسطر مثلا او حروف احنا بنحرك الى اماكن فيها ترابط بين بعض مش اماكن منفصله علشان كده استخدمنا 
    BufferResult result = buffer_reserve(
        buffer,
        buffer->line_count + 1  
        //  "+1" علشان \0
    );

    if (result != BUFFER_OK) {
        free(new_data);
        // لازم نحرر الاماكن اللي خزناها فيها مؤقت لو حجز الاسطر فشل 
        return result;
    }

    memmove(
        &buffer->lines[index + 1],
        &buffer->lines[index],
        (buffer->line_count - index) * sizeof(Line)
    );

    buffer->lines[index].data = new_data;
    buffer->lines[index].length = text_length;
    buffer->lines[index].capacity = required_capacity;

    buffer->line_count++;

    return BUFFER_OK;
}
