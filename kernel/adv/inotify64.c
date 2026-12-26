#include "adv/inotify64.h"
#include <string.h>

void inotify64_init(inotify64_t *in) {
    if (!in) return;
    memset(in, 0, sizeof(*in));
    in->next_wd = 1;
}

int inotify64_add_watch(inotify64_t *in, const char *path, uint32_t mask) {
    if (!in || !path) return -1;
    for (int i = 0; i < IN64_MAX_WATCHES; i++) {
        if (!in->watches[i].used) {
            in->watches[i].used = 1;
            in->watches[i].wd = in->next_wd++;
            in->watches[i].mask = mask;
            size_t n = strlen(path);
            if (n >= sizeof(in->watches[i].path)) n = sizeof(in->watches[i].path) - 1u;
            memcpy(in->watches[i].path, path, n);
            in->watches[i].path[n] = '\0';
            return in->watches[i].wd;
        }
    }
    return -1;
}

void inotify64_emit(inotify64_t *in, const char *path, uint32_t mask, const char *name) {
    if (!in || !path) return;
    for (int i = 0; i < IN64_MAX_WATCHES; i++) {
        if (in->watches[i].used && strcmp(in->watches[i].path, path) == 0 && (in->watches[i].mask & mask)) {
            if (in->ev_cnt >= IN64_MAX_EVENTS) return;
            in64_event_t *ev = &in->events[in->ev_tail];
            ev->wd = in->watches[i].wd;
            ev->mask = mask;
            ev->name[0] = '\0';
            if (name) {
                size_t n = strlen(name);
                if (n >= sizeof(ev->name)) n = sizeof(ev->name) - 1u;
                memcpy(ev->name, name, n);
                ev->name[n] = '\0';
            }
            in->ev_tail = (in->ev_tail + 1) % IN64_MAX_EVENTS;
            in->ev_cnt++;
        }
    }
}

int inotify64_pop(inotify64_t *in, in64_event_t *out) {
    if (!in || !out || in->ev_cnt <= 0) return -1;
    *out = in->events[in->ev_head];
    in->ev_head = (in->ev_head + 1) % IN64_MAX_EVENTS;
    in->ev_cnt--;
    return 0;
}
