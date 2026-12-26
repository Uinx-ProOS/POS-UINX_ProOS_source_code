#include "boot2/initramfs_cpio.h"
#include <string.h>

void initramfs_cpio_init(initramfs_cpio_mgr_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->next_id = 1ULL;
}

static int initramfs_cpio_find_slot(const initramfs_cpio_mgr_t *m, uint64_t key) {
    for (size_t i = 0; i < INITRAMFS_CPIO_MAX; i++) {
        if (m->items[i].valid && m->items[i].key == key) return (int)i;
    }
    return -1;
}

static int initramfs_cpio_evict_lru(initramfs_cpio_mgr_t *m) {
    int victim = -1;
    uint64_t best_ts = UINT64_MAX;
    for (size_t i = 0; i < INITRAMFS_CPIO_MAX; i++) {
        if (m->items[i].valid && m->items[i].refcnt == 0 && m->items[i].ts < best_ts) {
            best_ts = m->items[i].ts;
            victim = (int)i;
        }
    }
    if (victim >= 0) {
        m->items[victim].valid = 0;
        m->items[victim].dirty = 0;
        if (m->count > 0) m->count--;
        m->evictions++;
    }
    return victim;
}

int initramfs_cpio_insert(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name) {
    if (!m) return -1;
    m->ops_total++;
    int idx = initramfs_cpio_find_slot(m, key);
    if (idx >= 0) {
        m->items[idx].value = value;
        m->items[idx].flags = flags;
        m->items[idx].ts = ++m->seq;
        m->items[idx].dirty = 1;
        return idx;
    }
    for (size_t i = 0; i < INITRAMFS_CPIO_MAX; i++) {
        if (!m->items[i].valid) {
            idx = (int)i;
            break;
        }
    }
    if (idx < 0) {
        idx = initramfs_cpio_evict_lru(m);
        if (idx < 0) return -1;
    }
    memset(&m->items[idx], 0, sizeof(m->items[idx]));
    m->items[idx].id = m->next_id++;
    m->items[idx].key = key;
    m->items[idx].value = value;
    m->items[idx].flags = flags;
    m->items[idx].ts = ++m->seq;
    m->items[idx].valid = 1;
    m->items[idx].dirty = 1;
    if (name) {
        size_t n = strlen(name);
        if (n > 31) n = 31;
        memcpy(m->items[idx].name, name, n);
        m->items[idx].name[n] = '\0';
    }
    m->count++;
    return idx;
}

int initramfs_cpio_lookup(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t *out_value) {
    if (!m) return -1;
    m->ops_total++;
    int idx = initramfs_cpio_find_slot(m, key);
    if (idx < 0) {
        m->misses++;
        return -1;
    }
    m->hits++;
    m->items[idx].ts = ++m->seq;
    if (out_value) *out_value = m->items[idx].value;
    return 0;
}

int initramfs_cpio_update(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags) {
    if (!m) return -1;
    m->ops_total++;
    int idx = initramfs_cpio_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].value = new_value;
    m->items[idx].flags = flags;
    m->items[idx].ts = ++m->seq;
    m->items[idx].dirty = 1;
    return 0;
}

int initramfs_cpio_remove(initramfs_cpio_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    m->ops_total++;
    int idx = initramfs_cpio_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].valid = 0;
    m->items[idx].dirty = 0;
    if (m->count > 0) m->count--;
    return 0;
}

int initramfs_cpio_mark_dirty(initramfs_cpio_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    int idx = initramfs_cpio_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].dirty = 1;
    return 0;
}

size_t initramfs_cpio_flush_dirty(initramfs_cpio_mgr_t *m) {
    if (!m) return 0;
    size_t flushed = 0;
    for (size_t i = 0; i < INITRAMFS_CPIO_MAX; i++) {
        if (m->items[i].valid && m->items[i].dirty) {
            m->items[i].dirty = 0;
            flushed++;
        }
    }
    return flushed;
}

size_t initramfs_cpio_gc_oldest(initramfs_cpio_mgr_t *m, size_t max_evict) {
    if (!m) return 0;
    size_t done = 0;
    while (done < max_evict) {
        if (initramfs_cpio_evict_lru(m) < 0) break;
        done++;
    }
    return done;
}

size_t initramfs_cpio_active_count(const initramfs_cpio_mgr_t *m) {
    return m ? m->count : 0;
}

int initramfs_cpio_validate(const initramfs_cpio_mgr_t *m) {
    if (!m) return -1;
    size_t actual = 0;
    for (size_t i = 0; i < INITRAMFS_CPIO_MAX; i++) {
        if (m->items[i].valid) actual++;
    }
    return actual == m->count ? 0 : -1;
}
