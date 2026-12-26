#include "net3/firewall64.h"
#include <string.h>

void fw64_init(fw64_t *fw, int default_action) {
    if (!fw) return;
    memset(fw, 0, sizeof(*fw));
    fw->default_action = default_action ? FW64_ALLOW : FW64_DROP;
}

int fw64_add_rule(fw64_t *fw, int action, uint8_t proto, uint32_t src_net, uint32_t src_mask, uint16_t dst_port) {
    if (!fw) return -1;
    for (int i = 0; i < FW64_MAX_RULES; i++) {
        if (!fw->rules[i].used) {
            fw->rules[i].used = 1;
            fw->rules[i].action = action ? FW64_ALLOW : FW64_DROP;
            fw->rules[i].proto = proto;
            fw->rules[i].src_net = src_net & src_mask;
            fw->rules[i].src_mask = src_mask;
            fw->rules[i].dst_port = dst_port;
            fw->rules[i].hits = 0;
            return i;
        }
    }
    return -1;
}

int fw64_eval(fw64_t *fw, uint8_t proto, uint32_t src_ip, uint16_t dst_port) {
    if (!fw) return FW64_DROP;
    for (int i = 0; i < FW64_MAX_RULES; i++) {
        fw64_rule_t *r = &fw->rules[i];
        if (!r->used) continue;
        if (r->proto != 0 && r->proto != proto) continue;
        if ((src_ip & r->src_mask) != r->src_net) continue;
        if (r->dst_port != 0 && r->dst_port != dst_port) continue;
        r->hits++;
        return r->action;
    }
    return fw->default_action;
}
