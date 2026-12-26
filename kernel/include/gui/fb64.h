#ifndef PROOS_FB64_H
#define PROOS_FB64_H

#include <stdint.h>

typedef struct {
    uint32_t *pixels;
    uint32_t  width;
    uint32_t  height;
    uint32_t  pitch_px;
} fb64_t;

void fb64_init(fb64_t *fb, uint32_t *pixels, uint32_t width, uint32_t height, uint32_t pitch_px);
void fb64_clear(fb64_t *fb, uint32_t color);
void fb64_put_pixel(fb64_t *fb, int32_t x, int32_t y, uint32_t color);
void fb64_blend_pixel(fb64_t *fb, int32_t x, int32_t y, uint32_t argb);
void fb64_fill_rect(fb64_t *fb, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color);
void fb64_draw_rect(fb64_t *fb, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color);
void fb64_draw_line(fb64_t *fb, int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t color);
void fb64_blit(fb64_t *dst, const fb64_t *src, int32_t dx, int32_t dy);

#endif
