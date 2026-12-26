#include "gui/fb64.h"

void fb64_init(fb64_t *fb, uint32_t *pixels, uint32_t width, uint32_t height, uint32_t pitch_px) {
    fb->pixels = pixels;
    fb->width = width;
    fb->height = height;
    fb->pitch_px = pitch_px ? pitch_px : width;
}

void fb64_clear(fb64_t *fb, uint32_t color) {
    if (!fb || !fb->pixels) return;
    for (uint32_t y = 0; y < fb->height; y++) {
        uint32_t *row = fb->pixels + y * fb->pitch_px;
        for (uint32_t x = 0; x < fb->width; x++) row[x] = color;
    }
}

void fb64_put_pixel(fb64_t *fb, int32_t x, int32_t y, uint32_t color) {
    if (!fb || !fb->pixels) return;
    if (x < 0 || y < 0 || (uint32_t)x >= fb->width || (uint32_t)y >= fb->height) return;
    fb->pixels[(uint32_t)y * fb->pitch_px + (uint32_t)x] = color;
}

void fb64_blend_pixel(fb64_t *fb, int32_t x, int32_t y, uint32_t argb) {
    if (!fb || !fb->pixels) return;
    if (x < 0 || y < 0 || (uint32_t)x >= fb->width || (uint32_t)y >= fb->height) return;
    uint32_t a = (argb >> 24) & 0xFFu;
    if (a == 255u) { fb64_put_pixel(fb, x, y, argb); return; }
    if (a == 0u) return;
    uint32_t dst = fb->pixels[(uint32_t)y * fb->pitch_px + (uint32_t)x];
    uint32_t ia = 255u - a;
    uint32_t r = (((argb >> 16) & 0xFFu) * a + ((dst >> 16) & 0xFFu) * ia) / 255u;
    uint32_t g = (((argb >> 8)  & 0xFFu) * a + ((dst >> 8)  & 0xFFu) * ia) / 255u;
    uint32_t b = ((argb & 0xFFu) * a + (dst & 0xFFu) * ia) / 255u;
    fb->pixels[(uint32_t)y * fb->pitch_px + (uint32_t)x] = 0xFF000000u | (r << 16) | (g << 8) | b;
}

void fb64_fill_rect(fb64_t *fb, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color) {
    if (!fb || !fb->pixels || w <= 0 || h <= 0) return;
    for (int32_t yy = y; yy < y + h; yy++) {
        if (yy < 0 || (uint32_t)yy >= fb->height) continue;
        for (int32_t xx = x; xx < x + w; xx++) {
            if (xx < 0 || (uint32_t)xx >= fb->width) continue;
            fb->pixels[(uint32_t)yy * fb->pitch_px + (uint32_t)xx] = color;
        }
    }
}

void fb64_draw_rect(fb64_t *fb, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color) {
    if (w <= 0 || h <= 0) return;
    fb64_fill_rect(fb, x, y, w, 1, color);
    fb64_fill_rect(fb, x, y + h - 1, w, 1, color);
    fb64_fill_rect(fb, x, y, 1, h, color);
    fb64_fill_rect(fb, x + w - 1, y, 1, h, color);
}

static int32_t iabs32(int32_t v) { return v < 0 ? -v : v; }

void fb64_draw_line(fb64_t *fb, int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t color) {
    int32_t dx = iabs32(x1 - x0), sx = (x0 < x1) ? 1 : -1;
    int32_t dy = -iabs32(y1 - y0), sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy;
    for (;;) {
        fb64_put_pixel(fb, x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void fb64_blit(fb64_t *dst, const fb64_t *src, int32_t dx, int32_t dy) {
    if (!dst || !src || !dst->pixels || !src->pixels) return;
    for (uint32_t sy = 0; sy < src->height; sy++) {
        for (uint32_t sx = 0; sx < src->width; sx++) {
            uint32_t c = src->pixels[sy * src->pitch_px + sx];
            fb64_put_pixel(dst, dx + (int32_t)sx, dy + (int32_t)sy, c);
        }
    }
}
