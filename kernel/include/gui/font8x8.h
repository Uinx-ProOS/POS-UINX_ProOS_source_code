#ifndef PROOS_FONT8X8_H
#define PROOS_FONT8X8_H

#include <stdint.h>

const uint8_t *font8x8_glyph(char ch);
void font8x8_render_to_buf(uint32_t *pixels, uint32_t w, uint32_t h,
                           int32_t x, int32_t y, const char *str,
                           uint32_t fg, uint32_t bg, int draw_bg);

#endif
