#ifndef PROOS_VIRTIO_NET64_H
#define PROOS_VIRTIO_NET64_H

#include <stdint.h>

#define VIRTIO_VENDOR_ID       0x1AF4u
#define VIRTIO_DEV_NET_LEGACY  0x1000u
#define VIRTIO_DEV_NET_MODERN  0x1041u

#define VIRTIO_REG_HOST_FEAT   0x00u
#define VIRTIO_REG_GUEST_FEAT  0x04u
#define VIRTIO_REG_QUEUE_PFN   0x08u
#define VIRTIO_REG_QUEUE_SIZE  0x0Cu
#define VIRTIO_REG_QUEUE_SEL   0x0Eu
#define VIRTIO_REG_QUEUE_NOTIF 0x10u
#define VIRTIO_REG_DEV_STATUS  0x12u
#define VIRTIO_REG_ISR_STATUS  0x13u
#define VIRTIO_REG_MAC_BASE    0x14u

#define VIRTIO_STATUS_ACK       0x01u
#define VIRTIO_STATUS_DRIVER    0x02u
#define VIRTIO_STATUS_DRIVER_OK 0x04u
#define VIRTIO_STATUS_FEAT_OK   0x08u
#define VIRTIO_STATUS_FAILED    0x80u

#define VIRTIO_NET_F_MAC        (1u << 5)
#define VIRTIO_NET_F_STATUS     (1u << 16)

#define VIRTQ_DESC_F_NEXT       1u
#define VIRTQ_DESC_F_WRITE      2u

#define VIRTIO_NET_QSIZE        16u
#define VIRTIO_NET_FRAME_MAX    1536u

typedef struct __attribute__((packed)) {
    uint64_t addr;
    uint32_t len;
    uint16_t flags;
    uint16_t next;
} virtq_desc_t;

typedef struct __attribute__((packed)) {
    uint16_t flags;
    uint16_t idx;
    uint16_t ring[VIRTIO_NET_QSIZE];
} virtq_avail_t;

typedef struct __attribute__((packed)) {
    uint32_t id;
    uint32_t len;
} virtq_used_elem_t;

typedef struct __attribute__((packed)) {
    uint16_t flags;
    uint16_t idx;
    virtq_used_elem_t ring[VIRTIO_NET_QSIZE];
} virtq_used_t;

typedef struct __attribute__((packed)) {
    uint8_t  flags;
    uint8_t  gso_type;
    uint16_t hdr_len;
    uint16_t gso_size;
    uint16_t csum_start;
    uint16_t csum_offset;
} virtio_net_hdr_t;

typedef struct {
    int      present;
    uint16_t io_base;
    uint8_t  mac[6];
    uint16_t rx_last_used;
    uint16_t tx_last_used;
    uint16_t tx_next_desc;
    uint64_t tx_packets;
    uint64_t rx_packets;
    uint64_t tx_bytes;
    uint64_t rx_bytes;
    uint64_t tx_drops;
} virtio_net_state_t;

int virtio_net64_init(void);
int virtio_net64_is_present(void);
void virtio_net64_get_mac(uint8_t out_mac[6]);
int virtio_net64_send(const void *frame, uint16_t len);
int virtio_net64_poll_rx(void *out_frame, uint16_t max_len);
const virtio_net_state_t *virtio_net64_stats(void);

#endif
