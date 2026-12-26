#ifndef PROOS_REX64_H
#define PROOS_REX64_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    REG_RAX = 0, REG_RCX = 1, REG_RDX = 2, REG_RBX = 3,
    REG_RSP = 4, REG_RBP = 5, REG_RSI = 6, REG_RDI = 7,
    REG_R8  = 8, REG_R9  = 9, REG_R10 = 10, REG_R11 = 11,
    REG_R12 = 12, REG_R13 = 13, REG_R14 = 14, REG_R15 = 15,
    REG_NONE = -1
} reg64_t;

typedef struct {
    uint8_t *buf;
    size_t   len;
    size_t   cap;
    int      error;
} asm64_buf_t;

void    asm64_init(asm64_buf_t *b, uint8_t *storage, size_t cap);
void    asm64_emit_u8(asm64_buf_t *b, uint8_t v);
void    asm64_emit_u32(asm64_buf_t *b, uint32_t v);
void    asm64_emit_u64(asm64_buf_t *b, uint64_t v);

reg64_t rex64_parse_reg(const char *name);
uint8_t rex64_byte(int w, int r, int x, int b);
uint8_t rex64_modrm(uint8_t mod, uint8_t reg, uint8_t rm);

void rex64_mov_rr(asm64_buf_t *b, reg64_t dst, reg64_t src);
void rex64_mov_ri64(asm64_buf_t *b, reg64_t dst, uint64_t imm);
void rex64_add_rr(asm64_buf_t *b, reg64_t dst, reg64_t src);
void rex64_sub_rr(asm64_buf_t *b, reg64_t dst, reg64_t src);
void rex64_sub_ri32(asm64_buf_t *b, reg64_t dst, int32_t imm);
void rex64_xor_rr(asm64_buf_t *b, reg64_t dst, reg64_t src);
void rex64_cmp_rr(asm64_buf_t *b, reg64_t dst, reg64_t src);
void rex64_push(asm64_buf_t *b, reg64_t reg);
void rex64_pop(asm64_buf_t *b, reg64_t reg);
void rex64_ret(asm64_buf_t *b);
void rex64_syscall(asm64_buf_t *b);
void rex64_nop(asm64_buf_t *b);
size_t rex64_call_rel32(asm64_buf_t *b, int32_t disp);
size_t rex64_jmp_rel32(asm64_buf_t *b, int32_t disp);
size_t rex64_lea_rip_rel32(asm64_buf_t *b, reg64_t dst, int32_t disp);

#endif
