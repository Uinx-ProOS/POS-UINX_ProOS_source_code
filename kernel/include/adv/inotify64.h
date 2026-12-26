#ifndef PROOS_ADV_INOTIFY64_H
#define PROOS_ADV_INOTIFY64_H

#include <stdint.h>

#define IN64_CREATE 0x01u
#define IN64_MODIFY 0x02u
#define IN64_DELETE 0x04u
#define IN64_RENAME 0x08u

#define IN64_MAX_WATCHES 16
#define IN64_MAX_EVENTS  32

typedef struct {
    int      used;
    int      wd;
    uint32_t mask;
    char     path[48];
} in64_watch_t;

typedef struct {
    int      wd;
    uint32_t mask;
    char     name[32];
} in64_event_t;

typedef struct {
    in64_watch_t watches[IN64_MAX_WATCHES];
    in64_event_t events[IN64_MAX_EVENTS];
    int          ev_head, ev_tail, ev_cnt;
    int          next_wd;
} inotify64_t;

void inotify64_init(inotify64_t *in);
int  inotify64_add_watch(inotify64_t *in, const char *path, uint32_t mask);
void inotify64_emit(inotify64_t *in, const char *path, uint32_t mask, const char *name);
int  inotify64_pop(inotify64_t *in, in64_event_t *out);

#endif
