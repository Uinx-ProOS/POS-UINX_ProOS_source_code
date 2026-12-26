#ifndef PROOS_DRV_NVME64_H
#define PROOS_DRV_NVME64_H

#include <stdint.h>

#define NVME_QSIZE 16
#define NVME_OPC_WRITE 0x01u
#define NVME_OPC_READ  0x02u

typedef struct {
    uint8_t  opcode;
    uint16_t cid;
    uint32_t nsid;
    uint64_t prp1;
    uint64_t slba;
    uint16_t nlb;
} nvme_sqe_t;

typedef struct {
    nvme_sqe_t sq[NVME_QSIZE];
    uint16_t   sq_head;
    uint16_t   sq_tail;
    uint16_t   next_cid;
} nvme_queue_t;

void nvme64_init(nvme_queue_t *q);
int  nvme64_submit_rw(nvme_queue_t *q, uint32_t nsid, uint64_t prp1, uint64_t slba, uint16_t blocks, int is_write, uint16_t *out_cid);
int  nvme64_pop_sq(nvme_queue_t *q, nvme_sqe_t *out);

#endif
