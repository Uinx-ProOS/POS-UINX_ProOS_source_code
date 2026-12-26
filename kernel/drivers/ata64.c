/*
 * ata64.c - ATA PIO LBA28 Block Driver for Proel 64-bit
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../include/io64.h"
#include "../include/ata64.h"

#define ATA_IO_BASE     0x1F0
#define ATA_REG_DATA    (ATA_IO_BASE + 0)
#define ATA_REG_ERR     (ATA_IO_BASE + 1)
#define ATA_REG_SECCNT  (ATA_IO_BASE + 2)
#define ATA_REG_LBA0    (ATA_IO_BASE + 3)
#define ATA_REG_LBA1    (ATA_IO_BASE + 4)
#define ATA_REG_LBA2    (ATA_IO_BASE + 5)
#define ATA_REG_HDDEV   (ATA_IO_BASE + 6)
#define ATA_REG_STATUS  (ATA_IO_BASE + 7)
#define ATA_REG_CMD     (ATA_IO_BASE + 7)

#define ATA_SR_BSY      0x80
#define ATA_SR_DRQ      0x08
#define ATA_SR_ERR      0x01

#define ATA_CMD_READ    0x20
#define ATA_CMD_WRITE   0x30
#define ATA_CMD_IDENT   0xEC
#define ATA_CMD_FLUSH   0xE7

static int g_ata_present = 0;

static int ata_wait_not_bsy(uint32_t timeout) {
    while (timeout--) {
        uint8_t st = inb(ATA_REG_STATUS);
        if (st == 0xFF) return -1;
        if (!(st & ATA_SR_BSY)) return 0;
    }
    return -1;
}

static int ata_wait_drq(uint32_t timeout) {
    while (timeout--) {
        uint8_t st = inb(ATA_REG_STATUS);
        if (st & ATA_SR_ERR) return -1;
        if (st & ATA_SR_DRQ) return 0;
    }
    return -1;
}

int ata64_init(void) {
    outb(ATA_REG_HDDEV, 0xA0);
    for (int i = 0; i < 4; i++) (void)inb(ATA_REG_STATUS);
    outb(ATA_REG_SECCNT, 0);
    outb(ATA_REG_LBA0, 0);
    outb(ATA_REG_LBA1, 0);
    outb(ATA_REG_LBA2, 0);
    outb(ATA_REG_CMD, ATA_CMD_IDENT);
    uint8_t st = inb(ATA_REG_STATUS);
    if (st == 0 || st == 0xFF) { g_ata_present = 0; return -1; }
    if (ata_wait_not_bsy(100000) < 0) { g_ata_present = 0; return -1; }
    if (ata_wait_drq(100000) < 0) { g_ata_present = 0; return -1; }
    for (int i = 0; i < 256; i++) (void)inw(ATA_REG_DATA);
    g_ata_present = 1;
    return 0;
}

int ata64_present(void) { return g_ata_present; }

int ata64_read_sectors(uint32_t lba, uint8_t count, void *buf) {
    if (!g_ata_present || count == 0 || !buf) return -1;
    if (ata_wait_not_bsy(100000) < 0) return -1;
    outb(ATA_REG_HDDEV, (uint8_t)(0xE0u | ((lba >> 24) & 0x0Fu)));
    outb(ATA_REG_SECCNT, count);
    outb(ATA_REG_LBA0, (uint8_t)(lba & 0xFFu));
    outb(ATA_REG_LBA1, (uint8_t)((lba >> 8) & 0xFFu));
    outb(ATA_REG_LBA2, (uint8_t)((lba >> 16) & 0xFFu));
    outb(ATA_REG_CMD, ATA_CMD_READ);

    uint16_t *dst = (uint16_t *)buf;
    for (uint8_t s = 0; s < count; s++) {
        if (ata_wait_not_bsy(100000) < 0) return -1;
        if (ata_wait_drq(100000) < 0) return -1;
        for (int i = 0; i < 256; i++) dst[s * 256 + i] = inw(ATA_REG_DATA);
    }
    return 0;
}

int ata64_write_sectors(uint32_t lba, uint8_t count, const void *buf) {
    if (!g_ata_present || count == 0 || !buf) return -1;
    if (ata_wait_not_bsy(100000) < 0) return -1;
    outb(ATA_REG_HDDEV, (uint8_t)(0xE0u | ((lba >> 24) & 0x0Fu)));
    outb(ATA_REG_SECCNT, count);
    outb(ATA_REG_LBA0, (uint8_t)(lba & 0xFFu));
    outb(ATA_REG_LBA1, (uint8_t)((lba >> 8) & 0xFFu));
    outb(ATA_REG_LBA2, (uint8_t)((lba >> 16) & 0xFFu));
    outb(ATA_REG_CMD, ATA_CMD_WRITE);

    const uint16_t *src = (const uint16_t *)buf;
    for (uint8_t s = 0; s < count; s++) {
        if (ata_wait_not_bsy(100000) < 0) return -1;
        if (ata_wait_drq(100000) < 0) return -1;
        for (int i = 0; i < 256; i++) outw(ATA_REG_DATA, src[s * 256 + i]);
    }
    outb(ATA_REG_CMD, ATA_CMD_FLUSH);
    return ata_wait_not_bsy(100000);
}
