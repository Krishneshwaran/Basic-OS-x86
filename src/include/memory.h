#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

// Memory management functions
void memory_init(void);
void* kmalloc(size_t size);
void kfree(void* ptr);

// Paging functions
void paging_init(void);

#endif
