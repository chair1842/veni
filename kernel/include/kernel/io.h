#ifndef _KERNEL_IO_H
#define _KERNEL_IO_H

#include <stdint.h>

// Read a byte from an I/O port
uint8_t inb(uint16_t port);

// Read a word (2 bytes) from an I/O port
uint16_t inw(uint16_t port);

// Read a long (4 bytes) from an I/O port
uint32_t inl(uint16_t port);

// Write a byte to an I/O port
void outb(uint16_t port, uint8_t value);

// Write a word (2 bytes) to an I/O port
void outw(uint16_t port, uint16_t value);


// Write a long (4 bytes) to an I/O port
void outl(uint16_t port, uint32_t value);

// A small imprecise delay
void io_wait();

#endif
