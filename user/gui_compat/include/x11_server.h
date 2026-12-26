#ifndef PROOS_X11_SERVER_H
#define PROOS_X11_SERVER_H

#include <stdint.h>
#include "x11_proto.h"

#define X11_MAX_WINDOWS 32
#define X11_MAX_GCS     32
#define X11_MAX_ATOMS   32
#define X11_MAX_EVENTS  64

typedef struct {
    uint32_t id;
    uint32_t parent;
    int16_t  x, y;
    uint16_t w, h;
    uint32_t bg_pixel;
    uint8_t  mapped;
    uint8_t  used;
    uint8_t  dirty;
} x11_window_t;

typedef struct {
    uint32_t id;
    uint32_t fg_pixel;
    uint32_t bg_pixel;
    uint8_t  used;
} x11_gc_t;

typedef struct {
    uint32_t id;
    char     name[48];
    uint8_t  used;
} x11_atom_t;

typedef struct {
    uint32_t     *fb_pixels;
    uint16_t      fb_w;
    uint16_t      fb_h;
    uint32_t      root_id;
    uint32_t      next_atom;
    x11_window_t  wins[X11_MAX_WINDOWS];
    x11_gc_t      gcs[X11_MAX_GCS];
    x11_atom_t    atoms[X11_MAX_ATOMS];
    x11_msg32_t   ev_queue[X11_MAX_EVENTS];
    uint32_t      ev_head, ev_tail, ev_count;
    uint16_t      seq;
} x11_server_t;

void     x11_server_init(x11_server_t *srv, uint32_t *fb_pixels, uint16_t w, uint16_t h);
int      x11_create_window(x11_server_t *srv, uint32_t wid, uint32_t parent,
                           int16_t x, int16_t y, uint16_t w, uint16_t h, uint32_t bg_pixel);
int      x11_map_window(x11_server_t *srv, uint32_t wid);
int      x11_unmap_window(x11_server_t *srv, uint32_t wid);
int      x11_destroy_window(x11_server_t *srv, uint32_t wid);
int      x11_create_gc(x11_server_t *srv, uint32_t gc_id, uint32_t fg, uint32_t bg);
int      x11_fill_rect(x11_server_t *srv, uint32_t wid, uint32_t gc_id, x11_rect_t r);
uint32_t x11_intern_atom(x11_server_t *srv, const char *name, int only_if_exists);
int      x11_push_event(x11_server_t *srv, uint8_t type, uint8_t data, uint32_t wid);
int      x11_pop_event(x11_server_t *srv, x11_msg32_t *out);
void     x11_server_composite(x11_server_t *srv);

#endif
