#include "sysd/init_rc.h"
#include <string.h>

void init_rc_init(init_rc_t *rc) {
    if (!rc) return;
    memset(rc, 0, sizeof(*rc));
}

int init_rc_register(init_rc_t *rc, const char *name, int dep_idx) {
    if (!rc || !name || rc->count >= INIT_MAX_UNITS) return -1;
    int id = rc->count++;
    init_unit_t *u = &rc->units[id];
    memset(u, 0, sizeof(*u));
    u->used = 1;
    u->dep_idx = dep_idx;
    u->state = SVC_STOPPED;
    size_t n = strlen(name);
    if (n >= sizeof(u->name)) n = sizeof(u->name) - 1u;
    memcpy(u->name, name, n);
    u->name[n] = '\0';
    return id;
}

int init_rc_start(init_rc_t *rc, int idx) {
    if (!rc || idx < 0 || idx >= rc->count) return -1;
    init_unit_t *u = &rc->units[idx];
    if (u->state == SVC_RUNNING) return 0;
    if (u->dep_idx >= 0) {
        if (init_rc_start(rc, u->dep_idx) != 0) { u->state = SVC_FAILED; return -1; }
    }
    u->state = SVC_RUNNING;
    return 0;
}

int init_rc_running_count(const init_rc_t *rc) {
    if (!rc) return 0;
    int c = 0;
    for (int i = 0; i < rc->count; i++) if (rc->units[i].state == SVC_RUNNING) c++;
    return c;
}
