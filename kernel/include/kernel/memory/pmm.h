#ifndef _KERNEL_PMM_H
#define _KERNEL_PMM_H

#include <stddef.h>
#include <stdint.h>

// Size of a page (4KB)
#define PAGE_SIZE 4096

// Initialize the physical memory manager with the given memory range
void pmm_init(uint32_t start, uint32_t size);
// Allocate a single page of physical memory. Returns NULL if out of memory.
void* pmm_alloc_page();
// Free a previously allocated page of physical memory.
void pmm_free_page(void* page);
// Get total number of free pages
size_t pmm_get_free_pages();

#endif
