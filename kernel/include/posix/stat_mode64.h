#ifndef PROOS_POSIX_STAT_MODE64_H
#define PROOS_POSIX_STAT_MODE64_H
#include <stdint.h>
#define P_S_IFDIR 0040000U
#define P_S_IFREG 0100000U
#define P_S_IFLNK 0120000U
#define P_S_IFMT  0170000U
int stat_mode64_check_perm(uint32_t mode, uint32_t file_uid, uint32_t file_gid,
                           uint32_t uid, uint32_t gid, uint32_t want_rwx);
void stat_mode64_format(uint32_t mode, char out[11]);
#endif
