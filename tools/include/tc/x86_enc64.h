#ifndef PROOS_TC_X86_ENC64_H
#define PROOS_TC_X86_ENC64_H

#include <stdint.h>

typedef struct {
    uint8_t *buf;
    uint32_t cap;
    uint32_t len;
} x86_buf_t;

void x86_buf_init(x86_buf_t *b, uint8_t *mem, uint32_t cap);
int  x86_emit_ret(x86_buf_t *b);
int  x86_emit_nop(x86_buf_t *b);
int  x86_emit_mov_r64_imm32(x86_buf_t *b, uint8_t reg, uint32_t imm);
int  x86_emit_add_r64_r64(x86_buf_t *b, uint8_t dst, uint8_t src);

#endif
