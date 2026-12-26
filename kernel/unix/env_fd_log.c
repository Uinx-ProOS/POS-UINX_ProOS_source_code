#include "unix/env_fd_log.h"

static int u_streq(const char *a, const char *b) {
    while (*a && *b) { if (*a != *b) return 0; a++; b++; }
    return *a == *b;
}

static void u_strcpy(char *dst, const char *src, int max_len) {
    int i = 0;
    while (src && src[i] && i + 1 < max_len) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

void env_init(env_table_t *t) {
    for (int i = 0; i < ENV_MAX_VARS; i++) t->vars[i].used = 0;
}

int env_set(env_table_t *t, const char *key, const char *val) {
    if (!t || !key || !val) return -1;
    for (int i = 0; i < ENV_MAX_VARS; i++) {
        if (t->vars[i].used && u_streq(t->vars[i].key, key)) {
            u_strcpy(t->vars[i].val, val, (int)sizeof(t->vars[i].val));
            return 0;
        }
    }
    for (int i = 0; i < ENV_MAX_VARS; i++) {
        if (!t->vars[i].used) {
            u_strcpy(t->vars[i].key, key, (int)sizeof(t->vars[i].key));
            u_strcpy(t->vars[i].val, val, (int)sizeof(t->vars[i].val));
            t->vars[i].used = 1;
            return 0;
        }
    }
    return -2;
}

const char *env_get(const env_table_t *t, const char *key) {
    if (!t || !key) return 0;
    for (int i = 0; i < ENV_MAX_VARS; i++) {
        if (t->vars[i].used && u_streq(t->vars[i].key, key)) return t->vars[i].val;
    }
    return 0;
}

int env_unset(env_table_t *t, const char *key) {
    if (!t || !key) return -1;
    for (int i = 0; i < ENV_MAX_VARS; i++) {
        if (t->vars[i].used && u_streq(t->vars[i].key, key)) {
            t->vars[i].used = 0;
            return 0;
        }
    }
    return -1;
}

void fdt_init(fd_table_t *fdt) {
    for (int i = 0; i < FD_TABLE_MAX; i++) {
        fdt->slots[i].used = 0;
        fdt->slots[i].obj_id = -1;
        fdt->slots[i].flags = 0;
        fdt->slots[i].refcount = 0;
    }
}

int fdt_alloc(fd_table_t *fdt, int obj_id, uint32_t flags) {
    for (int i = 0; i < FD_TABLE_MAX; i++) {
        if (!fdt->slots[i].used) {
            fdt->slots[i].used = 1;
            fdt->slots[i].obj_id = obj_id;
            fdt->slots[i].flags = flags;
            fdt->slots[i].refcount = 1;
            return i;
        }
    }
    return -1;
}

int fdt_dup(fd_table_t *fdt, int oldfd) {
    if (oldfd < 0 || oldfd >= FD_TABLE_MAX || !fdt->slots[oldfd].used) return -1;
    int nfd = fdt_alloc(fdt, fdt->slots[oldfd].obj_id, fdt->slots[oldfd].flags);
    if (nfd >= 0) fdt->slots[oldfd].refcount++;
    return nfd;
}

int fdt_dup2(fd_table_t *fdt, int oldfd, int newfd) {
    if (oldfd < 0 || oldfd >= FD_TABLE_MAX || !fdt->slots[oldfd].used) return -1;
    if (newfd < 0 || newfd >= FD_TABLE_MAX) return -1;
    if (oldfd == newfd) return newfd;
    if (fdt->slots[newfd].used) fdt_close(fdt, newfd);
    fdt->slots[newfd] = fdt->slots[oldfd];
    fdt->slots[newfd].refcount = 1;
    return newfd;
}

int fdt_close(fd_table_t *fdt, int fd) {
    if (fd < 0 || fd >= FD_TABLE_MAX || !fdt->slots[fd].used) return -1;
    fdt->slots[fd].used = 0;
    fdt->slots[fd].obj_id = -1;
    fdt->slots[fd].refcount = 0;
    return 0;
}

void klog_init(klog_ring_t *r) {
    r->next_seq = 1;
    r->count = 0;
}

void klog_write(klog_ring_t *r, int level, const char *msg) {
    if (!r || !msg) return;
    uint32_t idx = (r->next_seq - 1u) % KLOG_MAX_LINES;
    r->entries[idx].seq = r->next_seq++;
    r->entries[idx].level = level;
    u_strcpy(r->entries[idx].msg, msg, (int)sizeof(r->entries[idx].msg));
    if (r->count < KLOG_MAX_LINES) r->count++;
}

const klog_entry_t *klog_get(const klog_ring_t *r, uint32_t index) {
    if (!r || index >= r->count) return 0;
    uint32_t oldest = (r->next_seq - 1u) - r->count;
    return &r->entries[(oldest + index) % KLOG_MAX_LINES];
}
