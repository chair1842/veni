#include "kearly.h"

static vfs_filesystem_t ramfs_fs;
static vfs_filesystem_t dvcfs_fs;

static vfs_file_ops_t kbd_ops = {
    .read = kbd_read,
    .write = kbd_write,
    .close = kbd_close
};

static vfs_file_ops_t timer_ops = {
    .read = timer_read,
    .write = timer_write,
    .close = timer_close
};

void kearly() {
    terminal_initialize();
    dlg_log("Kernel early initialization started.\n");
    serial_init();
    dlg_log("Serial port initialized.\n");

    // Initialize PIC
    pic_remap(0x20, 0x28);
    dlg_log("PIC remapped.\n");
    pic_disable();
    dlg_log("PIC disabled.\n");

    // Initialize IDT
    idt_init();
    dlg_log("IDT initialized.\n");

    pit_init(100); // Set PIT to 100Hz
    dlg_log("PIT initialized to 100Hz.\n");

    // Unmask IRQs
    //irq_clear_mask(0); // PIT
    //printf("PIT IRQ unmasked.\n");
    irq_clear_mask(1); // Keyboard
    dlg_log("Keyboard IRQ unmasked.\n");
    dlg_log("IRQs unmasked.\n");
    
    // Initialize physical memory manager
    // Start after kernel end, use first 64MB for now
    pmm_init((uint32_t)&kernel_end, 64 * 1024 * 1024);
    dlg_log("Physical Memory Manager initialized.\n");
    
    // Initialize virtual memory manager
    vmm_init();
    dlg_log("Virtual Memory Manager initialized.\n");
    
    // Initialize kernel heap
    kheap_init();
    dlg_log("Heap initialized.\n");

    vfs_init();
    dlg_log("Virtual Filesystem initialized.\n");

    ramfs_init();

    ramfs_fs = (vfs_filesystem_t){
        .name = "ramfs",
        .ops = {
            .create = ramfs_create,
            .open = ramfs_open,
            .read = ramfs_read,
            .write = ramfs_write,
            .close = ramfs_close,
            .unlink = ramfs_unlink,
            .mkdir = ramfs_mkdir,
            .rmdir = ramfs_rmdir,
            .stat = ramfs_stat
        },
        .data = NULL
    };

    vfs_mount(&ramfs_fs, "/");
    dlg_log("RAMFS mounted as root filesystem.\n");

    dvcfs_init();

    dvcfs_fs = (vfs_filesystem_t){
        .name = "dvcfs",
        .ops = {
            .create = dvcfs_create,
            .open = dvcfs_open,
            .read = dvcfs_read,
            .write = dvcfs_write,
            .close = dvcfs_close,
            .unlink = dvcfs_unlink,
            .mkdir = dvcfs_mkdir,
            .rmdir = dvcfs_rmdir,
            .stat = dvcfs_stat
        },
        .data = NULL
    };

    vfs_mount(&dvcfs_fs, "/veni/dvcf");
    dlg_log("DVCFS mounted at /veni/dvcf.\n");

    dvcfs_regdvc("kbd", &kbd_ops, NULL);
    dlg_log("Keyboard device registered in DVCFS.\n");

    dvcfs_regdvc("timer", &timer_ops, NULL);
    dlg_log("Timer device registered in DVCFS.\n");

    keyboard_flush(); // Clear any buffered keys

    // Create device nodes
    vfs_node_t *dev_root = vfs_resolve("/veni/dvcf");
    if (dev_root) {
        dvcfs_create_nodes(dev_root);
    }

    io_wait();

    __asm__ volatile ("sti"); // Enable interrupts
    dlg_log("Interrupts enabled.\n");

    dlg_log("Kernel early initialization complete.\n");
    return;
}