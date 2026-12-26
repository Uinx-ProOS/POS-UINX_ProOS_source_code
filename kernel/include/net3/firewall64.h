#ifndef PROOS_NET3_FIREWALL64_H
#define PROOS_NET3_FIREWALL64_H

#include <stdint.h>

#define FW64_MAX_RULES 32
#define FW64_ALLOW 1
#define FW64_DROP  0

typedef struct {
    int      used;
    int      action;
    uint8_t  proto; /* 0=any */
    uint32_t src_net;
    uint32_t src_mask;
    uint16_t dst_port; /* 0=any */
    uint64_t hits;
} fw64_rule_t;

typedef struct {
    fw64_rule_t rules[FW64_MAX_RULES];
    int         default_action;
} fw64_t;

void fw64_init(fw64_t *fw, int default_action);
int  fw64_add_rule(fw64_t *fw, int action, uint8_t proto, uint32_t src_net, uint32_t src_mask, uint16_t dst_port);
int  fw64_eval(fw64_t *fw, uint8_t proto, uint32_t src_ip, uint16_t dst_port);

#endif
