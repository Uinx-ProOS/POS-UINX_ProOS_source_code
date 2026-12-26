#ifndef PROOS_TC2_PROF_PASS64_H
#define PROOS_TC2_PROF_PASS64_H
#include <stdint.h>
#include <stddef.h>
#define PROF_PASS64_MAX 32
typedef struct {
    char     name[24];
    uint64_t ticks;
    uint64_t insts;
} prof_pass_entry_t;
typedef struct {
    prof_pass_entry_t items[PROF_PASS64_MAX];
    size_t count;
} prof_pass64_t;
void prof_pass64_init(prof_pass64_t *p);
int  prof_pass64_record(prof_pass64_t *p, const char *name, uint64_t ticks, uint64_t insts);
uint64_t prof_pass64_total_ticks(const prof_pass64_t *p);
#endif
