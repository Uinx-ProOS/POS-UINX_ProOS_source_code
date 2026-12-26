#include "net3/route64.h"
#include <string.h>

void route64_init(route64_table_t *rt) {
    if (!rt) return;
    memset(rt, 0, sizeof(*rt));
}

static uint32_t pfx_mask(uint8_t p) {
    if (p == 0) return 0u;
    if (p >= 32) return 0xFFFFFFFFu;
    return 0xFFFFFFFFu << (32u - p);
}

int route64_add(route64_table_t *rt, uint32_t net, uint8_t prefix, uint32_t gw, uint32_t iface) {
    if (!rt || prefix > 32u) return -1;
    for (int i = 0; i < ROUTE64_MAX; i++) {
        if (!rt->ents[i].used) {
            rt->ents[i].used = 1;
            rt->ents[i].net = net & pfx_mask(prefix);
            rt->ents[i].prefix = prefix;
            rt->ents[i].gateway = gw;
            rt->ents[i].iface = iface;
            return 0;
        }
    }
    return -1;
}

int route64_lookup(const route64_table_t *rt, uint32_t dst_ip, uint32_t *out_gw, uint32_t *out_iface) {
    if (!rt) return -1;
    int best = -1;
    for (int i = 0; i < ROUTE64_MAX; i++) {
        const route64_ent_t *e = &rt->ents[i];
        if (!e->used) continue;
        if ((dst_ip & pfx_mask(e->prefix)) == e->net) {
            if (best < 0 || e->prefix > rt->ents[best].prefix) best = i;
        }
    }
    if (best < 0) return -1;
    if (out_gw) *out_gw = rt->ents[best].gateway;
    if (out_iface) *out_iface = rt->ents[best].iface;
    return 0;
}
