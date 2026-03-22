/* Kernel main entry point and initialization */

#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/kb_keys.h>
#include <kernel/filesystem/vfs.h>
#include <kernel/drivers/ata_atapi/ata_pio.h>
#include <string.h>
#include <kernel/kdelog.h>

// Main kernel entry point
void kernel_main() {
    dlg_log("kernel_main entry\n");
    terminal_clear();
    dlg_log("terminal cleared\n");

    int type = ata_detect(ATA_SECONDARY_BASE, 0);
    if (type == -1) {
        printf("No ATA device found\n");
    } else {
        printf("ATA device type: %d\n", type); // 0=ATA, 1=ATAPI

        uint16_t buf[256];
        if (ata_read_sectors(ATA_SECONDARY_BASE, 0, 0, 1, buf) < 0) {
            printf("ATA read error\n");
            while (1) {}
        }

        uint8_t *bytes = (uint8_t *)buf;
        if (bytes[510] == 0x55 && bytes[511] == 0xAA) {
            printf("MBR signature found\n");
        } else {
            printf("MBR signature not found\n");
        }
    }

    printf("It is done\n");
    while (1) {}
}