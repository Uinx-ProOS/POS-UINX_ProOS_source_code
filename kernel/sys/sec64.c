#include "sys/sec64.h"

int sec64_in_group(const sec64_cred_t *c, uint32_t gid) {
    if (!c) return 0;
    if (c->gid == gid) return 1;
    for (uint32_t i = 0; i < c->ngroups && i < SEC_MAX_GROUPS; i++) {
        if (c->groups[i] == gid) return 1;
    }
    return 0;
}

int sec64_check_perm(const sec64_cred_t *c, uint32_t file_uid, uint32_t file_gid, uint16_t mode, uint32_t want) {
    if (!c) return 0;
    if (c->uid == 0) {
        if ((want & SEC_X) && !(mode & 0111u)) return 0;
        return 1;
    }
    uint32_t bits;
    if (c->uid == file_uid) bits = (uint32_t)((mode >> 6) & 7u);
    else if (sec64_in_group(c, file_gid)) bits = (uint32_t)((mode >> 3) & 7u);
    else bits = (uint32_t)(mode & 7u);
    return (bits & want) == want;
}

int sec64_has_cap(const sec64_cred_t *c, uint64_t cap) {
    if (!c) return 0;
    if (c->uid == 0) return 1;
    return (c->caps & cap) == cap;
}
