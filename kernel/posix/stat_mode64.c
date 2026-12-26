#include "posix/stat_mode64.h"

int stat_mode64_check_perm(uint32_t mode, uint32_t file_uid, uint32_t file_gid,
                           uint32_t uid, uint32_t gid, uint32_t want_rwx) {
    if (uid == 0) return 1; /* root bypass */
    uint32_t bits;
    if (uid == file_uid)      bits = (mode >> 6) & 7U;
    else if (gid == file_gid) bits = (mode >> 3) & 7U;
    else                      bits = mode & 7U;
    return (bits & want_rwx) == want_rwx;
}

void stat_mode64_format(uint32_t mode, char out[11]) {
    uint32_t t = mode & P_S_IFMT;
    out[0] = (t == P_S_IFDIR) ? 'd' : (t == P_S_IFLNK) ? 'l' : '-';
    for (int i = 0; i < 3; i++) {
        uint32_t b = (mode >> (6 - i * 3)) & 7U;
        out[1 + i * 3] = (b & 4U) ? 'r' : '-';
        out[2 + i * 3] = (b & 2U) ? 'w' : '-';
        out[3 + i * 3] = (b & 1U) ? 'x' : '-';
    }
    out[10] = '\0';
}
