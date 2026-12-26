#ifndef PROOS_DRV_KBD64_H
#define PROOS_DRV_KBD64_H

#include <stdint.h>

typedef struct {
    uint8_t shift;
    uint8_t ctrl;
    uint8_t alt;
    uint8_t caps;
    uint8_t extended;
} kbd64_state_t;

void kbd64_init(kbd64_state_t *k);
/* Returns ASCII char (>0), 0 if modifier/release/none, or negative special key code */
int  kbd64_feed_scancode(kbd64_state_t *k, uint8_t sc);

#endif
