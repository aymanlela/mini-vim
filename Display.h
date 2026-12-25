#ifndef Display_H
#define Display_H

#include "buffer.h"
#include "Input.h"

// fixed terminal window, anything beyond that is ignored (on screen not in buffer)
// the terminal to run the code must have biger size
#define SCREEN_WIDTH  120  //total columns
#define SCREEN_HEIGHT 24  //total rows

#define STATUS_ROW SCREEN_HEIGHT //row 24 for status bar

// even with 80x24 terminal, only 119x23 are for text, to keep safe from wrapping
#define TEXT_ROWS  (SCREEN_HEIGHT - 1)
#define TEXT_WIDTH (SCREEN_WIDTH - 1)

#define STATUS_BAR_WIDTH 120  // even if screen_width is changed, this won't change
extern char Status_Bar[STATUS_BAR_WIDTH +1];  // +1 for null terminator

void display_init(Buffer *buffer, GLOBALSTATE *state, const char *filename);
void display_update(Buffer *buffer, GLOBALSTATE *state, const char *filename);
void display_draw_buffer(Buffer *buffer, GLOBALSTATE *state);
void display_draw_line(Buffer *buffer, GLOBALSTATE *state, int row);
void display_draw_from_line(Buffer *buffer, GLOBALSTATE *state, int row);
void display_position_cursor(GLOBALSTATE *state); // places the curser
int display_is_curser_visible(GLOBALSTATE *state);  // returns 1 if curser is on the visible screen
void display_status_bar(const char *filename);


#endif