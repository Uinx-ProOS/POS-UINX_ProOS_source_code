#ifndef PROOS_ENV_FD_LOG_H
#define PROOS_ENV_FD_LOG_H

#include <stdint.h>

#define ENV_MAX_VARS   32
#define FD_TABLE_MAX   32
#define KLOG_MAX_LINES 32

#define KLOG_INFO  1
#define KLOG_WARN  2
#define KLOG_ERR   3

typedef struct {
    char key[32];
    char val[96];
    int  used;
} env_var_t;

typedef struct {
    env_var_t vars[ENV_MAX_VARS];
} env_table_t;

typedef struct {
    int      used;
    int      obj_id;
    uint32_t flags;
    int      refcount;
} fd_slot_t;

typedef struct {
    fd_slot_t slots[FD_TABLE_MAX];
} fd_table_t;

typedef struct {
    uint32_t seq;
    int      level;
    char     msg[96];
} klog_entry_t;

typedef struct {
    klog_entry_t entries[KLOG_MAX_LINES];
    uint32_t     next_seq;
    uint32_t     count;
} klog_ring_t;

void        env_init(env_table_t *t);
int         env_set(env_table_t *t, const char *key, const char *val);
const char *env_get(const env_table_t *t, const char *key);
int         env_unset(env_table_t *t, const char *key);

void fdt_init(fd_table_t *fdt);
int  fdt_alloc(fd_table_t *fdt, int obj_id, uint32_t flags);
int  fdt_dup(fd_table_t *fdt, int oldfd);
int  fdt_dup2(fd_table_t *fdt, int oldfd, int newfd);
int  fdt_close(fd_table_t *fdt, int fd);

void klog_init(klog_ring_t *r);
void klog_write(klog_ring_t *r, int level, const char *msg);
const klog_entry_t *klog_get(const klog_ring_t *r, uint32_t index);

#endif
