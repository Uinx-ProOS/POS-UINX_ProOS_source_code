#include "pvem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void pvem_uart_init(pvem_uart_t *u, int echo_stdout) {
    if (!u) return;
    memset(u, 0, sizeof(*u));
    u->echo_stdout = echo_stdout;
}

void pvem_port_out8(pvem_vm_t *vm, uint16_t port, uint8_t val) {
    if (!vm) return;
    if (port == PVEM_UART_PORT) {
        if (vm->uart.out_len + 1u < sizeof(vm->uart.out_buf)) {
            vm->uart.out_buf[vm->uart.out_len++] = val;
            vm->uart.out_buf[vm->uart.out_len] = '\0';
        }
        vm->uart.tx_bytes++;
        if (vm->uart.echo_stdout) {
            putchar((int)val);
            fflush(stdout);
        }
    } else if (port == PVEM_PORT_EXIT) {
        vm->exit_code = (int)val;
        vm->halted = 1;
    }
}

uint8_t pvem_port_in8(pvem_vm_t *vm, uint16_t port) {
    if (!vm) return 0;
    if (port == PVEM_UART_LSR) {
        uint8_t lsr = 0x60u; /* TX ready */
        if (vm->uart.in_head != vm->uart.in_tail) lsr |= 0x01u;
        return lsr;
    }
    if (port == PVEM_UART_PORT) {
        if (vm->uart.in_head == vm->uart.in_tail) return 0;
        uint8_t b = vm->uart.in_buf[vm->uart.in_head];
        vm->uart.in_head = (vm->uart.in_head + 1u) % sizeof(vm->uart.in_buf);
        return b;
    }
    return 0;
}

int pvem_disk_init(pvem_disk_t *d, uint32_t sectors) {
    if (!d || sectors == 0) return -1;
    memset(d, 0, sizeof(*d));
    d->data = (uint8_t *)calloc(sectors, PVEM_SECTOR_SIZE);
    if (!d->data) return -1;
    d->sectors = sectors;
    return 0;
}

void pvem_disk_free(pvem_disk_t *d) {
    if (!d) return;
    free(d->data);
    d->data = NULL;
    d->sectors = 0;
}

int pvem_disk_read(pvem_disk_t *d, uint32_t lba, uint8_t out[PVEM_SECTOR_SIZE]) {
    if (!d || !d->data || !out || lba >= d->sectors) return -1;
    memcpy(out, d->data + (size_t)lba * PVEM_SECTOR_SIZE, PVEM_SECTOR_SIZE);
    d->reads++;
    return 0;
}

int pvem_disk_write(pvem_disk_t *d, uint32_t lba, const uint8_t in[PVEM_SECTOR_SIZE]) {
    if (!d || !d->data || !in || lba >= d->sectors) return -1;
    memcpy(d->data + (size_t)lba * PVEM_SECTOR_SIZE, in, PVEM_SECTOR_SIZE);
    d->writes++;
    return 0;
}
