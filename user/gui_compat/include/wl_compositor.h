#ifndef PROOS_WL_COMPOSITOR_H
#define PROOS_WL_COMPOSITOR_H

#include <stdint.h>

#define WL_MAX_SURFACES 32

typedef struct {
    uint32_t id;
    int32_t  x, y;
    uint32_t w, h;
    uint32_t *pixels;
    uint8_t  mapped;
    uint8_t  damaged;
    uint8_t  used;
    uint32_t frame_serial;
    char     title[48];
} wl_surface_t;

typedef struct {
    wl_surface_t surfaces[WL_MAX_SURFACES];
    uint32_t     next_id;
    uint32_t     *fb_pixels;
    uint32_t     fb_w;
    uint32_t     fb_h;
} wl_compositor_t;

void     wl_compositor_init(wl_compositor_t *c, uint32_t *fb_pixels, uint32_t fb_w, uint32_t fb_h);
uint32_t wl_create_surface(wl_compositor_t *c, int32_t x, int32_t y, uint32_t w, uint32_t h, const char *title);
int      wl_surface_attach(wl_compositor_t *c, uint32_t sid, uint32_t *pixels, uint32_t w, uint32_t h);
int      wl_surface_damage(wl_compositor_t *c, uint32_t sid);
int      wl_surface_commit(wl_compositor_t *c, uint32_t sid);
int      wl_surface_move(wl_compositor_t *c, uint32_t sid, int32_t x, int32_t y);
int      wl_compositor_present(wl_compositor_t *c);

#endif
