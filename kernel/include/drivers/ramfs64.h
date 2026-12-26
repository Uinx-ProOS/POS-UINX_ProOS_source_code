#ifndef PROOS_DRV_RAMFS64_H
#define PROOS_DRV_RAMFS64_H

#include <stdint.h>

#define RAMFS_MAX_NODES 32
#define RAMFS_MAX_DATA  512
#define RAMFS_NAME_MAX  32

typedef enum { RAMFS_NONE = 0, RAMFS_FILE = 1, RAMFS_DIR = 2 } ramfs_type_t;

typedef struct {
    ramfs_type_t type;
    int          parent;
    char         name[RAMFS_NAME_MAX];
    uint32_t     size;
    uint8_t      data[RAMFS_MAX_DATA];
} ramfs_node_t;

typedef struct {
    ramfs_node_t nodes[RAMFS_MAX_NODES];
} ramfs64_t;

void ramfs64_init(ramfs64_t *fs);
int  ramfs64_mkdir(ramfs64_t *fs, int parent, const char *name);
int  ramfs64_create(ramfs64_t *fs, int parent, const char *name);
int  ramfs64_lookup(const ramfs64_t *fs, int parent, const char *name);
int  ramfs64_write(ramfs64_t *fs, int id, const void *src, uint32_t len);
int  ramfs64_read(const ramfs64_t *fs, int id, void *dst, uint32_t max_len);
int  ramfs64_unlink(ramfs64_t *fs, int id);

#endif
