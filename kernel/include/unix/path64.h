#ifndef PROOS_PATH64_H
#define PROOS_PATH64_H

#include <stdint.h>

#define U_S_IFMT   0170000u
#define U_S_IFREG  0100000u
#define U_S_IFDIR  0040000u
#define U_S_IFCHR  0020000u
#define U_S_IFIFO  0010000u

#define U_W_EXITCODE(ret, sig) (((ret) << 8) | ((sig) & 0x7F))
#define U_WIFEXITED(st)        (((st) & 0x7F) == 0)
#define U_WEXITSTATUS(st)      (((st) >> 8) & 0xFF)
#define U_WIFSIGNALED(st)      ((((st) & 0x7F) != 0) && (((st) & 0x7F) != 0x7F))
#define U_WTERMSIG(st)         ((st) & 0x7F)

int  unix_path_normalize(const char *in, char *out, int max_len);
void unix_format_mode(uint32_t mode, char out[11]);
uint32_t unix_apply_umask(uint32_t mode, uint32_t umask_val);

#endif
