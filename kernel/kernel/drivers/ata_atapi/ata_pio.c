/* ATA PIO implementation */
#include <kernel/drivers/ata_atapi/ata_pio.h>
#include "ata_atapi_utils.h"
#include <kernel/kdelog.h>

// Wait until BSY clears
void ata_poll_bsy(uint16_t base) {
    while (inb(base + ATA_REG_STATUS) & ATA_SR_BSY);
}

// Wait until DRQ sets (drive has data ready)
// Returns 0 on success, -1 on error
int ata_poll_drq(uint16_t base) {
    uint8_t status;
    while (1) {
        status = inb(base + ATA_REG_STATUS);
        if (status & ATA_SR_ERR) return -1;
        if (status & ATA_SR_DRQ) return 0;
    }
}

// 400ns delay — read alt status 4 times (each read ~100ns)
void ata_delay(uint16_t ctrl) {
    inb(ctrl); inb(ctrl); inb(ctrl); inb(ctrl);
}

int ata_detect(uint16_t base, int slave) {
    uint16_t ctrl = (base == ATA_PRIMARY_BASE) ? ATA_PRIMARY_CTRL : ATA_SECONDARY_CTRL;

    // Select drive (0xA0 = master, 0xB0 = slave)
    outb(base + ATA_REG_DRIVE, slave ? 0xB0 : 0xA0);
    ata_delay(ctrl); // use ctrl port offset

    // Zero out registers
    outb(base + ATA_REG_SECCOUNT, 0);
    outb(base + ATA_REG_LBA_LO,   0);
    outb(base + ATA_REG_LBA_MID,  0);
    outb(base + ATA_REG_LBA_HI,   0);

    // Send IDENTIFY
    outb(base + ATA_REG_COMMAND, ATA_CMD_IDENTIFY);
    ata_delay(ctrl);

    // No drive present
    if (inb(base + ATA_REG_STATUS) == 0x00) return -1;
    if (inb(base + ATA_REG_STATUS) == 0xFF) return -1;

    ata_poll_bsy(base);

    // Check LBA mid/hi
    uint8_t mid = inb(base + ATA_REG_LBA_MID);
    uint8_t hi  = inb(base + ATA_REG_LBA_HI);

    if (mid == 0x14 && hi == 0xEB) {
        // ATAPI — send IDENTIFY PACKET DEVICE instead
        outb(base + ATA_REG_COMMAND, ATA_CMD_IDENTIFY_PACKET);
        ata_poll_bsy(base);
        return 1; // ATAPI
    }

    return 0; // ATA
}

int ata_read_sectors(uint16_t base, int slave, uint32_t lba, uint8_t count, uint16_t *buf) {
    uint16_t ctrl = (base == ATA_PRIMARY_BASE) ? ATA_PRIMARY_CTRL : ATA_SECONDARY_CTRL;

    ata_poll_bsy(base);

    // Select drive + top 4 bits of LBA, enable LBA mode (bit 6)
    outb(base + ATA_REG_DRIVE, (slave ? 0xF0 : 0xE0) | ((lba >> 24) & 0x0F));

    outb(base + ATA_REG_SECCOUNT, count);
    outb(base + ATA_REG_LBA_LO,  (uint8_t)(lba));
    outb(base + ATA_REG_LBA_MID, (uint8_t)(lba >> 8));
    outb(base + ATA_REG_LBA_HI,  (uint8_t)(lba >> 16));
    outb(base + ATA_REG_COMMAND,  ATA_CMD_READ_PIO);

    for (int s = 0; s < count; s++) {
        ata_delay(ctrl);
        if (ata_poll_drq(base) < 0) return -1;

        // Read 256 words = 512 bytes
        for (int i = 0; i < 256; i++) {
            buf[s * 256 + i] = inw(base + ATA_REG_DATA);
        }
    }

    return 0;
}