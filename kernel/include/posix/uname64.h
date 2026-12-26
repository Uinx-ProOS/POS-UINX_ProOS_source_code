#ifndef PROOS_POSIX_UNAME64_H
#define PROOS_POSIX_UNAME64_H
typedef struct {
    char sysname[32];
    char nodename[32];
    char release[32];
    char version[64];
    char machine[32];
} puname64_t;
void uname64_fill(puname64_t *u, const char *hostname);
#endif
