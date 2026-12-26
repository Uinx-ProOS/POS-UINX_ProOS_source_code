#include "drivers/ps2_mouse64.h"

void ps2_mouse_init(ps2_mouse_t *m, int32_t max_w, int32_t max_h) {
    m->x = max_w / 2;
    m->y = max_h / 2;
    m->max_w = max_w > 0 ? max_w : 1024;
    m->max_h = max_h > 0 ? max_h : 768;
    m->buttons = 0;
    m->cycle = 0;
}

int ps2_mouse_feed_byte(ps2_mouse_t *m, uint8_t b) {
    if (!m) return 0;
    if (m->cycle == 0 && !(b & 0x08u)) return 0;
    m->packet[m->cycle++] = b;
    if (m->cycle < 3) return 0;
    m->cycle = 0;

    uint8_t flags = m->packet[0];
    if (flags & 0xC0u) return 0; /* overflow */

    int32_t dx = (int32_t)m->packet[1];
    int32_t dy = (int32_t)m->packet[2];
    if (flags & 0x10u) dx -= 256;
    if (flags & 0x20u) dy -= 256;

    m->buttons = flags & 0x07u;
    m->x += dx;
    m->y -= dy;
    if (m->x < 0) m->x = 0;
    if (m->y < 0) m->y = 0;
    if (m->x >= m->max_w) m->x = m->max_w - 1;
    if (m->y >= m->max_h) m->y = m->max_h - 1;
    return 1;
}
