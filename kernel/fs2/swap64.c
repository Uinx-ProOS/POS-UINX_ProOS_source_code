#include "fs2/swap64.h"
#include <string.h>

int swap64_init(swap64_t *sw, uint32_t total_slots) {
    if (!sw || total_slots == 0 || total_slots > SWAP64_MAX_SLOTS) return -1;
    memset(sw, 0, sizeof(*sw));
    sw->total = total_slots;
    return 0;
}

int swap64_alloc_slot(swap64_t *sw) {
    if (!sw || sw->used >= sw->total) return -1;
    for (uint32_t i = 0; i < sw->total; i++) {
        if (!(sw->bitmap[i >> 3] & (uint8_t)(1u << (i & 7u)))) {
            sw->bitmap[i >> 3] |= (uint8_t)(1u << (i & 7u));
            sw->used++;
            sw->swaps_out++;
            return (int)i;
        }
    }
    return -1;
}

int swap64_free_slot(swap64_t *sw, int slot) {
    if (!sw || slot < 0 || (uint32_t)slot >= sw->total) return -1;
    uint32_t i = (uint32_t)slot;
    if (!(sw->bitmap[i >> 3] & (uint8_t)(1u << (i & 7u)))) return -1;
    sw->bitmap[i >> 3] &= (uint8_t)~(1u << (i & 7u));
    sw->used--;
    sw->swaps_in++;
    return 0;
}
