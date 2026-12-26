#include "pvem.h"
#include <stdlib.h>
#include <string.h>

int pvem_mem_init(pvem_vm_t *vm, size_t ram_bytes) {
    if (!vm || ram_bytes < 4096u) return -1;
    vm->ram = (uint8_t *)calloc(1, ram_bytes);
    if (!vm->ram) return -1;
    vm->ram_size = ram_bytes;
    return 0;
}

void pvem_mem_free(pvem_vm_t *vm) {
    if (!vm) return;
    free(vm->ram);
    vm->ram = NULL;
    vm->ram_size = 0;
}

int pvem_mem_read8(const pvem_vm_t *vm, uint64_t addr, uint8_t *out) {
    if (!vm || !vm->ram || !out || addr >= vm->ram_size) return PVEM_FAULT_OOB;
    *out = vm->ram[addr];
    return PVEM_OK;
}

int pvem_mem_write8(pvem_vm_t *vm, uint64_t addr, uint8_t val) {
    if (!vm || !vm->ram || addr >= vm->ram_size) return PVEM_FAULT_OOB;
    vm->ram[addr] = val;
    return PVEM_OK;
}

int pvem_mem_read32(const pvem_vm_t *vm, uint64_t addr, uint32_t *out) {
    if (!vm || !vm->ram || !out || addr + 4u > vm->ram_size) return PVEM_FAULT_OOB;
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) v |= ((uint32_t)vm->ram[addr + (uint64_t)i]) << (i * 8);
    *out = v;
    return PVEM_OK;
}

int pvem_mem_read64(const pvem_vm_t *vm, uint64_t addr, uint64_t *out) {
    if (!vm || !vm->ram || !out || addr + 8u > vm->ram_size) return PVEM_FAULT_OOB;
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v |= ((uint64_t)vm->ram[addr + (uint64_t)i]) << (i * 8);
    *out = v;
    return PVEM_OK;
}

int pvem_mem_write64(pvem_vm_t *vm, uint64_t addr, uint64_t val) {
    if (!vm || !vm->ram || addr + 8u > vm->ram_size) return PVEM_FAULT_OOB;
    for (int i = 0; i < 8; i++) vm->ram[addr + (uint64_t)i] = (uint8_t)((val >> (i * 8)) & 0xFFu);
    return PVEM_OK;
}

int pvem_mem_load(pvem_vm_t *vm, uint64_t addr, const uint8_t *src, size_t len) {
    if (!vm || !vm->ram || !src || addr + len > vm->ram_size) return PVEM_FAULT_OOB;
    memcpy(vm->ram + addr, src, len);
    return PVEM_OK;
}
