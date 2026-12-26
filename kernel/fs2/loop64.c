#include "fs2/loop64.h"
#include <string.h>

void loop64_init(loop64_mgr_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
}

int loop64_attach(loop64_mgr_t *m, const char *path, uint64_t offset, uint64_t size, int ro) {
    if (!m || !path || size == 0) return -1;
    for (int i = 0; i < LOOP64_MAX; i++) {
        if (!m->devs[i].attached) {
            m->devs[i].attached = 1;
            m->devs[i].readonly = ro ? 1 : 0;
            m->devs[i].offset = offset;
            m->devs[i].size = size;
            size_t n = strlen(path);
            if (n >= sizeof(m->devs[i].backing)) n = sizeof(m->devs[i].backing) - 1u;
            memcpy(m->devs[i].backing, path, n);
            m->devs[i].backing[n] = '\0';
            return i;
        }
    }
    return -1;
}

int loop64_detach(loop64_mgr_t *m, int id) {
    if (!m || id < 0 || id >= LOOP64_MAX || !m->devs[id].attached) return -1;
    memset(&m->devs[id], 0, sizeof(m->devs[id]));
    return 0;
}
