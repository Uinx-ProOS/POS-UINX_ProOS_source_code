#ifndef PROOS_SYSV_EMIT64_H
#define PROOS_SYSV_EMIT64_H
#include <stddef.h>
#include <stdint.h>

typedef enum {
    SYSV_RELOC_ABS64 = 1,
    SYSV_RELOC_PC32  = 2,
    SYSV_RELOC_PLT32 = 3
} sysv_reloc_kind_t;

typedef struct {
    uint64_t offset;
    uint32_t sym_index;
    uint16_t kind;
    int64_t  addend;
} sysv_pelf_reloc_t;

const char *sysv_arg_reg64(int arg_index);
int         sysv_stack_args_count(int total_args);
uint32_t    sysv_aligned_frame_size(uint32_t local_bytes);
int         sysv_emit_prologue(char *buf, size_t cap, uint32_t local_bytes);
int         sysv_emit_epilogue(char *buf, size_t cap, uint32_t local_bytes);
int         sysv_encode_reloc(sysv_pelf_reloc_t *out, uint64_t off,
                              uint32_t sym_idx, sysv_reloc_kind_t kind, int64_t addend);

#endif
