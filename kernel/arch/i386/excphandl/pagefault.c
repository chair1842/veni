#include "excphandl.h"
#include <kernel/tty.h>
#include "../vga.h"
#include <kernel/io.h>
#include <stdbool.h>
#include <kernel/kpanic.h>
#include <stdio.h>

// handle page fault exception
void page_fault_handler(uint32_t error_code) {
	uintptr_t fault_addr;
	asm volatile ("mov %%cr2, %0" : "=r"(fault_addr));

	terminal_clear();
	terminal_fsetcolor(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);

	bool present = error_code & 0x1;
	bool write   = error_code & 0x2;
	bool user    = error_code & 0x4;
	bool fetch   = error_code & 0x10;

	printf("\n=== PAGE FAULT ===\n");
	printf("Address: %p\n", fault_addr);
	printf("Present: %d\n", present);
	printf("Write:   %d\n", write);
	printf("User:    %d\n", user);
	printf("Fetch:   %d\n", fetch);
	printf("Error:   %p\n", error_code);

	for (;;) {
		asm volatile ("hlt");
	}
}