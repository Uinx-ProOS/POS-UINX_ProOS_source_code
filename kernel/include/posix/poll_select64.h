#ifndef PROOS_POSIX_POLL_SELECT64_H
#define PROOS_POSIX_POLL_SELECT64_H
#include <stdint.h>
#include <stddef.h>
#define P_POLLIN  0x0001U
#define P_POLLOUT 0x0004U
#define P_POLLERR 0x0008U
typedef struct {
    int fd;
    uint16_t events;
    uint16_t revents;
} ppollfd_t;
int poll_select64_scan(ppollfd_t *fds, size_t nfds, uint64_t ready_rd, uint64_t ready_wr);
#endif
