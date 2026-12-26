#include "services/service_mgr.h"
#include <string.h>

void service_mgr_init(service_mgr_mgr_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->next_id = 1ULL;
}

static int service_mgr_find_slot(const service_mgr_mgr_t *m, uint64_t key) {
    for (size_t i = 0; i < SERVICE_MGR_MAX; i++) {
        if (m->items[i].valid && m->items[i].key == key) return (int)i;
    }
    return -1;
}

static int service_mgr_evict_lru(service_mgr_mgr_t *m) {
    int victim = -1;
    uint64_t best_ts = UINT64_MAX;
    for (size_t i = 0; i < SERVICE_MGR_MAX; i++) {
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

int service_mgr_insert(service_mgr_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name) {
    if (!m) return -1;
    m->ops_total++;
    int idx = service_mgr_find_slot(m, key);
    if (idx >= 0) {
        m->items[idx].value = value;
        m->items[idx].flags = flags;
        m->items[idx].ts = ++m->seq;
        m->items[idx].dirty = 1;
        return idx;
    }
    for (size_t i = 0; i < SERVICE_MGR_MAX; i++) {
        if (!m->items[i].valid) {
            idx = (int)i;
            break;
        }
    }
    if (idx < 0) {
        idx = service_mgr_evict_lru(m);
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

int service_mgr_lookup(service_mgr_mgr_t *m, uint64_t key, uint64_t *out_value) {
    if (!m) return -1;
    m->ops_total++;
    int idx = service_mgr_find_slot(m, key);
    if (idx < 0) {
        m->misses++;
        return -1;
    }
    m->hits++;
    m->items[idx].ts = ++m->seq;
    if (out_value) *out_value = m->items[idx].value;
    return 0;
}

int service_mgr_update(service_mgr_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags) {
    if (!m) return -1;
    m->ops_total++;
    int idx = service_mgr_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].value = new_value;
    m->items[idx].flags = flags;
    m->items[idx].ts = ++m->seq;
    m->items[idx].dirty = 1;
    return 0;
}

int service_mgr_remove(service_mgr_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    m->ops_total++;
    int idx = service_mgr_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].valid = 0;
    m->items[idx].dirty = 0;
    if (m->count > 0) m->count--;
    return 0;
}

int service_mgr_mark_dirty(service_mgr_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    int idx = service_mgr_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].dirty = 1;
    return 0;
}

size_t service_mgr_flush_dirty(service_mgr_mgr_t *m) {
    if (!m) return 0;
    size_t flushed = 0;
    for (size_t i = 0; i < SERVICE_MGR_MAX; i++) {
        if (m->items[i].valid && m->items[i].dirty) {
            m->items[i].dirty = 0;
            flushed++;
        }
    }
    return flushed;
}

size_t service_mgr_gc_oldest(service_mgr_mgr_t *m, size_t max_evict) {
    if (!m) return 0;
    size_t done = 0;
    while (done < max_evict) {
        if (service_mgr_evict_lru(m) < 0) break;
        done++;
    }
    return done;
}

size_t service_mgr_active_count(const service_mgr_mgr_t *m) {
    return m ? m->count : 0;
}

int service_mgr_validate(const service_mgr_mgr_t *m) {
    if (!m) return -1;
    size_t actual = 0;
    for (size_t i = 0; i < SERVICE_MGR_MAX; i++) {
        if (m->items[i].valid) actual++;
    }
    return actual == m->count ? 0 : -1;
}
