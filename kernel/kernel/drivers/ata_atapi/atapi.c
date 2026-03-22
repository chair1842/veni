#include "ata_atapi_utils.h"
#include <kernel/io.h>
#include <kernel/drivers/ata_atapi/atapi.h>

// read a 2048-byte sector from an ATAPI drive using PIO mode
int atapi_read_sector(uint16_t base, uint32_t lba, uint8_t *buf) {
    uint16_t ctrl = (base == ATA_PRIMARY_BASE) ? ATA_PRIMARY_CTRL : ATA_SECONDARY_CTRL;

    // Build the 12-byte SCSI READ(10) packet
    uint8_t packet[12] = {
        0x28,                   // READ(10) command
        0x00,                   // flags
        (lba >> 24) & 0xFF,     // LBA MSB
        (lba >> 16) & 0xFF,
        (lba >>  8) & 0xFF,
        (lba >>  0) & 0xFF,     // LBA LSB
        0x00,                   // reserved
        0x00,                   // transfer length MSB
        0x01,                   // transfer length LSB (1 sector)
        0x00, 0x00, 0x00        // padding
    };

    // Select drive
    outb(base + ATA_REG_DRIVE, 0xA0);
    ata_delay(ctrl);

    // Tell drive we want PIO mode and sector size 2048
    outb(base + ATA_REG_FEATURES, 0x00);           // PIO mode
    outb(base + ATA_REG_LBA_MID,  0x00);           // byte count low
    outb(base + ATA_REG_LBA_HI,   0x08);           // byte count high (0x0800 = 2048)

    // Send PACKET command
    outb(base + ATA_REG_COMMAND, ATA_CMD_PACKET);
    ata_delay(ctrl);

    // Wait for DRQ — drive wants the packet
    if (ata_poll_drq(base) < 0) return -1;

    // Send the 12-byte packet as 6 words
    for (int i = 0; i < 6; i++) {
        outw(base + ATA_REG_DATA, ((uint16_t)packet[i*2+1] << 8) | packet[i*2]);
    }

    ata_delay(ctrl);

    // Wait for DRQ — drive has data ready
    if (ata_poll_drq(base) < 0) return -1;

    // Read 2048 bytes = 1024 words
    uint16_t *buf16 = (uint16_t *)buf;
    for (int i = 0; i < 1024; i++) {
        buf16[i] = inw(base + ATA_REG_DATA);
    }

    return 0;
}