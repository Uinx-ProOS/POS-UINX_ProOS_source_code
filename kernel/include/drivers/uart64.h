#ifndef PROOS_DRV_UART64_H
#define PROOS_DRV_UART64_H

#include <stdint.h>

#define UART64_FIFO_SZ 128

typedef struct {
    uint16_t base_port;
    uint32_t baud;
    uint16_t divisor;
    uint8_t  lcr;
    uint8_t  tx_buf[UART64_FIFO_SZ];
    uint8_t  rx_buf[UART64_FIFO_SZ];
    uint16_t tx_head, tx_tail, tx_cnt;
    uint16_t rx_head, rx_tail, rx_cnt;
    uint64_t tx_total;
    uint64_t rx_total;
} uart64_t;

int  uart64_init(uart64_t *u, uint16_t port, uint32_t baud);
int  uart64_putc(uart64_t *u, uint8_t ch);
int  uart64_puts(uart64_t *u, const char *s);
int  uart64_tx_drain(uart64_t *u, uint8_t *out, uint16_t max_len);
int  uart64_rx_push(uart64_t *u, uint8_t ch);
int  uart64_getc(uart64_t *u, uint8_t *out);

#endif
