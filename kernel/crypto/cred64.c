#include "crypto/cred64.h"

void cred64_init_root(cred64_t *c) {
    if (!c) return;
    c->uid = 0; c->gid = 0;
    c->euid = 0; c->egid = 0;
    c->caps = 0xFFFFFFFFu;
}

int cred64_has_cap(const cred64_t *c, uint32_t cap) {
    if (!c) return 0;
    return (c->caps & cap) == cap;
}

int cred64_check_access(const cred64_t *c, uint32_t owner_uid, uint32_t owner_gid,
                        uint32_t mode, uint32_t want_rwx) {
    if (!c) return 0;
    if (c->euid == 0 || cred64_has_cap(c, CAP_SYS_ADMIN)) return 1;
    uint32_t shift = 0;
    if (c->euid == owner_uid) shift = 6;
    else if (c->egid == owner_gid) shift = 3;
    uint32_t bits = (mode >> shift) & 7u;
    return (bits & want_rwx) == want_rwx;
}
