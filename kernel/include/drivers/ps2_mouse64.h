#ifndef PROOS_PS2_MOUSE64_H
#define PROOS_PS2_MOUSE64_H

#include <stdint.h>

#define MOUSE_BTN_LEFT   0x01u
#define MOUSE_BTN_RIGHT  0x02u
#define MOUSE_BTN_MIDDLE 0x04u

typedef struct {
    int32_t x, y;
    int32_t max_w, max_h;
    uint8_t buttons;
    uint8_t packet[3];
    uint8_t cycle;
} ps2_mouse_t;

void ps2_mouse_init(ps2_mouse_t *m, int32_t max_w, int32_t max_h);
int  ps2_mouse_feed_byte(ps2_mouse_t *m, uint8_t b);

#endif
