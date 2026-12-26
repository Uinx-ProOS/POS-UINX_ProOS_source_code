#ifndef _PROEL_RAMFS64_H
#define _PROEL_RAMFS64_H
#include <stdint.h>

#define RAMFS_MAX_NODES   64
#define RAMFS_NAME_LEN    64
#define RAMFS_MAX_BYTES   (128ULL * 1024ULL)

typedef enum {
    RAMFS_NONE = 0,
    RAMFS_FILE = 1,
    RAMFS_DIR  = 2
} RamfsType;

typedef struct {
    int       used;
    RamfsType type;
    char      name[RAMFS_NAME_LEN];
    uint8_t  *data;
    uint64_t  size;
    uint64_t  capacity;
} RamfsNode;

void       ramfs64_init(void);
int        ramfs64_create(const char *name, RamfsType type);
RamfsNode *ramfs64_find(const char *name);
int64_t    ramfs64_write(const char *name, const void *buf, uint64_t len, uint64_t off);
int64_t    ramfs64_read(const char *name, void *buf, uint64_t len, uint64_t off);
int        ramfs64_unlink(const char *name);
int        ramfs64_count(void);

#endif
