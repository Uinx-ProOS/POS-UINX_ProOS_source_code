#include "drivers/nvme64.h"
#include <string.h>

void nvme64_init(nvme_queue_t *q) {
    if (!q) return;
    memset(q, 0, sizeof(*q));
    q->next_cid = 1;
}

int nvme64_submit_rw(nvme_queue_t *q, uint32_t nsid, uint64_t prp1, uint64_t slba, uint16_t blocks, int is_write, uint16_t *out_cid) {
    if (!q || blocks == 0) return -1;
    uint16_t next = (uint16_t)((q->sq_tail + 1u) % NVME_QSIZE);
    if (next == q->sq_head) return -1; /* full */
    nvme_sqe_t *e = &q->sq[q->sq_tail];
    e->opcode = is_write ? NVME_OPC_WRITE : NVME_OPC_READ;
    e->cid    = q->next_cid++;
    e->nsid   = nsid;
    e->prp1   = prp1;
    e->slba   = slba;
    e->nlb    = (uint16_t)(blocks - 1u);
    if (out_cid) *out_cid = e->cid;
    q->sq_tail = next;
    return 0;
}

int nvme64_pop_sq(nvme_queue_t *q, nvme_sqe_t *out) {
    if (!q || !out || q->sq_head == q->sq_tail) return -1;
    *out = q->sq[q->sq_head];
    q->sq_head = (uint16_t)((q->sq_head + 1u) % NVME_QSIZE);
    return 0;
}
