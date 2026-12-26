#ifndef PROOS_DRV_AHCI64_H
#define PROOS_DRV_AHCI64_H

#include <stdint.h>

#define AHCI_FIS_REG_H2D   0x27u
#define AHCI_CMD_READ_DMA  0x25u
#define AHCI_CMD_WRITE_DMA 0x35u

typedef struct __attribute__((packed)) {
    uint8_t  fis_type;
    uint8_t  pmport_c;
    uint8_t  command;
    uint8_t  featurel;
    uint8_t  lba0, lba1, lba2, device;
    uint8_t  lba3, lba4, lba5, featureh;
    uint8_t  countl, counth, icc, control;
    uint8_t  reserved[4];
} ahci_fis_h2d_t;

typedef struct {
    uint32_t slot_bitmap;
    uint64_t total_sectors;
} ahci_port_t;

void ahci64_init_port(ahci_port_t *p, uint64_t total_sectors);
int  ahci64_alloc_slot(ahci_port_t *p);
void ahci64_free_slot(ahci_port_t *p, int slot);
int  ahci64_build_rw_fis(const ahci_port_t *p, ahci_fis_h2d_t *fis, uint64_t lba, uint16_t count, int is_write);

#endif
