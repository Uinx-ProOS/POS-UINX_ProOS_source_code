#ifndef PROOS_ADV_NS64_H
#define PROOS_ADV_NS64_H

#include <stdint.h>

#define NS64_UTS (1u << 0)
#define NS64_PID (1u << 1)
#define NS64_NET (1u << 2)
#define NS64_MNT (1u << 3)

typedef struct {
    uint32_t uts_id;
    uint32_t pid_id;
    uint32_t net_id;
    uint32_t mnt_id;
    char     hostname[32];
} ns64_set_t;

void ns64_init_root(ns64_set_t *ns, const char *hostname);
void ns64_unshare(ns64_set_t *dst, const ns64_set_t *parent, uint32_t flags, uint32_t new_id);
int  ns64_set_hostname(ns64_set_t *ns, const char *hostname);
int  ns64_same(const ns64_set_t *a, const ns64_set_t *b, uint32_t flag);

#endif
