#ifndef PROOS_TC_SYMTAB64_H
#define PROOS_TC_SYMTAB64_H

#include <stdint.h>

#define SYM64_MAX 64

typedef struct {
    char     name[32];
    int      scope;
    int      type_id;
    int32_t  offset;
    uint8_t  used;
} sym64_entry_t;

typedef struct {
    sym64_entry_t entries[SYM64_MAX];
    int           count;
    int           cur_scope;
} symtab64_t;

void symtab64_init(symtab64_t *st);
void symtab64_push_scope(symtab64_t *st);
void symtab64_pop_scope(symtab64_t *st);
int  symtab64_insert(symtab64_t *st, const char *name, int type_id, int32_t offset);
const sym64_entry_t *symtab64_lookup(const symtab64_t *st, const char *name);

#endif
