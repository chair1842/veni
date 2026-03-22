#ifndef ATA_PIO_H
#define ATA_PIO_H

#include <kernel/io.h>
#include <stdint.h>

#define ATA_PRIMARY_BASE    0x1F0
#define ATA_PRIMARY_CTRL    0x3F6
#define ATA_SECONDARY_BASE  0x170
#define ATA_SECONDARY_CTRL  0x376

// Offsets from base
#define ATA_REG_DATA        0x00  // 16-bit
#define ATA_REG_ERROR       0x01  // read
#define ATA_REG_FEATURES    0x01  // write
#define ATA_REG_SECCOUNT    0x02
#define ATA_REG_LBA_LO      0x03
#define ATA_REG_LBA_MID     0x04
#define ATA_REG_LBA_HI      0x05
#define ATA_REG_DRIVE       0x06
#define ATA_REG_STATUS      0x07  // read
#define ATA_REG_COMMAND     0x07  // write

// Status bits
#define ATA_SR_BSY  0x80  // busy
#define ATA_SR_DRDY 0x40  // drive ready
#define ATA_SR_DRQ  0x08  // data request
#define ATA_SR_ERR  0x01  // error

// Commands
#define ATA_CMD_READ_PIO        0x20
#define ATA_CMD_IDENTIFY        0xEC
#define ATA_CMD_IDENTIFY_PACKET 0xA1
#define ATA_CMD_PACKET          0xA0

// Detect if a drive is present at the given base and slave (0 for master, 1 for slave).
// Returns 0=ATA, 1=ATAPI, -1=nothing
int ata_detect(uint16_t base, int slave);
// Read 'count' 512-byte sectors from LBA into buf
int ata_read_sectors(uint16_t base, int slave, uint32_t lba, uint8_t count, uint16_t *buf);

#endif