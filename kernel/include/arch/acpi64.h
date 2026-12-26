#ifndef PROOS_ACPI64_H
#define PROOS_ACPI64_H

#include <stdint.h>

#define ACPI_MAX_CPUS 16

typedef struct __attribute__((packed)) {
    char     sig[8];
    uint8_t  checksum;
    char     oem_id[6];
    uint8_t  revision;
    uint32_t rsdt_addr;
} acpi_rsdp_t;

typedef struct __attribute__((packed)) {
    char     sig[4];
    uint32_t length;
    uint8_t  revision;
    uint8_t  checksum;
    char     oem_id[6];
    char     oem_table_id[8];
    uint32_t oem_revision;
    uint32_t creator_id;
    uint32_t creator_revision;
} acpi_sdt_hdr_t;

typedef struct {
    uint64_t lapic_addr;
    uint64_t ioapic_addr;
    uint8_t  cpu_apic_ids[ACPI_MAX_CPUS];
    int      cpu_count;
} acpi_topology_t;

int acpi64_validate_checksum(const void *table, uint32_t length);
int acpi64_parse_madt(const void *madt, acpi_topology_t *out);

#endif
