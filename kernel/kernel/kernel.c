/* Kernel main entry point and initialization */

#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/kb_keys.h>
#include <kernel/vfs.h>
#include <kernel/ata_pio.h>
#include <string.h>
#include <kernel/kdelog.h>

// Main kernel entry point
void kernel_main() {
    dlg_log("kernel_main entry\n");
    terminal_clear();
    dlg_log("terminal cleared\n");

    uint16_t buf[256]; // one sector
    ata_read_sectors(ATA_PRIMARY_BASE, 0, 0, 1, buf);

    uint8_t *bytes = (uint8_t *)buf;
    if (bytes[510] == 0x55 && bytes[511] == 0xAA) {
        printf("MBR signature found: 0x%02X%02X\n", bytes[511], bytes[510]);
    } else {
        printf("MBR signature not found: 0x%02X%02X\n", bytes[511], bytes[510]);
    }

    printf("\n\nIt is done\n");
    dlg_log("kernel_main completed\n");

    while (1) {} // never return
}