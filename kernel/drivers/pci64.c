#include "pci64.h"

static pci_device_t g_pci_devs[PCI_MAX_DEVICES];
static int g_pci_count = 0;

static uint32_t default_in32(uint16_t port) {
#if defined(__x86_64__) || defined(__i386__)
    uint32_t ret = 0;
    __asm__ volatile("inl %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
#else
    (void)port;
    return 0xFFFFFFFFu;
#endif
}

static void default_out32(uint16_t port, uint32_t val) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
#else
    (void)port;
    (void)val;
#endif
}

static pci_io_ops_t g_pci_io = {
    default_in32,
    default_out32
};

void pci64_set_io_ops(const pci_io_ops_t *ops) {
    if (ops && ops->in32 && ops->out32) {
        g_pci_io = *ops;
    }
}

static uint32_t make_addr(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    return 0x80000000u
         | ((uint32_t)bus  << 16)
         | ((uint32_t)(slot & 0x1Fu) << 11)
         | ((uint32_t)(func & 0x07u) << 8)
         | (uint32_t)(offset & 0xFCu);
}

uint32_t pci64_read32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    g_pci_io.out32(PCI_CONFIG_ADDR, make_addr(bus, slot, func, offset));
    return g_pci_io.in32(PCI_CONFIG_DATA);
}

void pci64_write32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset, uint32_t val) {
    g_pci_io.out32(PCI_CONFIG_ADDR, make_addr(bus, slot, func, offset));
    g_pci_io.out32(PCI_CONFIG_DATA, val);
}

uint16_t pci64_read16(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    uint32_t v = pci64_read32(bus, slot, func, offset);
    return (uint16_t)((v >> ((offset & 2u) * 8u)) & 0xFFFFu);
}

void pci64_write16(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset, uint16_t val) {
    uint32_t v = pci64_read32(bus, slot, func, offset);
    uint32_t shift = (offset & 2u) * 8u;
    v &= ~(0xFFFFu << shift);
    v |= ((uint32_t)val << shift);
    pci64_write32(bus, slot, func, offset, v);
}

uint8_t pci64_read8(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    uint32_t v = pci64_read32(bus, slot, func, offset);
    return (uint8_t)((v >> ((offset & 3u) * 8u)) & 0xFFu);
}

static void record_function(uint8_t bus, uint8_t slot, uint8_t func) {
    uint16_t vendor = pci64_read16(bus, slot, func, 0x00);
    if (vendor == 0xFFFFu || g_pci_count >= PCI_MAX_DEVICES) {
        return;
    }
    pci_device_t *d = &g_pci_devs[g_pci_count++];
    d->bus         = bus;
    d->slot        = slot;
    d->func        = func;
    d->vendor_id   = vendor;
    d->device_id   = pci64_read16(bus, slot, func, 0x02);
    d->revision    = pci64_read8(bus, slot, func, 0x08);
    d->prog_if     = pci64_read8(bus, slot, func, 0x09);
    d->subclass    = pci64_read8(bus, slot, func, 0x0A);
    d->class_code  = pci64_read8(bus, slot, func, 0x0B);
    d->header_type = pci64_read8(bus, slot, func, 0x0E);
    d->irq_line    = pci64_read8(bus, slot, func, 0x3C);
    for (int i = 0; i < 6; i++) {
        d->bar[i] = pci64_read32(bus, slot, func, (uint8_t)(0x10 + i * 4));
    }
}

int pci64_scan(void) {
    g_pci_count = 0;
    for (uint32_t bus = 0; bus < 256; bus++) {
        for (uint8_t slot = 0; slot < 32; slot++) {
            uint16_t v = pci64_read16((uint8_t)bus, slot, 0, 0x00);
            if (v == 0xFFFFu) continue;
            uint8_t hdr = pci64_read8((uint8_t)bus, slot, 0, 0x0E);
            record_function((uint8_t)bus, slot, 0);
            if (hdr & 0x80u) {
                for (uint8_t func = 1; func < 8; func++) {
                    record_function((uint8_t)bus, slot, func);
                }
            }
        }
    }
    return g_pci_count;
}

int pci64_device_count(void) {
    return g_pci_count;
}

const pci_device_t *pci64_get_device(int index) {
    if (index < 0 || index >= g_pci_count) return 0;
    return &g_pci_devs[index];
}

const pci_device_t *pci64_find(uint16_t vendor_id, uint16_t device_id) {
    for (int i = 0; i < g_pci_count; i++) {
        if (g_pci_devs[i].vendor_id == vendor_id && g_pci_devs[i].device_id == device_id) {
            return &g_pci_devs[i];
        }
    }
    return 0;
}

const pci_device_t *pci64_find_class(uint8_t class_code, uint8_t subclass) {
    for (int i = 0; i < g_pci_count; i++) {
        if (g_pci_devs[i].class_code == class_code && g_pci_devs[i].subclass == subclass) {
            return &g_pci_devs[i];
        }
    }
    return 0;
}

uint64_t pci64_bar_addr(const pci_device_t *dev, int bar_index, int *is_io) {
    if (!dev || bar_index < 0 || bar_index >= 6) return 0;
    uint32_t low = dev->bar[bar_index];
    if (low & 1u) {
        if (is_io) *is_io = 1;
        return (uint64_t)(low & 0xFFFFFFFCu);
    }
    if (is_io) *is_io = 0;
    uint32_t type = (low >> 1) & 3u;
    if (type == 2u && bar_index < 5) {
        uint64_t hi = dev->bar[bar_index + 1];
        return (hi << 32) | (uint64_t)(low & 0xFFFFFFF0u);
    }
    return (uint64_t)(low & 0xFFFFFFF0u);
}

void pci64_enable_bus_master(const pci_device_t *dev) {
    if (!dev) return;
    uint16_t cmd = pci64_read16(dev->bus, dev->slot, dev->func, 0x04);
    cmd |= (PCI_CMD_IO_SPACE | PCI_CMD_MEM_SPACE | PCI_CMD_BUS_MASTER);
    pci64_write16(dev->bus, dev->slot, dev->func, 0x04, cmd);
}

uint8_t pci64_find_cap(const pci_device_t *dev, uint8_t cap_id) {
    if (!dev) return 0;
    uint16_t status = pci64_read16(dev->bus, dev->slot, dev->func, 0x06);
    if (!(status & PCI_STATUS_CAP_LIST)) return 0;
    uint8_t ptr = (uint8_t)(pci64_read8(dev->bus, dev->slot, dev->func, 0x34) & 0xFCu);
    for (int guard = 0; guard < 48 && ptr != 0; guard++) {
        uint8_t id = pci64_read8(dev->bus, dev->slot, dev->func, ptr);
        if (id == cap_id) return ptr;
        ptr = (uint8_t)(pci64_read8(dev->bus, dev->slot, dev->func, (uint8_t)(ptr + 1)) & 0xFCu);
    }
    return 0;
}
