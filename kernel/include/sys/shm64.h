#ifndef PROOS_SYS_SHM64_H
#define PROOS_SYS_SHM64_H

#include <stdint.h>
#include <stddef.h>

#define SHM64_MAX_SEGS 16
#define SHM64_SEG_SIZE 1024u

typedef struct {
    int      in_use;
    int      key;
    uint16_t mode;
    uint32_t size;
    uint32_t refcnt;
    uint8_t  data[SHM64_SEG_SIZE];
} shm64_seg_t;

typedef struct {
    shm64_seg_t segs[SHM64_MAX_SEGS];
} shm64_table_t;

void     shm64_init(shm64_table_t *t);
int      shm64_create(shm64_table_t *t, int key, uint32_t size, uint16_t mode);
uint8_t *shm64_attach(shm64_table_t *t, int shmid, uint32_t *out_size);
int      shm64_detach(shm64_table_t *t, int shmid);
int      shm64_remove(shm64_table_t *t, int shmid);

#endif
