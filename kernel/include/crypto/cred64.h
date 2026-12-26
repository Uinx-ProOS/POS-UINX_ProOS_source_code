#ifndef PROOS_CRED64_H
#define PROOS_CRED64_H

#include <stdint.h>

#define CAP_NET_ADMIN   (1u << 0)
#define CAP_SYS_ADMIN   (1u << 1)
#define CAP_SYS_RAWIO   (1u << 2)
#define CAP_KILL        (1u << 3)

#define MODE_PERM_R     4u
#define MODE_PERM_W     2u
#define MODE_PERM_X     1u

typedef struct {
    uint32_t uid;
    uint32_t gid;
    uint32_t euid;
    uint32_t egid;
    uint32_t caps;
} cred64_t;

void cred64_init_root(cred64_t *c);
int  cred64_has_cap(const cred64_t *c, uint32_t cap);
int  cred64_check_access(const cred64_t *c, uint32_t owner_uid, uint32_t owner_gid,
                         uint32_t mode, uint32_t want_rwx);

#endif
