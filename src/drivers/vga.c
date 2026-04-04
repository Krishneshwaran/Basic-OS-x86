#include "vga.h"
#include "ports.h"
#include "string.h"

// VGA buffer
static uint16_t* vga_buffer = (uint16_t*)0xB8000;
static uint8_t vga_row = 0;
static uint8_t vga_col = 0;
static uint8_t vga_color = 0x0F; // White on black

// Helper to create VGA entry
static inline uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

// Helper to create color byte
static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) {
    return fg | (bg << 4);
}

// Initialize VGA
void vga_init(void) {
    vga_row = 0;
    vga_col = 0;
    vga_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    vga_clear();
    vga_enable_cursor();
}

// Clear screen
void vga_clear(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
    }
    vga_row = 0;
    vga_col = 0;
    vga_update_cursor();
}

// Set color
void vga_set_color(enum vga_color fg, enum vga_color bg) {
    vga_color = vga_entry_color(fg, bg);
}

// Scroll screen up
static void vga_scroll(void) {
    // Move all lines up
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            size_t src = (y + 1) * VGA_WIDTH + x;
            size_t dst = y * VGA_WIDTH + x;
            vga_buffer[dst] = vga_buffer[src];
        }
    }

    // Clear last line
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
        vga_buffer[index] = vga_entry(' ', vga_color);
    }

    vga_row = VGA_HEIGHT - 1;
}

// New line
void vga_newline(void) {
    vga_col = 0;
    if (++vga_row == VGA_HEIGHT) {
        vga_scroll();
    }
    vga_update_cursor();
}

// Put character
void vga_putchar(char c) {
    if (c == '\n') {
        vga_newline();
        return;
    }

    if (c == '\r') {
        vga_col = 0;
        vga_update_cursor();
        return;
    }

    if (c == '\t') {
        vga_col = (vga_col + 4) & ~(4 - 1);
        if (vga_col >= VGA_WIDTH) {
            vga_newline();
        }
        vga_update_cursor();
        return;
    }

    if (c == '\b') {
        if (vga_col > 0) {
            vga_col--;
            const size_t index = vga_row * VGA_WIDTH + vga_col;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
        vga_update_cursor();
        return;
    }

    const size_t index = vga_row * VGA_WIDTH + vga_col;
    vga_buffer[index] = vga_entry(c, vga_color);

    if (++vga_col == VGA_WIDTH) {
        vga_newline();
    } else {
        vga_update_cursor();
    }
}

// Write string
void vga_write(const char* str) {
    size_t len = strlen(str);
    for (size_t i = 0; i < len; i++) {
        vga_putchar(str[i]);
    }
}

// Write string with color
void vga_write_color(const char* str, enum vga_color fg, enum vga_color bg) {
    uint8_t old_color = vga_color;
    vga_set_color(fg, bg);
    vga_write(str);
    vga_color = old_color;
}

// Print hexadecimal number
void vga_put_hex(uint32_t n) {
    const char hex_chars[] = "0123456789ABCDEF";
    vga_write("0x");

    bool started = false;
    for (int i = 28; i >= 0; i -= 4) {
        uint8_t digit = (n >> i) & 0xF;
        if (digit != 0 || started || i == 0) {
            vga_putchar(hex_chars[digit]);
            started = true;
        }
    }
}

// Print decimal number
void vga_put_dec(uint32_t n) {
    if (n == 0) {
        vga_putchar('0');
        return;
    }

    char buffer[12]; // Max 10 digits + sign + null
    int i = 0;

    while (n > 0) {
        buffer[i++] = '0' + (n % 10);
        n /= 10;
    }

    // Print in reverse
    while (i > 0) {
        vga_putchar(buffer[--i]);
    }
}

// Enable cursor
void vga_enable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 0);  // Cursor start line

    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15); // Cursor end line
}

// Update cursor position
void vga_update_cursor(void) {
    uint16_t pos = vga_row * VGA_WIDTH + vga_col;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}
