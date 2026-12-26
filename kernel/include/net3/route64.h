#ifndef PROOS_NET3_ROUTE64_H
#define PROOS_NET3_ROUTE64_H

#include <stdint.h>

#define ROUTE64_MAX 32

typedef struct {
    int      used;
    uint32_t net;
    uint8_t  prefix;
    uint32_t gateway;
    uint32_t iface;
} route64_ent_t;

typedef struct {
    route64_ent_t ents[ROUTE64_MAX];
} route64_table_t;

void route64_init(route64_table_t *rt);
int  route64_add(route64_table_t *rt, uint32_t net, uint8_t prefix, uint32_t gw, uint32_t iface);
int  route64_lookup(const route64_table_t *rt, uint32_t dst_ip, uint32_t *out_gw, uint32_t *out_iface);

#endif
