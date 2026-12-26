#include "adv/epoll64.h"
#include <string.h>

void epoll64_init(epoll64_t *ep) {
    if (!ep) return;
    memset(ep, 0, sizeof(*ep));
}

int epoll64_add(epoll64_t *ep, int fd, uint32_t events, uint64_t data) {
    if (!ep || fd < 0) return -1;
    for (int i = 0; i < EPOLL64_MAX_FDS; i++) {
        if (ep->items[i].used && ep->items[i].fd == fd) return -1;
    }
    for (int i = 0; i < EPOLL64_MAX_FDS; i++) {
        if (!ep->items[i].used) {
            ep->items[i].used = 1;
            ep->items[i].fd = fd;
            ep->items[i].events = events;
            ep->items[i].ready = 0;
            ep->items[i].data = data;
            ep->count++;
            return 0;
        }
    }
    return -1;
}

int epoll64_mod(epoll64_t *ep, int fd, uint32_t events, uint64_t data) {
    if (!ep) return -1;
    for (int i = 0; i < EPOLL64_MAX_FDS; i++) {
        if (ep->items[i].used && ep->items[i].fd == fd) {
            ep->items[i].events = events;
            ep->items[i].data = data;
            return 0;
        }
    }
    return -1;
}

int epoll64_del(epoll64_t *ep, int fd) {
    if (!ep) return -1;
    for (int i = 0; i < EPOLL64_MAX_FDS; i++) {
        if (ep->items[i].used && ep->items[i].fd == fd) {
            ep->items[i].used = 0;
            ep->items[i].ready = 0;
            ep->count--;
            return 0;
        }
    }
    return -1;
}

void epoll64_notify(epoll64_t *ep, int fd, uint32_t revents) {
    if (!ep) return;
    for (int i = 0; i < EPOLL64_MAX_FDS; i++) {
        if (ep->items[i].used && ep->items[i].fd == fd) {
            uint32_t mask = (ep->items[i].events & ~EPOLL64_ET) | EPOLL64_ERR | EPOLL64_HUP;
            ep->items[i].ready |= (revents & mask);
            break;
        }
    }
}

int epoll64_wait(epoll64_t *ep, epoll64_item_t *out, int max_events) {
    if (!ep || !out || max_events <= 0) return 0;
    int n = 0;
    for (int i = 0; i < EPOLL64_MAX_FDS && n < max_events; i++) {
        if (ep->items[i].used && ep->items[i].ready != 0) {
            out[n++] = ep->items[i];
            if (ep->items[i].events & EPOLL64_ET) ep->items[i].ready = 0;
        }
    }
    return n;
}
