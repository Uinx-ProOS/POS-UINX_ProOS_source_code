#include "fs2/ext4_extent.h"
#include <string.h>

void ext4_ext_init(ext4_ext_tree_t *t) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
}

int ext4_ext_insert(ext4_ext_tree_t *t, uint32_t lblk, uint16_t len, uint64_t pblk) {
    if (!t || len == 0 || t->count >= EXT4_EXTENT_MAX) return -1;
    t->ents[t->count].ee_block = lblk;
    t->ents[t->count].ee_len = len;
    t->ents[t->count].ee_start = pblk;
    t->count++;
    return 0;
}

int ext4_ext_lookup(const ext4_ext_tree_t *t, uint32_t lblk, uint64_t *out_pblk) {
    if (!t) return -1;
    for (int i = 0; i < t->count; i++) {
        const ext4_extent_t *e = &t->ents[i];
        if (lblk >= e->ee_block && lblk < e->ee_block + e->ee_len) {
            if (out_pblk) *out_pblk = e->ee_start + (uint64_t)(lblk - e->ee_block);
            return 0;
        }
    }
    return -1;
}
