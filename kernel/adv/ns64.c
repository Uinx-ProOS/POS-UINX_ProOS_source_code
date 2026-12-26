#include "adv/ns64.h"
#include <string.h>

int ns64_set_hostname(ns64_set_t *ns, const char *hostname) {
    if (!ns || !hostname) return -1;
    size_t n = strlen(hostname);
    if (n >= sizeof(ns->hostname)) n = sizeof(ns->hostname) - 1u;
    memcpy(ns->hostname, hostname, n);
    ns->hostname[n] = '\0';
    return 0;
}

void ns64_init_root(ns64_set_t *ns, const char *hostname) {
    if (!ns) return;
    memset(ns, 0, sizeof(*ns));
    ns64_set_hostname(ns, hostname ? hostname : "proos");
}

void ns64_unshare(ns64_set_t *dst, const ns64_set_t *parent, uint32_t flags, uint32_t new_id) {
    if (!dst || !parent) return;
    *dst = *parent;
    if (flags & NS64_UTS) dst->uts_id = new_id;
    if (flags & NS64_PID) dst->pid_id = new_id;
    if (flags & NS64_NET) dst->net_id = new_id;
    if (flags & NS64_MNT) dst->mnt_id = new_id;
}

int ns64_same(const ns64_set_t *a, const ns64_set_t *b, uint32_t flag) {
    if (!a || !b) return 0;
    if (flag == NS64_UTS) return a->uts_id == b->uts_id;
    if (flag == NS64_PID) return a->pid_id == b->pid_id;
    if (flag == NS64_NET) return a->net_id == b->net_id;
    if (flag == NS64_MNT) return a->mnt_id == b->mnt_id;
    return 0;
}
