#include "drivers/uart64.h"
#include <string.h>

int uart64_init(uart64_t *u, uint16_t port, uint32_t baud) {
    if (!u || baud == 0 || baud > 115200u) return -1;
    memset(u, 0, sizeof(*u));
    u->base_port = port;
    u->baud = baud;
    u->divisor = (uint16_t)(115200u / baud);
    if (u->divisor == 0) u->divisor = 1;
    u->lcr = 0x03u; /* 8N1 */
    return 0;
}

int uart64_putc(uart64_t *u, uint8_t ch) {
    if (!u || u->tx_cnt >= UART64_FIFO_SZ) return -1;
    u->tx_buf[u->tx_tail] = ch;
    u->tx_tail = (uint16_t)((u->tx_tail + 1u) % UART64_FIFO_SZ);
    u->tx_cnt++;
    u->tx_total++;
    return 0;
}

int uart64_puts(uart64_t *u, const char *s) {
    if (!u || !s) return 0;
    int n = 0;
    while (*s) {
        if (uart64_putc(u, (uint8_t)*s++) != 0) break;
        n++;
    }
    return n;
}

int uart64_tx_drain(uart64_t *u, uint8_t *out, uint16_t max_len) {
    if (!u || !out) return 0;
    int n = 0;
    while (n < max_len && u->tx_cnt > 0) {
        out[n++] = u->tx_buf[u->tx_head];
        u->tx_head = (uint16_t)((u->tx_head + 1u) % UART64_FIFO_SZ);
        u->tx_cnt--;
    }
    return n;
}

int uart64_rx_push(uart64_t *u, uint8_t ch) {
    if (!u || u->rx_cnt >= UART64_FIFO_SZ) return -1;
    u->rx_buf[u->rx_tail] = ch;
    u->rx_tail = (uint16_t)((u->rx_tail + 1u) % UART64_FIFO_SZ);
    u->rx_cnt++;
    u->rx_total++;
    return 0;
}

int uart64_getc(uart64_t *u, uint8_t *out) {
    if (!u || !out || u->rx_cnt == 0) return -1;
    *out = u->rx_buf[u->rx_head];
    u->rx_head = (uint16_t)((u->rx_head + 1u) % UART64_FIFO_SZ);
    u->rx_cnt--;
    return 0;
}
