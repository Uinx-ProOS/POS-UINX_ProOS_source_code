#include "virtio_net64.h"
#include "pci64.h"

static virtio_net_state_t g_vnet;

static __attribute__((aligned(4096))) virtq_desc_t  g_rx_desc[VIRTIO_NET_QSIZE];
static __attribute__((aligned(4096))) virtq_avail_t g_rx_avail;
static __attribute__((aligned(4096))) virtq_used_t  g_rx_used;

static __attribute__((aligned(4096))) virtq_desc_t  g_tx_desc[VIRTIO_NET_QSIZE];
static __attribute__((aligned(4096))) virtq_avail_t g_tx_avail;
static __attribute__((aligned(4096))) virtq_used_t  g_tx_used;

static __attribute__((aligned(16))) uint8_t g_rx_bufs[VIRTIO_NET_QSIZE][VIRTIO_NET_FRAME_MAX + sizeof(virtio_net_hdr_t)];
static __attribute__((aligned(16))) uint8_t g_tx_bufs[VIRTIO_NET_QSIZE][VIRTIO_NET_FRAME_MAX + sizeof(virtio_net_hdr_t)];

static uint8_t pio_in8(uint16_t port) {
#if defined(__x86_64__) || defined(__i386__)
    uint8_t v = 0;
    __asm__ volatile("inb %1, %0" : "=a"(v) : "Nd"(port));
    return v;
#else
    (void)port;
    return 0;
#endif
}

static uint16_t pio_in16(uint16_t port) {
#if defined(__x86_64__) || defined(__i386__)
    uint16_t v = 0;
    __asm__ volatile("inw %1, %0" : "=a"(v) : "Nd"(port));
    return v;
#else
    (void)port;
    return 0;
#endif
}

static uint32_t pio_in32(uint16_t port) {
#if defined(__x86_64__) || defined(__i386__)
    uint32_t v = 0;
    __asm__ volatile("inl %1, %0" : "=a"(v) : "Nd"(port));
    return v;
#else
    (void)port;
    return 0;
#endif
}

static void pio_out8(uint16_t port, uint8_t v) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("outb %0, %1" : : "a"(v), "Nd"(port));
#else
    (void)port; (void)v;
#endif
}

static void pio_out16(uint16_t port, uint16_t v) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("outw %0, %1" : : "a"(v), "Nd"(port));
#else
    (void)port; (void)v;
#endif
}

static void pio_out32(uint16_t port, uint32_t v) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("outl %0, %1" : : "a"(v), "Nd"(port));
#else
    (void)port; (void)v;
#endif
}

static void mem_zero(void *dst, uint64_t n) {
    uint8_t *p = (uint8_t *)dst;
    for (uint64_t i = 0; i < n; i++) p[i] = 0;
}

static void mem_copy(void *dst, const void *src, uint64_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (uint64_t i = 0; i < n; i++) d[i] = s[i];
}

static void setup_rx_queue(uint16_t io_base) {
    mem_zero(g_rx_desc, sizeof(g_rx_desc));
    mem_zero(&g_rx_avail, sizeof(g_rx_avail));
    mem_zero(&g_rx_used, sizeof(g_rx_used));

    for (uint16_t i = 0; i < VIRTIO_NET_QSIZE; i++) {
        g_rx_desc[i].addr  = (uint64_t)(uintptr_t)g_rx_bufs[i];
        g_rx_desc[i].len   = (uint32_t)sizeof(g_rx_bufs[i]);
        g_rx_desc[i].flags = VIRTQ_DESC_F_WRITE;
        g_rx_desc[i].next  = 0;
        g_rx_avail.ring[i] = i;
    }
    g_rx_avail.idx = VIRTIO_NET_QSIZE;

    pio_out16((uint16_t)(io_base + VIRTIO_REG_QUEUE_SEL), 0);
    pio_out32((uint16_t)(io_base + VIRTIO_REG_QUEUE_PFN),
              (uint32_t)(((uintptr_t)g_rx_desc) >> 12));
    pio_out16((uint16_t)(io_base + VIRTIO_REG_QUEUE_NOTIF), 0);
}

static void setup_tx_queue(uint16_t io_base) {
    mem_zero(g_tx_desc, sizeof(g_tx_desc));
    mem_zero(&g_tx_avail, sizeof(g_tx_avail));
    mem_zero(&g_tx_used, sizeof(g_tx_used));

    pio_out16((uint16_t)(io_base + VIRTIO_REG_QUEUE_SEL), 1);
    pio_out32((uint16_t)(io_base + VIRTIO_REG_QUEUE_PFN),
              (uint32_t)(((uintptr_t)g_tx_desc) >> 12));
}

