#ifndef PROOS_SELFHOST_GLOBALS_H
#define PROOS_SELFHOST_GLOBALS_H

#include <stdint.h>
#include <stdio.h>

#define SH_MAX_GLOBALS 256

typedef enum {
    SH_SEC_DATA = 0,
    SH_SEC_BSS,
    SH_SEC_RODATA
} sh_section_t;

typedef struct {
    char         name[64];
    sh_section_t sec;
    uint32_t     size;
    int64_t      init_val;
    int          is_export;
    char         str_val[128];
    int          has_str;
} sh_global_t;

typedef struct {
    sh_global_t items[SH_MAX_GLOBALS];
    int         count;
} sh_globals_table_t;

void sh_globals_init(sh_globals_table_t *t);
int  sh_globals_add_int(sh_globals_table_t *t, const char *name, uint32_t size,
                        int64_t init_val, int is_export);
int  sh_globals_add_bss(sh_globals_table_t *t, const char *name, uint32_t size, int is_export);
int  sh_globals_add_str(sh_globals_table_t *t, const char *name, const char *str);
int  sh_globals_find(const sh_globals_table_t *t, const char *name);
void sh_globals_emit_asm(const sh_globals_table_t *t, FILE *out);

#endif
