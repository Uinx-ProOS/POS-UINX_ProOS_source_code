#include "runtime/plineedit.h"
#include <string.h>

void pled_init(plineedit_t *e) {
    if (!e) return;
    memset(e, 0, sizeof(*e));
}

int pled_insert(plineedit_t *e, char c) {
    if (!e || e->len + 1u >= PLED_MAX) return -1;
    if (e->cur < e->len) memmove(e->buf + e->cur + 1, e->buf + e->cur, e->len - e->cur);
    e->buf[e->cur++] = c;
    e->len++;
    e->buf[e->len] = '\0';
    return 0;
}

int pled_backspace(plineedit_t *e) {
    if (!e || e->cur == 0) return -1;
    memmove(e->buf + e->cur - 1, e->buf + e->cur, e->len - e->cur);
    e->cur--;
    e->len--;
    e->buf[e->len] = '\0';
    return 0;
}

void pled_move_left(plineedit_t *e)  { if (e && e->cur > 0) e->cur--; }
void pled_move_right(plineedit_t *e) { if (e && e->cur < e->len) e->cur++; }
void pled_home(plineedit_t *e)       { if (e) e->cur = 0; }
void pled_end(plineedit_t *e)        { if (e) e->cur = e->len; }
