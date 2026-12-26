#ifndef PROOS_SYS_SEC64_H
#define PROOS_SYS_SEC64_H

#include <stdint.h>

#define SEC_R 4u
#define SEC_W 2u
#define SEC_X 1u
#define SEC_MAX_GROUPS 8

#define CAP_SYS_ADMIN (1u << 0)
#define CAP_NET_RAW   (1u << 1)
#define CAP_KILL      (1u << 2)
#define CAP_CHOWN     (1u << 3)

typedef struct {
    uint32_t uid;
    uint32_t gid;
    uint32_t ngroups;
    uint32_t groups[SEC_MAX_GROUPS];
    uint64_t caps;
} sec64_cred_t;

int sec64_in_group(const sec64_cred_t *c, uint32_t gid);
int sec64_check_perm(const sec64_cred_t *c, uint32_t file_uid, uint32_t file_gid, uint16_t mode, uint32_t want);
int sec64_has_cap(const sec64_cred_t *c, uint64_t cap);

#endif
