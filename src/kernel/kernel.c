#include "types.h"
#include "vga.h"
#include "idt.h"
#include "timer.h"
#include "keyboard.h"
#include "memory.h"
#include "shell.h"

// Main kernel entry point (called from kernel_entry.asm)
void kernel_main(void) {
    // Initialize VGA driver
    vga_init();
    vga_clear();

    // Show boot messages
    vga_write_color("ProOS Kernel v1.0\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_write_color("==================\n\n", VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);

    vga_write("[Kernel] Initializing...\n");

    // Initialize IDT
    vga_write("[IDT] Setting up interrupt handlers...\n");
    idt_init();
    vga_write_color("[IDT] Initialized successfully\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);

    // Initialize timer (100Hz)
    vga_write("[Timer] Initializing PIT at 100Hz...\n");
    timer_init(100);
    vga_write_color("[Timer] Initialized successfully\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);

    // Initialize keyboard
    vga_write("[Keyboard] Initializing PS/2 keyboard...\n");
    keyboard_init();
    vga_write_color("[Keyboard] Initialized successfully\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);

    // Initialize memory manager
    vga_write("[Memory] Initializing heap...\n");
    memory_init();

    // Initialize paging
    vga_write("[Paging] Setting up page tables...\n");
    paging_init();

    // Test memory allocation
    vga_write("[Memory] Testing allocation... ");
    void* test_ptr = kmalloc(1024);
    if (test_ptr != NULL) {
        vga_write_color("OK\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
        kfree(test_ptr);
    } else {
        vga_write_color("FAILED\n", VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    }

    vga_write("\n");
    vga_write_color("[Kernel] All systems initialized!\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_write("[Kernel] Starting shell...\n\n");

    // Wait a moment to show messages
    timer_wait(100);

    // Initialize and run shell
    shell_init();
    shell_run();

    // Should never reach here
    vga_write_color("\n[Kernel] Shell exited unexpectedly!\n", VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    while (1) {
        __asm__ volatile ("hlt");
    }
}
