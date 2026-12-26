#ifndef PROOS_BOOT2_EFI_MEMMAP64_H
#define PROOS_BOOT2_EFI_MEMMAP64_H
#include <stdint.h>
#include <stddef.h>
#define EFI_MEMMAP64_MAX 64U
typedef struct {
    uint64_t id;
    uint64_t key;
    uint64_t value;
    uint64_t ts;
    uint32_t flags;
    uint32_t refcnt;
    uint8_t  valid;
    uint8_t  dirty;
    char     name[32];
} efi_memmap64_item_t;
typedef struct {
    efi_memmap64_item_t items[EFI_MEMMAP64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} efi_memmap64_mgr_t;
/* UEFI memory map coalescer */
void efi_memmap64_init(efi_memmap64_mgr_t *m);
int  efi_memmap64_insert(efi_memmap64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  efi_memmap64_lookup(efi_memmap64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  efi_memmap64_update(efi_memmap64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  efi_memmap64_remove(efi_memmap64_mgr_t *m, uint64_t key);
int  efi_memmap64_mark_dirty(efi_memmap64_mgr_t *m, uint64_t key);
size_t efi_memmap64_flush_dirty(efi_memmap64_mgr_t *m);
size_t efi_memmap64_gc_oldest(efi_memmap64_mgr_t *m, size_t max_evict);
size_t efi_memmap64_active_count(const efi_memmap64_mgr_t *m);
int  efi_memmap64_validate(const efi_memmap64_mgr_t *m);
#endif
