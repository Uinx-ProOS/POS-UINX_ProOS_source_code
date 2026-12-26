#include "drivers/ahci64.h"
#include <string.h>

void ahci64_init_port(ahci_port_t *p, uint64_t total_sectors) {
    if (!p) return;
    p->slot_bitmap = 0;
    p->total_sectors = total_sectors;
}

int ahci64_alloc_slot(ahci_port_t *p) {
    if (!p) return -1;
    for (int i = 0; i < 32; i++) {
        uint32_t bit = 1u << i;
        if (!(p->slot_bitmap & bit)) {
            p->slot_bitmap |= bit;
            return i;
        }
    }
    return -1;
}

void ahci64_free_slot(ahci_port_t *p, int slot) {
    if (!p || slot < 0 || slot >= 32) return;
    p->slot_bitmap &= ~(1u << slot);
}

int ahci64_build_rw_fis(const ahci_port_t *p, ahci_fis_h2d_t *fis, uint64_t lba, uint16_t count, int is_write) {
    if (!p || !fis || count == 0 || lba + count > p->total_sectors) return -1;
    memset(fis, 0, sizeof(*fis));
    fis->fis_type = AHCI_FIS_REG_H2D;
    fis->pmport_c = 0x80u;
    fis->command  = is_write ? AHCI_CMD_WRITE_DMA : AHCI_CMD_READ_DMA;
    fis->device   = 0x40u; /* LBA mode */
    fis->lba0 = (uint8_t)(lba & 0xFFu);
    fis->lba1 = (uint8_t)((lba >> 8) & 0xFFu);
    fis->lba2 = (uint8_t)((lba >> 16) & 0xFFu);
    fis->lba3 = (uint8_t)((lba >> 24) & 0xFFu);
    fis->lba4 = (uint8_t)((lba >> 32) & 0xFFu);
    fis->lba5 = (uint8_t)((lba >> 40) & 0xFFu);
    fis->countl = (uint8_t)(count & 0xFFu);
    fis->counth = (uint8_t)((count >> 8) & 0xFFu);
    return 0;
}
