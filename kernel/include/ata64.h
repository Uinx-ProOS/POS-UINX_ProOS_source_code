#ifndef _PROEL_ATA64_H
#define _PROEL_ATA64_H
#include <stdint.h>

#define ATA_SECTOR_SIZE 512

int ata64_init(void);
int ata64_present(void);
int ata64_read_sectors(uint32_t lba, uint8_t count, void *buf);
int ata64_write_sectors(uint32_t lba, uint8_t count, const void *buf);

#endif
