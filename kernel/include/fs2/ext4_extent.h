#ifndef PROOS_FS2_EXT4_EXTENT_H
#define PROOS_FS2_EXT4_EXTENT_H

#include <stdint.h>

#define EXT4_EXTENT_MAX 16

typedef struct {
    uint32_t ee_block;
    uint16_t ee_len;
    uint64_t ee_start;
} ext4_extent_t;

typedef struct {
    ext4_extent_t ents[EXT4_EXTENT_MAX];
    int           count;
} ext4_ext_tree_t;

void ext4_ext_init(ext4_ext_tree_t *t);
int  ext4_ext_insert(ext4_ext_tree_t *t, uint32_t lblk, uint16_t len, uint64_t pblk);
int  ext4_ext_lookup(const ext4_ext_tree_t *t, uint32_t lblk, uint64_t *out_pblk);

#endif
