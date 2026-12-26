#ifndef PROOS_ADV_EPOLL64_H
#define PROOS_ADV_EPOLL64_H

#include <stdint.h>

#define EPOLL64_MAX_FDS 32
#define EPOLL64_IN      0x001u
#define EPOLL64_OUT     0x004u
#define EPOLL64_ERR     0x008u
#define EPOLL64_HUP     0x010u
#define EPOLL64_ET      (1u << 31)

typedef struct {
    int      used;
    int      fd;
    uint32_t events;
    uint32_t ready;
    uint64_t data;
} epoll64_item_t;

typedef struct {
    epoll64_item_t items[EPOLL64_MAX_FDS];
    int            count;
} epoll64_t;

void epoll64_init(epoll64_t *ep);
int  epoll64_add(epoll64_t *ep, int fd, uint32_t events, uint64_t data);
int  epoll64_mod(epoll64_t *ep, int fd, uint32_t events, uint64_t data);
int  epoll64_del(epoll64_t *ep, int fd);
void epoll64_notify(epoll64_t *ep, int fd, uint32_t revents);
int  epoll64_wait(epoll64_t *ep, epoll64_item_t *out, int max_events);

#endif
