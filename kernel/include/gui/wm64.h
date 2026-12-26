#ifndef PROOS_WM64_H
#define PROOS_WM64_H

#include <stdint.h>
#include "gui/fb64.h"

#define WM_MAX_WINDOWS 16

typedef struct {
    int      id;
    int      used;
    int32_t  x, y, w, h;
    char     title[32];
    uint32_t bg_color;
    uint32_t border_color;
    int      focused;
} wm_window_t;

void wm64_init(void);
int  wm64_create_window(int32_t x, int32_t y, int32_t w, int32_t h,
                        const char *title, uint32_t bg_color);
int  wm64_close_window(int win_id);
int  wm64_focus_window(int win_id);
int  wm64_hit_test(int32_t mx, int32_t my);
void wm64_compose(fb64_t *fb, int32_t mouse_x, int32_t mouse_y);

#endif
