#include "runtime/plru.h"
#include <string.h>

void plru_init(plru_t *c) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
}

void plru_put(plru_t *c, uint64_t key, uint64_t val) {
    if (!c) return;
    c->clock++;
    int victim = 0;
    for (int i = 0; i < PLRU_CAP; i++) {
        if (c->slots[i].valid && c->slots[i].key == key) {
            c->slots[i].val = val;
            c->slots[i].age = c->clock;
            return;
        }
        if (!c->slots[i].valid) { victim = i; break; }
        if (c->slots[i].age < c->slots[victim].age) victim = i;
    }
    c->slots[victim].valid = 1;
    c->slots[victim].key = key;
    c->slots[victim].val = val;
    c->slots[victim].age = c->clock;
}

int plru_get(plru_t *c, uint64_t key, uint64_t *out_val) {
    if (!c) return -1;
    for (int i = 0; i < PLRU_CAP; i++) {
        if (c->slots[i].valid && c->slots[i].key == key) {
            c->slots[i].age = ++c->clock;
            if (out_val) *out_val = c->slots[i].val;
            return 0;
        }
    }
    return -1;
}
