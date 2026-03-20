#ifndef _KERNEL_KEYBOARD_H
#define _KERNEL_KEYBOARD_H

#include <stdbool.h>
#include <kernel/kb_keys.h>

// Check if the keyboard is available
bool keyboard_available();
// Get a key packet from the keyboard buffer (blocking)
KeyPacket_t keyboard_getkey(); // blocking
// Get a key packet from the keyboard buffer (non-blocking, returns 0 if no key)
KeyPacket_t keyboard_readkey(); // non-blocking

#endif