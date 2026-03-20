#include <kernel/ata_atapi/ata_pio.h>
#include <kernel/kdelog.h>

// Wait until BSY clears
static void ata_poll_bsy(uint16_t base) {
    while (inb(base + ATA_REG_STATUS) & ATA_SR_BSY);
}

// Wait until DRQ sets (drive has data ready)
// Returns 0 on success, -1 on error
static int ata_poll_drq(uint16_t base) {
    uint8_t status;
    while (1) {
        status = inb(base + ATA_REG_STATUS);
        if (status & ATA_SR_ERR) return -1;
        if (status & ATA_SR_DRQ) return 0;
    }
}

// 400ns delay — read alt status 4 times (each read ~100ns)
static void ata_delay(uint16_t ctrl) {
    inb(ctrl); inb(ctrl); inb(ctrl); inb(ctrl);
}