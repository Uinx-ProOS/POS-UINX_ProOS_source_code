#ifndef PROOS_MEMPROT_GUARDPAGE64_H
#define PROOS_MEMPROT_GUARDPAGE64_H
#include <stdint.h>
#include <stddef.h>
#define GUARDPAGE64_MAX 64
typedef struct {
    uint64_t base;
    uint64_t size;
    uint8_t  active;
} guardpage64_entry_t;
typedef struct {
    guardpage64_entry_t items[GUARDPAGE64_MAX];
    size_t count;
    uint64_t traps;
} guardpage64_tbl_t;
void guardpage64_init(guardpage64_tbl_t *t);
int  guardpage64_add(guardpage64_tbl_t *t, uint64_t base, uint64_t size);
int  guardpage64_check_fault(guardpage64_tbl_t *t, uint64_t addr);
#endif
