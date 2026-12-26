#include "gui/wm64.h"

static wm_window_t g_wins[WM_MAX_WINDOWS];
static int g_zorder[WM_MAX_WINDOWS];
static int g_zcount = 0;

void wm64_init(void) {
    for (int i = 0; i < WM_MAX_WINDOWS; i++) {
        g_wins[i].used = 0;
        g_wins[i].id = i;
        g_zorder[i] = -1;
    }
    g_zcount = 0;
}

int wm64_create_window(int32_t x, int32_t y, int32_t w, int32_t h,
                       const char *title, uint32_t bg_color) {
    for (int i = 0; i < WM_MAX_WINDOWS; i++) {
        if (!g_wins[i].used) {
            g_wins[i].used = 1;
            g_wins[i].x = x; g_wins[i].y = y; g_wins[i].w = w; g_wins[i].h = h;
            g_wins[i].bg_color = bg_color;
            g_wins[i].border_color = 0xFF334155u;
            int k = 0;
            while (title && title[k] && k < 31) { g_wins[i].title[k] = title[k]; k++; }
            g_wins[i].title[k] = '\0';
            g_zorder[g_zcount++] = i;
            wm64_focus_window(i);
            return i;
        }
    }
    return -1;
}

int wm64_close_window(int win_id) {
    if (win_id < 0 || win_id >= WM_MAX_WINDOWS || !g_wins[win_id].used) return -1;
    g_wins[win_id].used = 0;
    int pos = -1;
    for (int i = 0; i < g_zcount; i++) {
        if (g_zorder[i] == win_id) { pos = i; break; }
    }
    if (pos >= 0) {
        for (int i = pos; i + 1 < g_zcount; i++) g_zorder[i] = g_zorder[i + 1];
        g_zcount--;
    }
    return 0;
}

int wm64_focus_window(int win_id) {
    if (win_id < 0 || win_id >= WM_MAX_WINDOWS || !g_wins[win_id].used) return -1;
    for (int i = 0; i < WM_MAX_WINDOWS; i++) g_wins[i].focused = (i == win_id);
    int pos = -1;
    for (int i = 0; i < g_zcount; i++) {
        if (g_zorder[i] == win_id) { pos = i; break; }
    }
    if (pos >= 0) {
        for (int i = pos; i + 1 < g_zcount; i++) g_zorder[i] = g_zorder[i + 1];
        g_zorder[g_zcount - 1] = win_id;
    }
    return 0;
}

int wm64_hit_test(int32_t mx, int32_t my) {
    for (int i = g_zcount - 1; i >= 0; i--) {
        const wm_window_t *w = &g_wins[g_zorder[i]];
        if (!w->used) continue;
        if (mx >= w->x && mx < w->x + w->w && my >= w->y && my < w->y + w->h) {
            return w->id;
        }
    }
    return -1;
}

void wm64_compose(fb64_t *fb, int32_t mouse_x, int32_t mouse_y) {
    if (!fb) return;
    fb64_clear(fb, 0xFF0F172Au);
    for (int i = 0; i < g_zcount; i++) {
        const wm_window_t *w = &g_wins[g_zorder[i]];
        if (!w->used) continue;
        uint32_t bar = w->focused ? 0xFF0F2942u : 0xFF334155u;
        fb64_fill_rect(fb, w->x, w->y, w->w, w->h, w->bg_color);
        fb64_fill_rect(fb, w->x, w->y, w->w, 22, bar);
        fb64_draw_rect(fb, w->x, w->y, w->w, w->h, w->focused ? 0xFFC2410Cu : w->border_color);
    }
    fb64_fill_rect(fb, mouse_x, mouse_y, 8, 8, 0xFFF8FAFCu);
}
