#include "arch/acpi64.h"

int acpi64_validate_checksum(const void *table, uint32_t length) {
    if (!table || length == 0) return -1;
    const uint8_t *b = (const uint8_t *)table;
    uint8_t sum = 0;
    for (uint32_t i = 0; i < length; i++) sum = (uint8_t)(sum + b[i]);
    return (sum == 0) ? 0 : -1;
}

int acpi64_parse_madt(const void *madt, acpi_topology_t *out) {
    if (!madt || !out) return -1;
    const acpi_sdt_hdr_t *hdr = (const acpi_sdt_hdr_t *)madt;
    if (hdr->sig[0] != 'A' || hdr->sig[1] != 'P' || hdr->sig[2] != 'I' || hdr->sig[3] != 'C') {
        return -2;
    }
    if (acpi64_validate_checksum(madt, hdr->length) != 0) return -3;

    const uint8_t *bytes = (const uint8_t *)madt;
    out->lapic_addr = (uint64_t)((uint32_t)bytes[36]
                               | ((uint32_t)bytes[37] << 8)
                               | ((uint32_t)bytes[38] << 16)
                               | ((uint32_t)bytes[39] << 24));
    out->ioapic_addr = 0;
    out->cpu_count = 0;

    uint32_t off = 44u;
    while (off + 2u <= hdr->length) {
        uint8_t type = bytes[off];
        uint8_t len  = bytes[off + 1];
        if (len < 2 || off + len > hdr->length) break;

        if (type == 0 && len >= 8) {
            uint8_t apic_id = bytes[off + 3];
            uint32_t flags = (uint32_t)bytes[off + 4] | ((uint32_t)bytes[off + 5] << 8);
            if ((flags & 1u) && out->cpu_count < ACPI_MAX_CPUS) {
                out->cpu_apic_ids[out->cpu_count++] = apic_id;
            }
        } else if (type == 1 && len >= 12) {
            out->ioapic_addr = (uint64_t)((uint32_t)bytes[off + 4]
                                        | ((uint32_t)bytes[off + 5] << 8)
                                        | ((uint32_t)bytes[off + 6] << 16)
                                        | ((uint32_t)bytes[off + 7] << 24));
        } else if (type == 5 && len >= 12) {
            uint64_t addr = 0;
            for (int k = 0; k < 8; k++) addr |= ((uint64_t)bytes[off + 4 + k]) << (k * 8);
            out->lapic_addr = addr;
        }
        off += len;
    }
    return out->cpu_count;
}
