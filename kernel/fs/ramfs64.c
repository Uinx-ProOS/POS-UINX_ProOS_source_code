#include "../include/ramfs64.h"

static RamfsNode nodes[RAMFS_MAX_NODES];
static uint8_t   pool[RAMFS_MAX_BYTES];
static uint64_t  pool_off = 0;

static int k_streq(const char *a, const char *b) {
    while (*a && *b) { if (*a++ != *b++) return 0; }
    return *a == *b;
}
static void k_strncpy(char *dst, const char *src, uint64_t n) {
    uint64_t i = 0;
    while (i + 1 < n && src[i]) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

void ramfs64_init(void) {
    for (int i = 0; i < RAMFS_MAX_NODES; i++) nodes[i].used = 0;
    pool_off = 0;
    ramfs64_create("/", RAMFS_DIR);
    ramfs64_create("/etc", RAMFS_DIR);
    ramfs64_create("/bin", RAMFS_DIR);
}

int ramfs64_create(const char *name, RamfsType type) {
    if (!name || ramfs64_find(name)) return -1;
    for (int i = 0; i < RAMFS_MAX_NODES; i++) {
        if (!nodes[i].used) {
            nodes[i].used = 1;
            nodes[i].type = type;
            nodes[i].data = 0;
            nodes[i].size = 0;
            nodes[i].capacity = 0;
            k_strncpy(nodes[i].name, name, RAMFS_NAME_LEN);
            return i;
        }
    }
    return -1;
}

RamfsNode *ramfs64_find(const char *name) {
    if (!name) return 0;
    for (int i = 0; i < RAMFS_MAX_NODES; i++)
        if (nodes[i].used && k_streq(nodes[i].name, name)) return &nodes[i];
    return 0;
}

int64_t ramfs64_write(const char *name, const void *buf, uint64_t len, uint64_t off) {
    RamfsNode *n = ramfs64_find(name);
    if (!n || n->type != RAMFS_FILE) return -1;
    uint64_t need = off + len;
    if (need > n->capacity) {
        if (pool_off + need > RAMFS_MAX_BYTES) return -2;
        uint8_t *nd = &pool[pool_off];
        for (uint64_t i = 0; i < n->size; i++) nd[i] = n->data[i];
        n->data = nd;
        n->capacity = need;
        pool_off += need;
    }
    const uint8_t *src = (const uint8_t *)buf;
    for (uint64_t i = 0; i < len; i++) n->data[off + i] = src[i];
    if (need > n->size) n->size = need;
    return (int64_t)len;
}

int64_t ramfs64_read(const char *name, void *buf, uint64_t len, uint64_t off) {
    RamfsNode *n = ramfs64_find(name);
    if (!n || n->type != RAMFS_FILE || off >= n->size) return 0;
    uint64_t avail = n->size - off;
    if (len > avail) len = avail;
    uint8_t *dst = (uint8_t *)buf;
    for (uint64_t i = 0; i < len; i++) dst[i] = n->data[off + i];
    return (int64_t)len;
}

int ramfs64_unlink(const char *name) {
    RamfsNode *n = ramfs64_find(name);
    if (!n) return -1;
    n->used = 0;
    return 0;
}

int ramfs64_count(void) {
    int c = 0;
    for (int i = 0; i < RAMFS_MAX_NODES; i++) if (nodes[i].used) c++;
    return c;
}
