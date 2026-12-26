#include "net3/nat64.h"
#include <string.h>

void nat64_init(nat64_table_t *t, uint32_t ext_ip, uint16_t start_port) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
    t->ext_ip = ext_ip;
    t->next_port = start_port ? start_port : 40000u;
}

int nat64_translate_out(nat64_table_t *t, uint32_t int_ip, uint16_t int_port, uint16_t *out_ext_port) {
    if (!t) return -1;
    for (int i = 0; i < NAT64_MAX; i++) {
        if (t->entries[i].used && t->entries[i].int_ip == int_ip && t->entries[i].int_port == int_port) {
            if (out_ext_port) *out_ext_port = t->entries[i].ext_port;
            t->entries[i].ttl = 300;
            return 0;
        }
    }
    for (int i = 0; i < NAT64_MAX; i++) {
        if (!t->entries[i].used) {
            t->entries[i].used = 1;
            t->entries[i].int_ip = int_ip;
            t->entries[i].int_port = int_port;
            t->entries[i].ext_port = t->next_port++;
            t->entries[i].ttl = 300;
            if (out_ext_port) *out_ext_port = t->entries[i].ext_port;
            return 0;
        }
    }
    return -1;
}

int nat64_translate_in(const nat64_table_t *t, uint16_t ext_port, uint32_t *out_int_ip, uint16_t *out_int_port) {
    if (!t) return -1;
    for (int i = 0; i < NAT64_MAX; i++) {
        if (t->entries[i].used && t->entries[i].ext_port == ext_port) {
            if (out_int_ip) *out_int_ip = t->entries[i].int_ip;
            if (out_int_port) *out_int_port = t->entries[i].int_port;
            return 0;
        }
    }
    return -1;
}
