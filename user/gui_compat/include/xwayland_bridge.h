#ifndef PROOS_XWAYLAND_BRIDGE_H
#define PROOS_XWAYLAND_BRIDGE_H

#include "x11_server.h"
#include "wl_compositor.h"

#define XWL_MAX_MAP 32

typedef struct {
    uint32_t x11_wid;
    uint32_t wl_sid;
    uint8_t  used;
} xwl_map_t;

typedef struct {
    x11_server_t    *x11;
    wl_compositor_t *wl;
    xwl_map_t        maps[XWL_MAX_MAP];
} xwayland_bridge_t;

void     xwl_init(xwayland_bridge_t *b, x11_server_t *x11, wl_compositor_t *wl);
uint32_t xwl_bind_window(xwayland_bridge_t *b, uint32_t x11_wid, const char *title);
int      xwl_sync(xwayland_bridge_t *b);

#endif
