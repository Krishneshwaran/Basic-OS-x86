#ifndef IDT_H
#define IDT_H

#include "types.h"

// IDT entry structure
struct idt_entry {
    uint16_t base_low;    // Lower 16 bits of handler address
    uint16_t selector;    // Kernel segment selector
    uint8_t  zero;        // Always 0
    uint8_t  flags;       // Type and attributes
    uint16_t base_high;   // Upper 16 bits of handler address
} __attribute__((packed));

// IDT pointer structure
struct idt_ptr {
    uint16_t limit;       // Size of IDT - 1
    uint32_t base;        // Base address of IDT
} __attribute__((packed));

// IDT constants
#define IDT_ENTRIES 256

// IDT flags
#define IDT_FLAG_PRESENT    0x80
#define IDT_FLAG_RING0      0x00
#define IDT_FLAG_RING3      0x60
#define IDT_FLAG_GATE_32BIT 0x0E

// Functions
void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t handler, uint16_t selector, uint8_t flags);
void irq_register_handler(uint8_t irq, void (*handler)(void));
void isr_handler(uint32_t int_no, uint32_t err_code);
void irq_handler(uint32_t int_no);

#endif
