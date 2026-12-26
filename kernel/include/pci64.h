#ifndef PROOS_PCI64_H
#define PROOS_PCI64_H

#include <stdint.h>

#define PCI_CONFIG_ADDR 0x0CF8u
#define PCI_CONFIG_DATA 0x0CFCu

#define PCI_MAX_DEVICES 64

#define PCI_CMD_IO_SPACE     0x0001u
#define PCI_CMD_MEM_SPACE    0x0002u
#define PCI_CMD_BUS_MASTER   0x0004u
#define PCI_CMD_INT_DISABLE  0x0400u

#define PCI_STATUS_CAP_LIST  0x0010u

#define PCI_CLASS_NETWORK    0x02u
#define PCI_CLASS_STORAGE    0x01u

typedef struct {
    uint8_t  bus;
    uint8_t  slot;
    uint8_t  func;
    uint16_t vendor_id;
    uint16_t device_id;
    uint8_t  class_code;
    uint8_t  subclass;
    uint8_t  prog_if;
    uint8_t  revision;
    uint8_t  header_type;
    uint8_t  irq_line;
    uint32_t bar[6];
} pci_device_t;

typedef struct {
    uint32_t (*in32)(uint16_t port);
    void     (*out32)(uint16_t port, uint32_t val);
} pci_io_ops_t;

void pci64_set_io_ops(const pci_io_ops_t *ops);
uint32_t pci64_read32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);
void     pci64_write32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset, uint32_t val);
uint16_t pci64_read16(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);
void     pci64_write16(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset, uint16_t val);
uint8_t  pci64_read8(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);

int pci64_scan(void);
int pci64_device_count(void);
const pci_device_t *pci64_get_device(int index);
const pci_device_t *pci64_find(uint16_t vendor_id, uint16_t device_id);
const pci_device_t *pci64_find_class(uint8_t class_code, uint8_t subclass);

uint64_t pci64_bar_addr(const pci_device_t *dev, int bar_index, int *is_io);
void pci64_enable_bus_master(const pci_device_t *dev);
uint8_t pci64_find_cap(const pci_device_t *dev, uint8_t cap_id);

#endif
