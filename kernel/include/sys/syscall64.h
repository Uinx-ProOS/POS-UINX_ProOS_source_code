#ifndef PROOS_SYS_SYSCALL64_H
#define PROOS_SYS_SYSCALL64_H

#include <stdint.h>

#define SYS64_MAX 64
#define SYS64_TRACE_LEN 16

typedef int64_t (*sys64_fn_t)(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, void *ctx);

typedef struct {
    uint32_t num;
    int64_t  ret;
} sys64_trace_t;

typedef struct {
    sys64_fn_t    table[SYS64_MAX];
    const char   *names[SYS64_MAX];
    uint64_t      calls[SYS64_MAX];
    sys64_trace_t trace[SYS64_TRACE_LEN];
    int           trace_pos;
    void         *ctx;
} sys64_t;

void    sys64_init(sys64_t *s, void *ctx);
int     sys64_register(sys64_t *s, uint32_t num, const char *name, sys64_fn_t fn);
int64_t sys64_dispatch(sys64_t *s, uint32_t num, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3);
uint64_t sys64_total_calls(const sys64_t *s);

#endif
