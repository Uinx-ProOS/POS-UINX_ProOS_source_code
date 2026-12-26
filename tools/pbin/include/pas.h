#ifndef PAS_H
#define PAS_H

#include <stdint.h>

#define MAX_LINE 512
#define MAX_OUT  (64 * 1024)

typedef struct {
    const char *name;
    uint8_t id;
    uint8_t size; /* 1=8-bit, 2=16-bit, 4=32-bit */
} RegDef;

typedef struct {
    uint8_t outbuf[MAX_OUT];
    uint32_t out_len;
    uint32_t org_addr;
    uint32_t pc;
    int bits;
    int pass;
    int line_no;
} AsmState;

extern AsmState g_asm;

void die(const char *msg);
int str_eq_ci(const char *a, const char *b);
char *trim(char *s);
const RegDef *find_reg(const char *s);

void parse_line(char *raw);

#endif
