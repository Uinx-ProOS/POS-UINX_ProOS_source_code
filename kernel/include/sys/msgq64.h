#ifndef PROOS_SYS_MSGQ64_H
#define PROOS_SYS_MSGQ64_H

#include <stdint.h>
#include <stddef.h>

#define MSGQ64_CAP 16
#define MSGQ64_MAX_DATA 64

typedef struct {
    int      used;
    uint32_t prio;
    uint32_t type;
    uint16_t len;
    uint8_t  data[MSGQ64_MAX_DATA];
} msgq64_item_t;

typedef struct {
    msgq64_item_t items[MSGQ64_CAP];
    uint32_t      count;
    uint64_t      sent;
    uint64_t      recvd;
} msgq64_t;

void msgq64_init(msgq64_t *q);
int  msgq64_send(msgq64_t *q, uint32_t type, uint32_t prio, const void *data, uint16_t len);
int  msgq64_recv(msgq64_t *q, uint32_t *out_type, void *dst, uint16_t max_len);

#endif
