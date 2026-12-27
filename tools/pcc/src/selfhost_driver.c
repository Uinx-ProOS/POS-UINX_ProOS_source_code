/* ProOS Self-Hosting Driver Helpers — GNU GPL v3.0 (GPL-3.0-or-later) */
#include "selfhost_driver.h"
#include <string.h>

uint64_t proos_fnv1a64(const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

int proos_fnv1a64_compare(uint64_t stage1_hash, uint64_t stage2_hash) {
    return (stage1_hash == stage2_hash) ? 0 : -1;
}

int proos_is_host_flag_ignored(const char *flag) {
    if (!flag || flag[0] != '-') return 0;
    if (strcmp(flag, "-fstack-protector-strong") == 0) return 1;
    if (strcmp(flag, "-fno-stack-protector") == 0) return 1;
    if (strcmp(flag, "-fno-builtin") == 0) return 1;
    if (strncmp(flag, "-D_FORTIFY_SOURCE=", 18) == 0) return 1;
    if (strcmp(flag, "-Wall") == 0 || strcmp(flag, "-Wextra") == 0) return 1;
    if (strcmp(flag, "-Werror") == 0) return 1;
    return 0;
}

int proos_driver_parse_args(int argc, char **argv, pcc_driver_opts_t *out) {
    if (!out) return -1;
    memset(out, 0, sizeof(*out));
    out->target = "uinx-pro-x64-pelf";
    out->opt_level = 2;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "-S") == 0) {
            out->emit_asm_only = 1;
        } else if (strcmp(a, "-c") == 0) {
            out->compile_only = 1;
        } else if (strcmp(a, "-ffreestanding") == 0) {
            out->freestanding = 1;
        } else if (strcmp(a, "-O0") == 0) {
            out->opt_level = 0;
        } else if (strcmp(a, "-O1") == 0) {
            out->opt_level = 1;
        } else if (strcmp(a, "-O2") == 0) {
            out->opt_level = 2;
        } else if (strcmp(a, "-O3") == 0) {
            out->opt_level = 3;
        } else if (strncmp(a, "--target=", 9) == 0) {
            out->target = a + 9;
        } else if (strcmp(a, "-o") == 0 && i + 1 < argc) {
            out->out_path = argv[++i];
        } else if (proos_is_host_flag_ignored(a)) {
            continue;
        } else if (a[0] == '-') {
            continue;
        } else if (out->input_count < 32) {
            out->inputs[out->input_count++] = a;
        } else {
            return -2;
        }
    }
    return 0;
}
