#ifndef PROOS_ADV_KQUEUE64_H
#define PROOS_ADV_KQUEUE64_H

#include <stdint.h>

#define KQ64_MAX 32
#define EVFILT64_READ  (-1)
#define EVFILT64_WRITE (-2)
#define EVFILT64_TIMER (-7)

typedef struct {
    int      used;
    uint64_t ident;
    int16_t  filter;
    uint16_t flags;
    int64_t  data;
    int      triggered;
} kq64_event_t;

typedef struct {
    kq64_event_t events[KQ64_MAX];
} kqueue64_t;

void kqueue64_init(kqueue64_t *kq);
int  kqueue64_register(kqueue64_t *kq, uint64_t ident, int16_t filter, uint16_t flags);
int  kqueue64_trigger(kqueue64_t *kq, uint64_t ident, int16_t filter, int64_t data);
int  kqueue64_poll(kqueue64_t *kq, kq64_event_t *out, int max_out);

#endif
