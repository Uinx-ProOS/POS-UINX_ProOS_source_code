#include "tools/pcalc64.h"

int pcalc64_eval_bin(int64_t a, char op, int64_t b, int64_t *out) {
    if (!out) return -1;
    switch (op) {
        case '+': *out = a + b; return 0;
        case '-': *out = a - b; return 0;
        case '*': *out = a * b; return 0;
        case '/': if (b == 0) return -2; *out = a / b; return 0;
        case '%': if (b == 0) return -2; *out = a % b; return 0;
        default:  return -3;
    }
}
