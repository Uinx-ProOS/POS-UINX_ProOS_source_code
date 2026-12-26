#include "wl_compositor.h"
#include <string.h>

static wl_surface_t *find_surf(wl_compositor_t *c, uint32_t sid) {
    for (int i = 0; i < WL_MAX_SURFACES; i++) {
        if (c->surfaces[i].used && c->surfaces[i].id == sid) return &c->surfaces[i];
    }
    return 0;
}

void wl_compositor_init(wl_compositor_t *c, uint32_t *fb_pixels, uint32_t fb_w, uint32_t fb_h) {
    memset(c, 0, sizeof(*c));
    c->next_id = 10u;
    c->fb_pixels = fb_pixels;
    c->fb_w = fb_w;
    c->fb_h = fb_h;
}

uint32_t wl_create_surface(wl_compositor_t *c, int32_t x, int32_t y, uint32_t w, uint32_t h, const char *title) {
    if (!c) return 0;
    for (int i = 0; i < WL_MAX_SURFACES; i++) {
        if (!c->surfaces[i].used) {
            wl_surface_t *s = &c->surfaces[i];
            memset(s, 0, sizeof(*s));
            s->used = 1;
            s->id = c->next_id++;
            s->x = x; s->y = y; s->w = w; s->h = h;
            if (title) strncpy(s->title, title, sizeof(s->title) - 1);
            return s->id;
        }
    }
    return 0;
}

int wl_surface_attach(wl_compositor_t *c, uint32_t sid, uint32_t *pixels, uint32_t w, uint32_t h) {
    wl_surface_t *s = find_surf(c, sid);
    if (!s) return -1;
    s->pixels = pixels;
    s->w = w;
    s->h = h;
    return 0;
}

int wl_surface_damage(wl_compositor_t *c, uint32_t sid) {
    wl_surface_t *s = find_surf(c, sid);
    if (!s) return -1;
    s->damaged = 1;
    return 0;
}

int wl_surface_commit(wl_compositor_t *c, uint32_t sid) {
    wl_surface_t *s = find_surf(c, sid);
    if (!s) return -1;
    s->mapped = 1;
    s->damaged = 1;
    s->frame_serial++;
    return 0;
}

int wl_surface_move(wl_compositor_t *c, uint32_t sid, int32_t x, int32_t y) {
    wl_surface_t *s = find_surf(c, sid);
    if (!s) return -1;
    s->x = x;
    s->y = y;
    s->damaged = 1;
    return 0;
}

int wl_compositor_present(wl_compositor_t *c) {
    if (!c || !c->fb_pixels) return -1;
    int rendered = 0;
    for (int i = 0; i < WL_MAX_SURFACES; i++) {
        wl_surface_t *s = &c->surfaces[i];
        if (!s->used || !s->mapped || !s->pixels) continue;
        for (uint32_t sy = 0; sy < s->h; sy++) {
            int32_t dy = s->y + (int32_t)sy;
            if (dy < 0 || (uint32_t)dy >= c->fb_h) continue;
            for (uint32_t sx = 0; sx < s->w; sx++) {
                int32_t dx = s->x + (int32_t)sx;
                if (dx < 0 || (uint32_t)dx >= c->fb_w) continue;
                c->fb_pixels[(uint32_t)dy * c->fb_w + (uint32_t)dx] = s->pixels[sy * s->w + sx];
            }
        }
        s->damaged = 0;
        rendered++;
    }
    return rendered;
}
