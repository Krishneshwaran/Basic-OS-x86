#include "timer.h"
#include "idt.h"
#include "ports.h"

static volatile uint32_t timer_ticks = 0;

// Timer interrupt handler
static void timer_handler(void) {
    timer_ticks++;
}

// Initialize PIT (Programmable Interval Timer)
void timer_init(uint32_t frequency) {
    // Register timer handler
    irq_register_handler(0, timer_handler);

    // Calculate divisor for desired frequency
    uint32_t divisor = 1193180 / frequency;

    // Send command byte
    outb(0x43, 0x36);

    // Send divisor
    uint8_t low = (uint8_t)(divisor & 0xFF);
    uint8_t high = (uint8_t)((divisor >> 8) & 0xFF);

    outb(0x40, low);
    outb(0x40, high);
}

// Get current tick count
uint32_t timer_get_ticks(void) {
    return timer_ticks;
}

// Wait for specified number of ticks
void timer_wait(uint32_t ticks) {
    uint32_t target = timer_ticks + ticks;
    while (timer_ticks < target) {
        __asm__ volatile ("hlt"); // Halt until next interrupt
    }
}
