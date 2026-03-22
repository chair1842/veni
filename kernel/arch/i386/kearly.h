#include <stdint.h>
#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/memory/pmm.h>
#include <kernel/memory/vmm.h>
#include <kernel/memory/heap.h>
#include <kernel/serial.h>
#include "interrupts/idt.h"
#include "interrupts/pic.h"
#include "drivers/pit/pit.h"
#include <kernel/filesystem/vfs.h>
#include <kernel/filesystem/ramfs.h>
#include <kernel/filesystem/vfs.h>
#include <kernel/filesystem/dvcfs.h>
#include "drivers/keyboard/keyboard.h"
#include <stdlib.h>
#include <string.h>
#include <kernel/kdelog.h>

extern uint32_t kernel_end;

void kearly();