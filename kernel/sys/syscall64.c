#include "sys/syscall64.h"
#include <string.h>

void sys64_init(sys64_t *s, void *ctx) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
    s->ctx = ctx;
}

int sys64_register(sys64_t *s, uint32_t num, const char *name, sys64_fn_t fn) {
    if (!s || num >= SYS64_MAX || !fn) return -1;
    s->table[num] = fn;
    s->names[num] = name ? name : "sys";
    return 0;
}

int64_t sys64_dispatch(sys64_t *s, uint32_t num, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    if (!s || num >= SYS64_MAX || !s->table[num]) return -38; /* ENOSYS */
    int64_t r = s->table[num](a0, a1, a2, a3, s->ctx);
    s->calls[num]++;
    s->trace[s->trace_pos].num = num;
    s->trace[s->trace_pos].ret = r;
    s->trace_pos = (s->trace_pos + 1) % SYS64_TRACE_LEN;
    return r;
}

uint64_t sys64_total_calls(const sys64_t *s) {
    if (!s) return 0;
    uint64_t sum = 0;
    for (int i = 0; i < SYS64_MAX; i++) sum += s->calls[i];
    return sum;
}
