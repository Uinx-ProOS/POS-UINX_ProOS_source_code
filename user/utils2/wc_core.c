#include "utils2/wc_core.h"
#include <ctype.h>
#include <string.h>

void wc_count(const char *text, size_t len, wc_stats_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    if (!text) return;
    out->bytes = len;
    int in_word = 0;
    size_t cur_len = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (ch == '\n') {
            out->lines++;
            if (cur_len > out->max_line_len) out->max_line_len = cur_len;
            cur_len = 0;
        } else {
            cur_len++;
        }
        if (isspace(ch)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            out->words++;
        }
    }
    if (cur_len > out->max_line_len) out->max_line_len = cur_len;
}
