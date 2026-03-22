#ifndef ATA_ATAPI_ATAPI_H
#define ATA_ATAPI_ATAPI_H

#include <stdint.h>
#include <kernel/drivers/ata_atapi/ata_pio.h>

// Read a 2048-byte sector from an ATAPI drive
int atapi_read_sector(uint16_t base, uint32_t lba, uint8_t *buf);

#endif