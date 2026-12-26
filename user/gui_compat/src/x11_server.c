#include "x11_server.h"
#include <string.h>

static x11_window_t *find_win(x11_server_t *srv, uint32_t wid) {
    for (int i = 0; i < X11_MAX_WINDOWS; i++) {
        if (srv->wins[i].used && srv->wins[i].id == wid) return &srv->wins[i];
    }
    return 0;
}

static x11_gc_t *find_gc(x11_server_t *srv, uint32_t gc_id) {
    for (int i = 0; i < X11_MAX_GCS; i++) {
        if (srv->gcs[i].used && srv->gcs[i].id == gc_id) return &srv->gcs[i];
    }
    return 0;
}

static void fb_fill(uint32_t *px, uint16_t fw, uint16_t fh,
                    int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color) {
    if (!px || w <= 0 || h <= 0) return;
    for (int32_t yy = y; yy < y + h; yy++) {
        if (yy < 0 || yy >= (int32_t)fh) continue;
        for (int32_t xx = x; xx < x + w; xx++) {
            if (xx < 0 || xx >= (int32_t)fw) continue;
            px[yy * (int32_t)fw + xx] = color;
        }
    }
}

void x11_server_init(x11_server_t *srv, uint32_t *fb_pixels, uint16_t w, uint16_t h) {
    memset(srv, 0, sizeof(*srv));
    srv->fb_pixels = fb_pixels;
    srv->fb_w = w;
    srv->fb_h = h;
    srv->root_id = 1u;
    srv->next_atom = 69u;
    x11_create_window(srv, srv->root_id, 0, 0, 0, w, h, 0xFF0F172Au);
    x11_map_window(srv, srv->root_id);
}

int x11_create_window(x11_server_t *srv, uint32_t wid, uint32_t parent,
                      int16_t x, int16_t y, uint16_t w, uint16_t h, uint32_t bg_pixel) {
    if (!srv || find_win(srv, wid)) return -1;
    for (int i = 0; i < X11_MAX_WINDOWS; i++) {
        if (!srv->wins[i].used) {
            srv->wins[i].id = wid;
            srv->wins[i].parent = parent;
            srv->wins[i].x = x; srv->wins[i].y = y;
            srv->wins[i].w = w; srv->wins[i].h = h;
            srv->wins[i].bg_pixel = bg_pixel;
            srv->wins[i].mapped = 0;
            srv->wins[i].dirty = 1;
            srv->wins[i].used = 1;
            return 0;
        }
    }
    return -2;
}

int x11_map_window(x11_server_t *srv, uint32_t wid) {
    x11_window_t *win = find_win(srv, wid);
    if (!win) return -1;
    win->mapped = 1;
    win->dirty = 1;
    x11_push_event(srv, X11_EV_EXPOSE, 0, wid);
    return 0;
}

int x11_unmap_window(x11_server_t *srv, uint32_t wid) {
    x11_window_t *win = find_win(srv, wid);
    if (!win) return -1;
    win->mapped = 0;
    return 0;
}

int x11_destroy_window(x11_server_t *srv, uint32_t wid) {
    if (wid == srv->root_id) return -1;
    x11_window_t *win = find_win(srv, wid);
    if (!win) return -2;
    win->used = 0;
    win->mapped = 0;
    return 0;
}

int x11_create_gc(x11_server_t *srv, uint32_t gc_id, uint32_t fg, uint32_t bg) {
    if (!srv || find_gc(srv, gc_id)) return -1;
    for (int i = 0; i < X11_MAX_GCS; i++) {
        if (!srv->gcs[i].used) {
            srv->gcs[i].id = gc_id;
            srv->gcs[i].fg_pixel = fg;
            srv->gcs[i].bg_pixel = bg;
            srv->gcs[i].used = 1;
            return 0;
        }
    }
    return -2;
}

int x11_fill_rect(x11_server_t *srv, uint32_t wid, uint32_t gc_id, x11_rect_t r) {
    x11_window_t *win = find_win(srv, wid);
    x11_gc_t *gc = find_gc(srv, gc_id);
    if (!win || !gc || !win->mapped) return -1;
    fb_fill(srv->fb_pixels, srv->fb_w, srv->fb_h,
            (int32_t)win->x + r.x, (int32_t)win->y + r.y,
            r.width, r.height, gc->fg_pixel);
    win->dirty = 1;
    return 0;
}

uint32_t x11_intern_atom(x11_server_t *srv, const char *name, int only_if_exists) {
    if (!srv || !name) return 0;
    for (int i = 0; i < X11_MAX_ATOMS; i++) {
        if (srv->atoms[i].used && strcmp(srv->atoms[i].name, name) == 0) {
            return srv->atoms[i].id;
        }
    }
    if (only_if_exists) return 0;
    for (int i = 0; i < X11_MAX_ATOMS; i++) {
        if (!srv->atoms[i].used) {
            srv->atoms[i].id = srv->next_atom++;
            strncpy(srv->atoms[i].name, name, sizeof(srv->atoms[i].name) - 1);
            srv->atoms[i].used = 1;
            return srv->atoms[i].id;
        }
    }
    return 0;
}

int x11_push_event(x11_server_t *srv, uint8_t type, uint8_t data, uint32_t wid) {
    if (!srv || srv->ev_count >= X11_MAX_EVENTS) return -1;
    x11_msg32_t *e = &srv->ev_queue[srv->ev_tail];
    memset(e, 0, sizeof(*e));
    e->type = type;
    e->data = data;
    e->seq = ++srv->seq;
    memcpy(e->extra, &wid, 4);
    srv->ev_tail = (srv->ev_tail + 1u) % X11_MAX_EVENTS;
    srv->ev_count++;
    return 0;
}

int x11_pop_event(x11_server_t *srv, x11_msg32_t *out) {
    if (!srv || !out || srv->ev_count == 0) return 0;
    *out = srv->ev_queue[srv->ev_head];
    srv->ev_head = (srv->ev_head + 1u) % X11_MAX_EVENTS;
    srv->ev_count--;
    return 1;
}

void x11_server_composite(x11_server_t *srv) {
    if (!srv || !srv->fb_pixels) return;
    for (int i = 0; i < X11_MAX_WINDOWS; i++) {
        x11_window_t *w = &srv->wins[i];
        if (!w->used || !w->mapped) continue;
        fb_fill(srv->fb_pixels, srv->fb_w, srv->fb_h, w->x, w->y, w->w, w->h, w->bg_pixel);
        w->dirty = 0;
    }
}
