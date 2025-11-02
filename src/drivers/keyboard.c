#include "keyboard.h"
#include "idt.h"
#include "ports.h"

// Keyboard scancode to ASCII mapping (US layout)
static const char scancode_to_ascii[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

// Shifted characters
static const char scancode_to_ascii_shift[] = {
    0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0, ' '
};

// Keyboard state
static volatile char key_buffer[256];
static volatile uint8_t key_read_pos = 0;
static volatile uint8_t key_write_pos = 0;
static bool shift_pressed = false;
static bool ctrl_pressed = false;
static bool alt_pressed = false;

// Check if key available
bool keyboard_has_key(void) {
    return key_read_pos != key_write_pos;
}

// Keyboard interrupt handler
static void keyboard_handler(void) {
    uint8_t scancode = inb(0x60);

    // Handle shift keys
    if (scancode == 0x2A || scancode == 0x36) { // Left or right shift pressed
        shift_pressed = true;
        return;
    }
    if (scancode == 0xAA || scancode == 0xB6) { // Left or right shift released
        shift_pressed = false;
        return;
    }

    // Handle ctrl key
    if (scancode == 0x1D) { // Ctrl pressed
        ctrl_pressed = true;
        return;
    }
    if (scancode == 0x9D) { // Ctrl released
        ctrl_pressed = false;
        return;
    }

    // Handle alt key
    if (scancode == 0x38) { // Alt pressed
        alt_pressed = true;
        return;
    }
    if (scancode == 0xB8) { // Alt released
        alt_pressed = false;
        return;
    }

    // Ignore key releases
    if (scancode & 0x80) {
        return;
    }

    // Convert scancode to ASCII
    char ascii = 0;
    if (scancode < sizeof(scancode_to_ascii)) {
        if (shift_pressed) {
            ascii = scancode_to_ascii_shift[scancode];
        } else {
            ascii = scancode_to_ascii[scancode];
        }
    }

    // Add to buffer if valid
    if (ascii != 0) {
        key_buffer[key_write_pos] = ascii;
        key_write_pos = (key_write_pos + 1) % 256;
    }
}

// Initialize keyboard
void keyboard_init(void) {
    // Register keyboard handler on IRQ1
    irq_register_handler(1, keyboard_handler);
}

// Get character from keyboard (non-blocking)
char keyboard_getchar(void) {
    if (!keyboard_has_key()) {
        return 0;
    }

    char c = key_buffer[key_read_pos];
    key_read_pos = (key_read_pos + 1) % 256;
    return c;
}

// Wait for key press (blocking)
void keyboard_wait_key(void) {
    while (!keyboard_has_key()) {
        __asm__ volatile ("hlt");
    }
}
