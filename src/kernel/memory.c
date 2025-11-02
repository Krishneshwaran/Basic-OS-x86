#include "memory.h"
#include "string.h"
#include "vga.h"

// Simple memory allocator
// For a pro OS, we use a basic bump allocator
// Starting at 1MB (0x100000) to avoid low memory

#define HEAP_START 0x100000
#define HEAP_SIZE  0x400000  // 4MB heap

static uint32_t heap_current = HEAP_START;
static uint32_t heap_end = HEAP_START + HEAP_SIZE;

// Memory block header
struct mem_block {
    uint32_t size;
    bool used;
    struct mem_block* next;
};

static struct mem_block* free_list = NULL;

// Initialize memory manager
void memory_init(void) {
    // Initialize first free block
    free_list = (struct mem_block*)HEAP_START;
    free_list->size = HEAP_SIZE - sizeof(struct mem_block);
    free_list->used = false;
    free_list->next = NULL;

    heap_current = HEAP_START + sizeof(struct mem_block);

    vga_write_color("[Memory] Initialized: ", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_put_dec(HEAP_SIZE / 1024);
    vga_write(" KB heap\n");
}

// Allocate memory
void* kmalloc(size_t size) {
    if (size == 0) {
        return NULL;
    }

    // Align to 4 bytes
    size = (size + 3) & ~3;

    // Find free block using first-fit algorithm
    struct mem_block* current = free_list;
    struct mem_block* prev = NULL;

    while (current != NULL) {
        if (!current->used && current->size >= size) {
            // Found suitable block
            current->used = true;

            // Split block if large enough
            if (current->size > size + sizeof(struct mem_block) + 16) {
                struct mem_block* new_block = (struct mem_block*)((uint32_t)current + sizeof(struct mem_block) + size);
                new_block->size = current->size - size - sizeof(struct mem_block);
                new_block->used = false;
                new_block->next = current->next;

                current->size = size;
                current->next = new_block;
            }

            return (void*)((uint32_t)current + sizeof(struct mem_block));
        }

        prev = current;
        current = current->next;
    }

    // No suitable block found, allocate from heap
    if (heap_current + size + sizeof(struct mem_block) > heap_end) {
        vga_write_color("[Memory] Out of memory!\n", VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
        return NULL;
    }

    struct mem_block* block = (struct mem_block*)heap_current;
    block->size = size;
    block->used = true;
    block->next = NULL;

    // Add to free list
    if (prev != NULL) {
        prev->next = block;
    }

    heap_current += sizeof(struct mem_block) + size;

    return (void*)((uint32_t)block + sizeof(struct mem_block));
}

// Free memory
void kfree(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    // Get block header
    struct mem_block* block = (struct mem_block*)((uint32_t)ptr - sizeof(struct mem_block));
    block->used = false;

    // Coalesce adjacent free blocks
    struct mem_block* current = free_list;
    while (current != NULL && current->next != NULL) {
        if (!current->used && !current->next->used) {
            // Merge with next block
            current->size += sizeof(struct mem_block) + current->next->size;
            current->next = current->next->next;
        }
        current = current->next;
    }
}

// Simple paging initialization (identity mapping)
void paging_init(void) {
    // For this pro OS, we'll use identity paging
    // Map first 4MB of memory
    uint32_t* page_directory = (uint32_t*)0x9C000;
    uint32_t* page_table = (uint32_t*)0x9D000;

    // Clear page directory
    for (int i = 0; i < 1024; i++) {
        page_directory[i] = 0x00000002; // Not present, writable
    }

    // Identity map first 4MB
    for (int i = 0; i < 1024; i++) {
        page_table[i] = (i * 0x1000) | 3; // Present, writable
    }

    // Set first entry of page directory
    page_directory[0] = ((uint32_t)page_table) | 3;

    // Load page directory
    __asm__ volatile ("mov %0, %%cr3" : : "r"(page_directory));

    // Enable paging
    uint32_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000;
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0));

    vga_write_color("[Paging] Enabled (4MB identity mapped)\n", VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
}
