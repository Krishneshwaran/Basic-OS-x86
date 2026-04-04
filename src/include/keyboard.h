#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

// Keyboard special keys
#define KEY_BACKSPACE 0x08
#define KEY_TAB       0x09
#define KEY_ENTER     0x0A
#define KEY_ESC       0x1B
#define KEY_DELETE    0x7F

// Keyboard functions
void keyboard_init(void);
char keyboard_getchar(void);
void keyboard_wait_key(void);
bool keyboard_has_key(void);

#endif
