#ifndef PROOS_NET3_NAT64_H
#define PROOS_NET3_NAT64_H

#include <stdint.h>

#define NAT64_MAX 32

typedef struct {
    int      used;
    uint32_t int_ip;
    uint16_t int_port;
    uint16_t ext_port;
    uint32_t ttl;
} nat64_entry_t;

typedef struct {
    nat64_entry_t entries[NAT64_MAX];
    uint32_t      ext_ip;
    uint16_t      next_port;
} nat64_table_t;

void nat64_init(nat64_table_t *t, uint32_t ext_ip, uint16_t start_port);
int  nat64_translate_out(nat64_table_t *t, uint32_t int_ip, uint16_t int_port, uint16_t *out_ext_port);
int  nat64_translate_in(const nat64_table_t *t, uint16_t ext_port, uint32_t *out_int_ip, uint16_t *out_int_port);

#endif
