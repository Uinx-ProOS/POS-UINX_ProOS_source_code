#ifndef PROOS_RT_PLINEEDIT_H
#define PROOS_RT_PLINEEDIT_H

#include <stddef.h>

#define PLED_MAX 128

typedef struct {
    char   buf[PLED_MAX];
    size_t len;
    size_t cur;
} plineedit_t;

void pled_init(plineedit_t *e);
int  pled_insert(plineedit_t *e, char c);
int  pled_backspace(plineedit_t *e);
void pled_move_left(plineedit_t *e);
void pled_move_right(plineedit_t *e);
void pled_home(plineedit_t *e);
void pled_end(plineedit_t *e);

#endif
