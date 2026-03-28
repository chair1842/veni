#ifndef ATA_ATAPI_UTILS_H
#define ATA_ATAPI_UTILS_H

#include <stdint.h>

// Wait until BSY clears
void ata_poll_bsy(uint16_t base);
// Wait until DRQ sets (drive has data ready)
// Returns 0 on success, -1 on error
int ata_poll_drq(uint16_t base);
// 400ns delay. Read alt status 4 times (each read ~100ns)
void ata_delay(uint16_t ctrl);

#endif