#ifndef PROOS_ANSI64_H
#define PROOS_ANSI64_H

#include <stdint.h>

typedef enum {
    ANSI_ST_TEXT = 0,
    ANSI_ST_ESC,
    ANSI_ST_CSI
} ansi_state_t;

typedef struct {
    ansi_state_t state;
    int32_t      params[8];
    int          param_count;
    int          cur_param;
    int          has_digit;
    int32_t      row;
    int32_t      col;
    int32_t      rows;
    int32_t      cols;
    uint8_t      fg;
    uint8_t      bg;
    uint8_t      bold;
    uint32_t     clear_screen_count;
    uint32_t     clear_line_count;
} ansi64_t;

void ansi64_init(ansi64_t *a, int32_t rows, int32_t cols);
int  ansi64_feed(ansi64_t *a, char ch, char *out_printable);

#endif
