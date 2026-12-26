#include "posix/poll_select64.h"

int poll_select64_scan(ppollfd_t *fds, size_t nfds, uint64_t ready_rd, uint64_t ready_wr) {
    int count = 0;
    for (size_t i = 0; i < nfds; i++) {
        fds[i].revents = 0;
        if (fds[i].fd < 0 || fds[i].fd >= 64) { fds[i].revents = P_POLLERR; count++; continue; }
        uint64_t bit = 1ULL << (uint32_t)fds[i].fd;
        if ((fds[i].events & P_POLLIN) && (ready_rd & bit))  fds[i].revents |= P_POLLIN;
        if ((fds[i].events & P_POLLOUT) && (ready_wr & bit)) fds[i].revents |= P_POLLOUT;
        if (fds[i].revents) count++;
    }
    return count;
}
