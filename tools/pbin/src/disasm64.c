#include "disasm64.h"
#include <stdio.h>

static const char *REG64[16] = {
    "rax","rcx","rdx","rbx","rsp","rbp","rsi","rdi",
    "r8","r9","r10","r11","r12","r13","r14","r15"
};

int disasm64_one(const uint8_t *code, size_t len, uint64_t addr, char *out, size_t out_sz) {
    if (!code || len == 0 || !out || out_sz == 0) return 0;
    size_t i = 0;
    int rex_w = 0, rex_r = 0, rex_b = 0;
    if ((code[i] & 0xF0u) == 0x40u) {
        uint8_t rex = code[i++];
        rex_w = (rex >> 3) & 1;
        rex_r = (rex >> 2) & 1;
        rex_b = rex & 1;
        if (i >= len) { snprintf(out, out_sz, "db 0x%02x", rex); return 1; }
    }
    uint8_t op = code[i++];
    if (op == 0x90u) { snprintf(out, out_sz, "nop"); return (int)i; }
    if (op == 0xC3u) { snprintf(out, out_sz, "ret"); return (int)i; }
    if (op == 0x0Fu && i < len && code[i] == 0x05u) {
        snprintf(out, out_sz, "syscall");
        return (int)(i + 1);
    }
    if (op >= 0x50u && op <= 0x57u) {
        int r = (op - 0x50u) + (rex_b ? 8 : 0);
        snprintf(out, out_sz, "push %s", REG64[r]);
        return (int)i;
    }
    if (op >= 0x58u && op <= 0x5Fu) {
        int r = (op - 0x58u) + (rex_b ? 8 : 0);
        snprintf(out, out_sz, "pop %s", REG64[r]);
        return (int)i;
    }
    if (op == 0x89u && i < len) {
        uint8_t modrm = code[i++];
        if ((modrm >> 6) == 3) {
            int src = ((modrm >> 3) & 7) + (rex_r ? 8 : 0);
            int dst = (modrm & 7) + (rex_b ? 8 : 0);
            snprintf(out, out_sz, "mov %s, %s", REG64[dst], REG64[src]);
            return (int)i;
        }
    }
    if (op == 0xE8u && i + 4 <= len) {
        int32_t disp = (int32_t)((uint32_t)code[i] | ((uint32_t)code[i+1] << 8)
                               | ((uint32_t)code[i+2] << 16) | ((uint32_t)code[i+3] << 24));
        snprintf(out, out_sz, "call 0x%llx", (unsigned long long)((int64_t)addr + (int64_t)i + 4 + disp));
        return (int)(i + 4);
    }
    if (op == 0xE9u && i + 4 <= len) {
        int32_t disp = (int32_t)((uint32_t)code[i] | ((uint32_t)code[i+1] << 8)
                               | ((uint32_t)code[i+2] << 16) | ((uint32_t)code[i+3] << 24));
        snprintf(out, out_sz, "jmp 0x%llx", (unsigned long long)((int64_t)addr + (int64_t)i + 4 + disp));
        return (int)(i + 4);
    }
    (void)rex_w;
    snprintf(out, out_sz, "db 0x%02x", op);
    return (int)i;
}
