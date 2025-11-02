#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "string.h"
#include "timer.h"
#include "memory.h"
#include "ports.h"

#define MAX_COMMAND_LEN 256

static char command_buffer[MAX_COMMAND_LEN];
static uint8_t command_pos = 0;

// Command history
#define HISTORY_SIZE 10
static char command_history[HISTORY_SIZE][MAX_COMMAND_LEN];
static uint8_t history_pos = 0;
static uint8_t history_count = 0;

// Print prompt
static void print_prompt(void) {
    vga_write_color("ProOS", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color(" > ", VGA_COLOR_WHITE, VGA_COLOR_BLACK);
}

// Add command to history
static void add_to_history(const char* cmd) {
    if (strlen(cmd) == 0) return;

    strcpy(command_history[history_pos], cmd);
    history_pos = (history_pos + 1) % HISTORY_SIZE;
    if (history_count < HISTORY_SIZE) {
        history_count++;
    }
}

// Command: help
static void cmd_help(void) {
    vga_write_color("\n=== ProOS Command Reference ===\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write("help     - Display this help message\n");
    vga_write("clear    - Clear the screen\n");
    vga_write("info     - Display system information\n");
    vga_write("time     - Show system uptime\n");
    vga_write("mem      - Display memory information\n");
    vga_write("echo     - Echo text to screen\n");
    vga_write("color    - Test color output\n");
    vga_write("reboot   - Reboot the system\n");
    vga_write("about    - About ProOS\n");
    vga_write("\n");
}

// Command: clear
static void cmd_clear(void) {
    vga_clear();
}

// Command: info
static void cmd_info(void) {
    vga_write("\n");
    vga_write_color("=== System Information ===\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write("OS Name: ProOS x86\n");
    vga_write("Version: 1.0.0\n");
    vga_write("Architecture: x86 (32-bit Protected Mode)\n");
    vga_write("Features:\n");
    vga_write("  - Multi-stage bootloader\n");
    vga_write("  - Protected mode with GDT\n");
    vga_write("  - Interrupt handling (IDT)\n");
    vga_write("  - Hardware drivers (Timer, Keyboard, VGA)\n");
    vga_write("  - Memory management with paging\n");
    vga_write("  - Advanced shell with multiple commands\n");
    vga_write("\n");
}

// Command: time
static void cmd_time(void) {
    uint32_t ticks = timer_get_ticks();
    uint32_t seconds = ticks / 100; // 100Hz timer
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;

    vga_write("\nSystem Uptime: ");
    vga_put_dec(hours % 24);
    vga_write("h ");
    vga_put_dec(minutes % 60);
    vga_write("m ");
    vga_put_dec(seconds % 60);
    vga_write("s (");
    vga_put_dec(ticks);
    vga_write(" ticks)\n\n");
}

// Command: mem
static void cmd_mem(void) {
    vga_write("\n");
    vga_write_color("=== Memory Information ===\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write("Heap Start: 0x00100000 (1 MB)\n");
    vga_write("Heap Size:  4 MB\n");
    vga_write("Paging:     Enabled (Identity mapped)\n");
    vga_write("\n");
}

// Command: echo
static void cmd_echo(const char* args) {
    vga_write("\n");
    vga_write(args);
    vga_write("\n\n");
}

// Command: color
static void cmd_color(void) {
    vga_write("\n");
    vga_write_color("=== Color Test ===\n", VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_write_color("Red text\n", VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    vga_write_color("Green text\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write_color("Blue text\n", VGA_COLOR_LIGHT_BLUE, VGA_COLOR_BLACK);
    vga_write_color("Yellow text\n", VGA_COLOR_LIGHT_BROWN, VGA_COLOR_BLACK);
    vga_write_color("Cyan text\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("Magenta text\n", VGA_COLOR_LIGHT_MAGENTA, VGA_COLOR_BLACK);
    vga_write("\n");
}

// Command: reboot
static void cmd_reboot(void) {
    vga_write("\nRebooting system...\n");
    // Wait a moment
    timer_wait(100);

    // Use keyboard controller to reboot
    uint8_t temp;
    __asm__ volatile ("cli");
    do {
        temp = inb(0x64);
        if (temp & 0x01) {
            inb(0x60);
        }
    } while (temp & 0x02);

    outb(0x64, 0xFE);
    __asm__ volatile ("hlt");
}

// Command: about
static void cmd_about(void) {
    vga_write("\n");
    vga_write_color("╔════════════════════════════════════════╗\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║                                        ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║            ProOS x86 v1.0              ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║                                        ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║     Professional Operating System      ║\n", VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_write_color("║                                        ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║  Built from scratch in x86 Assembly    ║\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write_color("║  and C for educational purposes        ║\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write_color("║                                        ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("╚════════════════════════════════════════╝\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write("\n");
}

// Process command
static void process_command(void) {
    command_buffer[command_pos] = '\0';

    if (command_pos == 0) {
        return;
    }

    // Add to history
    add_to_history(command_buffer);

    // Parse command and arguments
    char* cmd = command_buffer;
    char* args = NULL;

    // Find first space
    for (int i = 0; i < command_pos; i++) {
        if (command_buffer[i] == ' ') {
            command_buffer[i] = '\0';
            args = &command_buffer[i + 1];
            break;
        }
    }

    // Execute command
    if (strcmp(cmd, "help") == 0) {
        cmd_help();
    } else if (strcmp(cmd, "clear") == 0) {
        cmd_clear();
    } else if (strcmp(cmd, "info") == 0) {
        cmd_info();
    } else if (strcmp(cmd, "time") == 0) {
        cmd_time();
    } else if (strcmp(cmd, "mem") == 0) {
        cmd_mem();
    } else if (strcmp(cmd, "echo") == 0) {
        cmd_echo(args ? args : "");
    } else if (strcmp(cmd, "color") == 0) {
        cmd_color();
    } else if (strcmp(cmd, "reboot") == 0) {
        cmd_reboot();
    } else if (strcmp(cmd, "about") == 0) {
        cmd_about();
    } else {
        vga_write("\n");
        vga_write_color("Unknown command: ", VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
        vga_write(cmd);
        vga_write("\nType 'help' for available commands.\n\n");
    }
}

// Initialize shell
void shell_init(void) {
    memset(command_buffer, 0, MAX_COMMAND_LEN);
    command_pos = 0;

    // Clear history
    for (int i = 0; i < HISTORY_SIZE; i++) {
        memset(command_history[i], 0, MAX_COMMAND_LEN);
    }
    history_pos = 0;
    history_count = 0;
}

// Run shell
void shell_run(void) {
    // Display welcome message
    vga_clear();
    vga_write_color("╔═══════════════════════════════════════════════════════════════════════════╗\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║                                                                           ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║                        Welcome to ProOS x86 v1.0!                         ║\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write_color("║                                                                           ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("║                    Professional 32-bit Operating System                   ║\n", VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_write_color("║                                                                           ║\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("╚═══════════════════════════════════════════════════════════════════════════╝\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write("\n");
    vga_write_color("Type 'help' for available commands.\n\n", VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

    print_prompt();

    // Main shell loop
    while (1) {
        if (keyboard_has_key()) {
            char c = keyboard_getchar();

            if (c == '\n') {
                vga_newline();
                process_command();

                // Reset command buffer
                memset(command_buffer, 0, MAX_COMMAND_LEN);
                command_pos = 0;

                print_prompt();
            } else if (c == '\b') {
                if (command_pos > 0) {
                    command_pos--;
                    command_buffer[command_pos] = '\0';
                    vga_putchar('\b');
                }
            } else if (command_pos < MAX_COMMAND_LEN - 1) {
                command_buffer[command_pos++] = c;
                vga_putchar(c);
            }
        }
    }
}
