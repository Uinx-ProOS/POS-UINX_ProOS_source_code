#include "drivers/ramfs64.h"
#include <string.h>

void ramfs64_init(ramfs64_t *fs) {
    if (!fs) return;
    memset(fs, 0, sizeof(*fs));
    fs->nodes[0].type = RAMFS_DIR;
    fs->nodes[0].parent = 0;
    fs->nodes[0].name[0] = '/';
    fs->nodes[0].name[1] = '\0';
}

static int alloc_node(ramfs64_t *fs, int parent, const char *name, ramfs_type_t t) {
    if (!fs || !name || parent < 0 || parent >= RAMFS_MAX_NODES) return -1;
    if (fs->nodes[parent].type != RAMFS_DIR) return -1;
    if (ramfs64_lookup(fs, parent, name) >= 0) return -1;
    for (int i = 1; i < RAMFS_MAX_NODES; i++) {
        if (fs->nodes[i].type == RAMFS_NONE) {
            ramfs_node_t *n = &fs->nodes[i];
            memset(n, 0, sizeof(*n));
            n->type = t;
            n->parent = parent;
            size_t len = strlen(name);
            if (len >= RAMFS_NAME_MAX) len = RAMFS_NAME_MAX - 1u;
            memcpy(n->name, name, len);
            n->name[len] = '\0';
            return i;
        }
    }
    return -1;
}

int ramfs64_mkdir(ramfs64_t *fs, int parent, const char *name) {
    return alloc_node(fs, parent, name, RAMFS_DIR);
}

int ramfs64_create(ramfs64_t *fs, int parent, const char *name) {
    return alloc_node(fs, parent, name, RAMFS_FILE);
}

int ramfs64_lookup(const ramfs64_t *fs, int parent, const char *name) {
    if (!fs || !name) return -1;
    for (int i = 1; i < RAMFS_MAX_NODES; i++) {
        if (fs->nodes[i].type != RAMFS_NONE &&
            fs->nodes[i].parent == parent &&
            strcmp(fs->nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int ramfs64_write(ramfs64_t *fs, int id, const void *src, uint32_t len) {
    if (!fs || id <= 0 || id >= RAMFS_MAX_NODES || fs->nodes[id].type != RAMFS_FILE) return -1;
    if (len > RAMFS_MAX_DATA) len = RAMFS_MAX_DATA;
    if (src && len) memcpy(fs->nodes[id].data, src, len);
    fs->nodes[id].size = len;
    return (int)len;
}

int ramfs64_read(const ramfs64_t *fs, int id, void *dst, uint32_t max_len) {
    if (!fs || id <= 0 || id >= RAMFS_MAX_NODES || fs->nodes[id].type != RAMFS_FILE) return -1;
    uint32_t n = fs->nodes[id].size < max_len ? fs->nodes[id].size : max_len;
    if (dst && n) memcpy(dst, fs->nodes[id].data, n);
    return (int)n;
}

int ramfs64_unlink(ramfs64_t *fs, int id) {
    if (!fs || id <= 0 || id >= RAMFS_MAX_NODES || fs->nodes[id].type == RAMFS_NONE) return -1;
    fs->nodes[id].type = RAMFS_NONE;
    fs->nodes[id].size = 0;
    return 0;
}
