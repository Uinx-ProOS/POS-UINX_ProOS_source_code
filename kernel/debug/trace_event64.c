#include "debug/trace_event64.h"
#include <string.h>

void trace_event64_init(trace_event64_mgr_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->next_id = 1ULL;
}

static int trace_event64_find_slot(const trace_event64_mgr_t *m, uint64_t key) {
    for (size_t i = 0; i < TRACE_EVENT64_MAX; i++) {
        if (m->items[i].valid && m->items[i].key == key) return (int)i;
    }
    return -1;
}

static int trace_event64_evict_lru(trace_event64_mgr_t *m) {
    int victim = -1;
    uint64_t best_ts = UINT64_MAX;
    for (size_t i = 0; i < TRACE_EVENT64_MAX; i++) {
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

int trace_event64_insert(trace_event64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name) {
    if (!m) return -1;
    m->ops_total++;
    int idx = trace_event64_find_slot(m, key);
    if (idx >= 0) {
        m->items[idx].value = value;
        m->items[idx].flags = flags;
        m->items[idx].ts = ++m->seq;
        m->items[idx].dirty = 1;
        return idx;
    }
    for (size_t i = 0; i < TRACE_EVENT64_MAX; i++) {
        if (!m->items[i].valid) {
            idx = (int)i;
            break;
        }
    }
    if (idx < 0) {
        idx = trace_event64_evict_lru(m);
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

int trace_event64_lookup(trace_event64_mgr_t *m, uint64_t key, uint64_t *out_value) {
    if (!m) return -1;
    m->ops_total++;
    int idx = trace_event64_find_slot(m, key);
    if (idx < 0) {
        m->misses++;
        return -1;
    }
    m->hits++;
    m->items[idx].ts = ++m->seq;
    if (out_value) *out_value = m->items[idx].value;
    return 0;
}

int trace_event64_update(trace_event64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags) {
    if (!m) return -1;
    m->ops_total++;
    int idx = trace_event64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].value = new_value;
    m->items[idx].flags = flags;
    m->items[idx].ts = ++m->seq;
    m->items[idx].dirty = 1;
    return 0;
}

int trace_event64_remove(trace_event64_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    m->ops_total++;
    int idx = trace_event64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].valid = 0;
    m->items[idx].dirty = 0;
    if (m->count > 0) m->count--;
    return 0;
}

int trace_event64_mark_dirty(trace_event64_mgr_t *m, uint64_t key) {
    if (!m) return -1;
    int idx = trace_event64_find_slot(m, key);
    if (idx < 0) return -1;
    m->items[idx].dirty = 1;
    return 0;
}

size_t trace_event64_flush_dirty(trace_event64_mgr_t *m) {
    if (!m) return 0;
    size_t flushed = 0;
    for (size_t i = 0; i < TRACE_EVENT64_MAX; i++) {
        if (m->items[i].valid && m->items[i].dirty) {
            m->items[i].dirty = 0;
            flushed++;
        }
    }
    return flushed;
}

size_t trace_event64_gc_oldest(trace_event64_mgr_t *m, size_t max_evict) {
    if (!m) return 0;
    size_t done = 0;
    while (done < max_evict) {
        if (trace_event64_evict_lru(m) < 0) break;
        done++;
    }
    return done;
}

size_t trace_event64_active_count(const trace_event64_mgr_t *m) {
    return m ? m->count : 0;
}

int trace_event64_validate(const trace_event64_mgr_t *m) {
    if (!m) return -1;
    size_t actual = 0;
    for (size_t i = 0; i < TRACE_EVENT64_MAX; i++) {
        if (m->items[i].valid) actual++;
    }
    return actual == m->count ? 0 : -1;
}
