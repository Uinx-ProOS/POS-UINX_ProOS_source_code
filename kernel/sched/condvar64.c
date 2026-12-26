#include "sched/condvar64.h"
#include <string.h>

void condvar64_init(condvar64_mgr_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->next_id = 1ULL;
}

static int condvar64_find_slot(const condvar64_mgr_t *m, uint64_t key) {
    for (size_t i = 0; i < CONDVAR64_MAX; i++) {
        if (m->items[i].valid && m->items[i].key == key) return (int)i;
    }
    return -1;
}

static int condvar64_evict_lru(condvar64_mgr_t *m) {
    int victim = -1;
    uint64_t best_ts = UINT64_MAX;
    for (size_t i = 0; i < CONDVAR64_MAX; i++) {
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

int condvar64_insert(condvar64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name) {
    if (!m) return -1;
    m->ops_total++;
    int idx = condvar64_find_slot(m, key);
    if (idx >= 0) {
        m->items[idx].value = value;
        m->items[idx].flags = flags;
        m->items[idx].ts = ++m->seq;
        m->items[idx].dirty = 1;
        return idx;
    }
    for (size_t i = 0; i < CONDVAR64_MAX; i++) {
        if (!m->items[i].valid) {
            idx = (int)i;
            break;
        }
    }
    if (idx < 0) {
        idx = condvar64_evict_lru(m);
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

int condvar64_lookup(condvar64_mgr_t *m, uint64_t key, uint64_t *out_value) {
    if (!m) return -1;
    m->ops_total++;
    int idx = condvar64_find_slot(m, key);
    if (idx < 0) {
        m->misses++;
        return -1;
    }
    m->hits++;
    m->items[idx].ts = ++m->seq;
    if (out_value) *out_value = m->items[idx].value;
    return 0;
}

int condvar64_update(condvar64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags) {
    if (!m) return -1;
    m->ops_total++;
    int idx = condvar64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].value = new_value;
    m->items[idx].flags = flags;
    m->items[idx].ts = ++m->seq;
    m->items[idx].dirty = 1;
    return 0;
}

int condvar64_remove(condvar64_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    m->ops_total++;
    int idx = condvar64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].valid = 0;
    m->items[idx].dirty = 0;
    if (m->count > 0) m->count--;
    return 0;
}

int condvar64_mark_dirty(condvar64_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    int idx = condvar64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].dirty = 1;
    return 0;
}

size_t condvar64_flush_dirty(condvar64_mgr_t *m) {
    if (!m) return 0;
    size_t flushed = 0;
    for (size_t i = 0; i < CONDVAR64_MAX; i++) {
        if (m->items[i].valid && m->items[i].dirty) {
            m->items[i].dirty = 0;
            flushed++;
        }
    }
    return flushed;
}

size_t condvar64_gc_oldest(condvar64_mgr_t *m, size_t max_evict) {
    if (!m) return 0;
    size_t done = 0;
    while (done < max_evict) {
        if (condvar64_evict_lru(m) < 0) break;
        done++;
    }
    return done;
}

size_t condvar64_active_count(const condvar64_mgr_t *m) {
    return m ? m->count : 0;
}

int condvar64_validate(const condvar64_mgr_t *m) {
    if (!m) return -1;
    size_t actual = 0;
    for (size_t i = 0; i < CONDVAR64_MAX; i++) {
        if (m->items[i].valid) actual++;
    }
    return actual == m->count ? 0 : -1;
}