int virtio_net64_init(void) {
    mem_zero(&g_vnet, sizeof(g_vnet));
    const pci_device_t *dev = pci64_find(VIRTIO_VENDOR_ID, VIRTIO_DEV_NET_LEGACY);
    if (!dev) {
        return -1;
    }

    int is_io = 0;
    uint64_t bar0 = pci64_bar_addr(dev, 0, &is_io);
    if (!is_io || bar0 == 0) {
        return -2;
    }

    pci64_enable_bus_master(dev);
    uint16_t io = (uint16_t)bar0;
    g_vnet.io_base = io;

    pio_out8((uint16_t)(io + VIRTIO_REG_DEV_STATUS), 0);
    pio_out8((uint16_t)(io + VIRTIO_REG_DEV_STATUS), VIRTIO_STATUS_ACK);
    pio_out8((uint16_t)(io + VIRTIO_REG_DEV_STATUS), VIRTIO_STATUS_ACK | VIRTIO_STATUS_DRIVER);

    uint32_t host_feat = pio_in32((uint16_t)(io + VIRTIO_REG_HOST_FEAT));
    uint32_t guest_feat = host_feat & (VIRTIO_NET_F_MAC | VIRTIO_NET_F_STATUS);
    pio_out32((uint16_t)(io + VIRTIO_REG_GUEST_FEAT), guest_feat);

    if (host_feat & VIRTIO_NET_F_MAC) {
        for (int i = 0; i < 6; i++) {
            g_vnet.mac[i] = pio_in8((uint16_t)(io + VIRTIO_REG_MAC_BASE + i));
        }
    } else {
        g_vnet.mac[0] = 0x52; g_vnet.mac[1] = 0x54; g_vnet.mac[2] = 0x00;
        g_vnet.mac[3] = 0x12; g_vnet.mac[4] = 0x34; g_vnet.mac[5] = 0x56;
    }

    pio_out16((uint16_t)(io + VIRTIO_REG_QUEUE_SEL), 0);
    if (pio_in16((uint16_t)(io + VIRTIO_REG_QUEUE_SIZE)) == 0) {
        pio_out8((uint16_t)(io + VIRTIO_REG_DEV_STATUS), VIRTIO_STATUS_FAILED);
        return -3;
    }

    setup_rx_queue(io);
    setup_tx_queue(io);

    pio_out8((uint16_t)(io + VIRTIO_REG_DEV_STATUS),
             VIRTIO_STATUS_ACK | VIRTIO_STATUS_DRIVER | VIRTIO_STATUS_DRIVER_OK);

    g_vnet.present = 1;
    return 0;
}

int virtio_net64_is_present(void) {
    return g_vnet.present;
}

void virtio_net64_get_mac(uint8_t out_mac[6]) {
    if (!out_mac) return;
    mem_copy(out_mac, g_vnet.mac, 6);
}

int virtio_net64_send(const void *frame, uint16_t len) {
    if (!g_vnet.present || !frame || len == 0 || len > VIRTIO_NET_FRAME_MAX) {
        g_vnet.tx_drops++;
        return -1;
    }

    uint16_t idx = (uint16_t)(g_vnet.tx_next_desc % VIRTIO_NET_QSIZE);
    g_vnet.tx_next_desc++;

    virtio_net_hdr_t *hdr = (virtio_net_hdr_t *)g_tx_bufs[idx];
    mem_zero(hdr, sizeof(*hdr));
    mem_copy(g_tx_bufs[idx] + sizeof(virtio_net_hdr_t), frame, len);

    g_tx_desc[idx].addr  = (uint64_t)(uintptr_t)g_tx_bufs[idx];
    g_tx_desc[idx].len   = (uint32_t)(sizeof(virtio_net_hdr_t) + len);
    g_tx_desc[idx].flags = 0;
    g_tx_desc[idx].next  = 0;

    g_tx_avail.ring[g_tx_avail.idx % VIRTIO_NET_QSIZE] = idx;
    g_tx_avail.idx++;

    pio_out16((uint16_t)(g_vnet.io_base + VIRTIO_REG_QUEUE_NOTIF), 1);

    g_vnet.tx_packets++;
    g_vnet.tx_bytes += len;
    return 0;
}

int virtio_net64_poll_rx(void *out_frame, uint16_t max_len) {
    if (!g_vnet.present || !out_frame || max_len == 0) {
        return 0;
    }
    if (g_vnet.rx_last_used == g_rx_used.idx) {
        return 0;
    }

    uint16_t slot = (uint16_t)(g_vnet.rx_last_used % VIRTIO_NET_QSIZE);
    uint32_t desc_id = g_rx_used.ring[slot].id % VIRTIO_NET_QSIZE;
    uint32_t total_len = g_rx_used.ring[slot].len;
    g_vnet.rx_last_used++;

    int copied = 0;
    if (total_len > sizeof(virtio_net_hdr_t)) {
        uint32_t payload_len = total_len - (uint32_t)sizeof(virtio_net_hdr_t);
        if (payload_len > max_len) payload_len = max_len;
        mem_copy(out_frame, g_rx_bufs[desc_id] + sizeof(virtio_net_hdr_t), payload_len);
        copied = (int)payload_len;
        g_vnet.rx_packets++;
        g_vnet.rx_bytes += payload_len;
    }

    g_rx_avail.ring[g_rx_avail.idx % VIRTIO_NET_QSIZE] = (uint16_t)desc_id;
    g_rx_avail.idx++;
    pio_out16((uint16_t)(g_vnet.io_base + VIRTIO_REG_QUEUE_NOTIF), 0);

    return copied;
}

const virtio_net_state_t *virtio_net64_stats(void) {
    return &g_vnet;
}
