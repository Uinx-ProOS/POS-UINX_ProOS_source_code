#include "sys/shm64.h"
#include <string.h>

void shm64_init(shm64_table_t *t) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
}

int shm64_create(shm64_table_t *t, int key, uint32_t size, uint16_t mode) {
    if (!t || size == 0 || size > SHM64_SEG_SIZE) return -1;
    for (int i = 0; i < SHM64_MAX_SEGS; i++) {
        if (t->segs[i].in_use && t->segs[i].key == key) return i;
    }
    for (int i = 0; i < SHM64_MAX_SEGS; i++) {
        if (!t->segs[i].in_use) {
            memset(&t->segs[i], 0, sizeof(t->segs[i]));
            t->segs[i].in_use = 1;
            t->segs[i].key = key;
            t->segs[i].size = size;
            t->segs[i].mode = mode;
            return i;
        }
    }
    return -1;
}

uint8_t *shm64_attach(shm64_table_t *t, int shmid, uint32_t *out_size) {
    if (!t || shmid < 0 || shmid >= SHM64_MAX_SEGS || !t->segs[shmid].in_use) return NULL;
    t->segs[shmid].refcnt++;
    if (out_size) *out_size = t->segs[shmid].size;
    return t->segs[shmid].data;
}

int shm64_detach(shm64_table_t *t, int shmid) {
    if (!t || shmid < 0 || shmid >= SHM64_MAX_SEGS || !t->segs[shmid].in_use) return -1;
    if (t->segs[shmid].refcnt == 0) return -1;
    t->segs[shmid].refcnt--;
    return 0;
}

int shm64_remove(shm64_table_t *t, int shmid) {
    if (!t || shmid < 0 || shmid >= SHM64_MAX_SEGS || !t->segs[shmid].in_use) return -1;
    if (t->segs[shmid].refcnt != 0) return -2;
    memset(&t->segs[shmid], 0, sizeof(t->segs[shmid]));
    return 0;
}
