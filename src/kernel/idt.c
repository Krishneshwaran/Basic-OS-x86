#include "idt.h"
#include "string.h"
#include "vga.h"
#include "ports.h"

// IDT table
static struct idt_entry idt[IDT_ENTRIES];
static struct idt_ptr idtp;

// Exception messages
static const char* exception_messages[] = {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Into Detected Overflow",
    "Out of Bounds",
    "Invalid Opcode",
    "No Coprocessor",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Bad TSS",
    "Segment Not Present",
    "Stack Fault",
    "General Protection Fault",
    "Page Fault",
    "Unknown Interrupt",
    "Coprocessor Fault",
    "Alignment Check",
    "Machine Check",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved"
};

// Set an IDT gate
void idt_set_gate(uint8_t num, uint32_t handler, uint16_t selector, uint8_t flags) {
    idt[num].base_low = handler & 0xFFFF;
    idt[num].base_high = (handler >> 16) & 0xFFFF;
    idt[num].selector = selector;
    idt[num].zero = 0;
    idt[num].flags = flags | IDT_FLAG_PRESENT;
}

// Exception handler (defined in idt_asm.asm)
extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

// IRQ handlers (defined in idt_asm.asm)
extern void irq0(void);
extern void irq1(void);
extern void irq2(void);
extern void irq3(void);
extern void irq4(void);
extern void irq5(void);
extern void irq6(void);
extern void irq7(void);
extern void irq8(void);
extern void irq9(void);
extern void irq10(void);
extern void irq11(void);
extern void irq12(void);
extern void irq13(void);
extern void irq14(void);
extern void irq15(void);

// Remap PIC
static void pic_remap(void) {
    // Save masks
    uint8_t a1 = inb(0x21);
    uint8_t a2 = inb(0xA1);

    // Start initialization
    outb(0x20, 0x11);
    outb(0xA0, 0x11);

    // Set vector offsets
    outb(0x21, 0x20); // Master PIC: IRQ 0-7 -> INT 32-39
    outb(0xA1, 0x28); // Slave PIC: IRQ 8-15 -> INT 40-47

    // Tell master about slave
    outb(0x21, 0x04);
    outb(0xA1, 0x02);

    // Set 8086 mode
    outb(0x21, 0x01);
    outb(0xA1, 0x01);

    // Restore masks
    outb(0x21, a1);
    outb(0xA1, a2);
}

// Initialize IDT
void idt_init(void) {
    // Clear IDT
    memset(&idt, 0, sizeof(struct idt_entry) * IDT_ENTRIES);

    // Setup IDT pointer
    idtp.limit = (sizeof(struct idt_entry) * IDT_ENTRIES) - 1;
    idtp.base = (uint32_t)&idt;

    // Remap PIC
    pic_remap();

    // Install exception handlers (ISR 0-31)
    idt_set_gate(0, (uint32_t)isr0, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(1, (uint32_t)isr1, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(2, (uint32_t)isr2, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(3, (uint32_t)isr3, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(4, (uint32_t)isr4, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(5, (uint32_t)isr5, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(6, (uint32_t)isr6, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(7, (uint32_t)isr7, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(8, (uint32_t)isr8, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(9, (uint32_t)isr9, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(10, (uint32_t)isr10, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(11, (uint32_t)isr11, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(12, (uint32_t)isr12, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(13, (uint32_t)isr13, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(14, (uint32_t)isr14, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(15, (uint32_t)isr15, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(16, (uint32_t)isr16, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(17, (uint32_t)isr17, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(18, (uint32_t)isr18, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(19, (uint32_t)isr19, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(20, (uint32_t)isr20, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(21, (uint32_t)isr21, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(22, (uint32_t)isr22, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(23, (uint32_t)isr23, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(24, (uint32_t)isr24, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(25, (uint32_t)isr25, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(26, (uint32_t)isr26, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(27, (uint32_t)isr27, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(28, (uint32_t)isr28, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(29, (uint32_t)isr29, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(30, (uint32_t)isr30, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(31, (uint32_t)isr31, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);

    // Install IRQ handlers (IRQ 0-15 -> INT 32-47)
    idt_set_gate(32, (uint32_t)irq0, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(33, (uint32_t)irq1, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(34, (uint32_t)irq2, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(35, (uint32_t)irq3, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(36, (uint32_t)irq4, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(37, (uint32_t)irq5, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(38, (uint32_t)irq6, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(39, (uint32_t)irq7, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(40, (uint32_t)irq8, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(41, (uint32_t)irq9, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(42, (uint32_t)irq10, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(43, (uint32_t)irq11, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(44, (uint32_t)irq12, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(45, (uint32_t)irq13, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(46, (uint32_t)irq14, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);
    idt_set_gate(47, (uint32_t)irq15, 0x08, IDT_FLAG_GATE_32BIT | IDT_FLAG_RING0);

    // Load IDT
    __asm__ volatile ("lidt %0" : : "m"(idtp));

    // Enable interrupts
    __asm__ volatile ("sti");
}

// Exception handler called from assembly
void isr_handler(uint32_t int_no, uint32_t err_code) {
    vga_set_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    vga_write("\n\n!!! EXCEPTION !!!\n");
    vga_write("Exception: ");
    if (int_no < 32) {
        vga_write(exception_messages[int_no]);
    } else {
        vga_write("Unknown");
    }
    vga_write("\nError Code: ");
    vga_put_hex(err_code);
    vga_write("\nSystem Halted\n");

    // Halt
    __asm__ volatile ("cli; hlt");
    while (1);
}

// IRQ handler array
static void (*irq_handlers[16])(void) = {0};

// Register IRQ handler
void irq_register_handler(uint8_t irq, void (*handler)(void)) {
    if (irq < 16) {
        irq_handlers[irq] = handler;
    }
}

// IRQ handler called from assembly
void irq_handler(uint32_t int_no) {
    // Send EOI to PICs
    if (int_no >= 40) {
        outb(0xA0, 0x20); // Send EOI to slave PIC
    }
    outb(0x20, 0x20); // Send EOI to master PIC

    // Call registered handler
    uint8_t irq = int_no - 32;
    if (irq < 16 && irq_handlers[irq]) {
        irq_handlers[irq]();
    }
}
