#include "xwayland_bridge.h"
#include <string.h>

void xwl_init(xwayland_bridge_t *b, x11_server_t *x11, wl_compositor_t *wl) {
    memset(b, 0, sizeof(*b));
    b->x11 = x11;
    b->wl = wl;
}

uint32_t xwl_bind_window(xwayland_bridge_t *b, uint32_t x11_wid, const char *title) {
    if (!b || !b->x11 || !b->wl) return 0;
    for (int i = 0; i < XWL_MAX_MAP; i++) {
        if (!b->maps[i].used) {
            uint32_t sid = wl_create_surface(b->wl, 0, 0, 0, 0, title);
            if (!sid) return 0;
            b->maps[i].used = 1;
            b->maps[i].x11_wid = x11_wid;
            b->maps[i].wl_sid = sid;
            return sid;
        }
    }
    return 0;
}

int xwl_sync(xwayland_bridge_t *b) {
    if (!b || !b->x11 || !b->wl) return -1;
    int synced = 0;
    for (int i = 0; i < XWL_MAX_MAP; i++) {
        if (!b->maps[i].used) continue;
        uint32_t wid = b->maps[i].x11_wid;
        uint32_t sid = b->maps[i].wl_sid;
        for (int w = 0; w < X11_MAX_WINDOWS; w++) {
            const x11_window_t *xw = &b->x11->wins[w];
            if (xw->used && xw->id == wid) {
                wl_surface_move(b->wl, sid, xw->x, xw->y);
                if (xw->mapped) wl_surface_commit(b->wl, sid);
                synced++;
                break;
            }
        }
    }
    return synced;
}
