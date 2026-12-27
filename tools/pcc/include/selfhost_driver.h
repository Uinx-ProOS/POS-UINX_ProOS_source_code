#ifndef PROOS_SELFHOST_DRIVER_H
#define PROOS_SELFHOST_DRIVER_H
#include <stddef.h>
#include <stdint.h>

#define PROOS_MAX_CMD_ARGS 128

typedef struct {
    int emit_asm_only;      /* -S */
    int compile_only;       /* -c */
    int freestanding;       /* -ffreestanding */
    int opt_level;          /* 0..3 */
    const char *target;     /* --target=... */
    const char *out_path;   /* -o */
    const char *inputs[32];
    int input_count;
} pcc_driver_opts_t;

uint64_t proos_fnv1a64(const void *data, size_t len);
int      proos_fnv1a64_compare(uint64_t stage1_hash, uint64_t stage2_hash);
int      proos_driver_parse_args(int argc, char **argv, pcc_driver_opts_t *out);
int      proos_is_host_flag_ignored(const char *flag);

#endif
