/* Terminal output functions for VGA */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <kernel/tty.h>
#include <kernel/serial.h>

#include "vga.h"

static const size_t VGA_WIDTH = 80;
static const size_t VGA_HEIGHT = 25;
static uint16_t* const VGA_MEMORY = (uint16_t*) 0xB8000;

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static uint16_t* terminal_buffer;

static inline void terminal_clamp_cursor(void) {
	if (terminal_row >= VGA_HEIGHT)
		terminal_row = VGA_HEIGHT - 1;
	if (terminal_column >= VGA_WIDTH)
		terminal_column = VGA_WIDTH - 1;
}

// Initialize the terminal
void terminal_initialize() {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	terminal_buffer = VGA_MEMORY;
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t color) {
	terminal_color = color;
}

void terminal_putentryat(unsigned char c, uint8_t color, size_t x, size_t y) {
	if (x >= VGA_WIDTH || y >= VGA_HEIGHT) {
		return;
	}
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}

void terminal_scroll() {
	terminal_clamp_cursor();
	// Move each line up by one
	for (size_t y = 1; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t from_index = y * VGA_WIDTH + x;
			const size_t to_index = (y - 1) * VGA_WIDTH + x;
			terminal_buffer[to_index] = terminal_buffer[from_index];
		}
	}
	// Clear the last line
	for (size_t x = 0; x < VGA_WIDTH; x++) {
		const size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
		terminal_buffer[index] = vga_entry(' ', terminal_color);
	}
	// Move cursor to the last line
	terminal_row = VGA_HEIGHT - 1;
	terminal_column = 0;
	terminal_clamp_cursor();
}

void terminal_putchar(char c) {
	terminal_clamp_cursor();
	unsigned char uc = c;
	if (c == '\n') {
		terminal_column = 0;
		if (++terminal_row == VGA_HEIGHT)
			terminal_scroll();
	} else {
		terminal_putentryat(uc, terminal_color, terminal_column, terminal_row);
		if (++terminal_column == VGA_WIDTH) {
			terminal_column = 0;
			if (++terminal_row == VGA_HEIGHT)
				terminal_scroll();
		}
	}
	terminal_setcursorpos(terminal_row, terminal_column);
}

void terminal_tab(size_t spaces) {
	for (size_t i = 0; i < spaces; i++) {
		terminal_putchar(' ');
	}
}

void terminal_backspace() {
	if (terminal_row == 0 && terminal_column == 0) {
		return;
	}
	if (terminal_column == 0) {
		if (terminal_row > 0) {
			terminal_row--;
			terminal_column = VGA_WIDTH - 1;
		}
	} else {
		terminal_column--;
	}
	terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
	terminal_setcursorpos(terminal_row, terminal_column);
}

void terminal_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
	terminal_write(data, strlen(data));
}

void terminal_fsetcolor(uint8_t fg, uint8_t bg) {
	terminal_color = vga_entry_color(fg, bg);
}

void terminal_clear() {
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
	terminal_row = 0;
	terminal_column = 0;
	terminal_setcursorpos(terminal_row, terminal_column);
}

void terminal_setcursorpos(size_t row, size_t column) {
	terminal_clamp_cursor();
	uint16_t pos = row * VGA_WIDTH + column;

	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t) (pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));
}