#include "tc/symtab64.h"
#include <string.h>

void symtab64_init(symtab64_t *st) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
}

void symtab64_push_scope(symtab64_t *st) {
    if (st) st->cur_scope++;
}

void symtab64_pop_scope(symtab64_t *st) {
    if (!st || st->cur_scope <= 0) return;
    while (st->count > 0 && st->entries[st->count - 1].scope == st->cur_scope) {
        st->entries[st->count - 1].used = 0;
        st->count--;
    }
    st->cur_scope--;
}

int symtab64_insert(symtab64_t *st, const char *name, int type_id, int32_t offset) {
    if (!st || !name || st->count >= SYM64_MAX) return -1;
    for (int i = st->count - 1; i >= 0 && st->entries[i].scope == st->cur_scope; i--) {
        if (strcmp(st->entries[i].name, name) == 0) return -1; /* duplicate in scope */
    }
    sym64_entry_t *e = &st->entries[st->count++];
    memset(e, 0, sizeof(*e));
    size_t n = strlen(name);
    if (n >= sizeof(e->name)) n = sizeof(e->name) - 1u;
    memcpy(e->name, name, n);
    e->name[n] = '\0';
    e->scope = st->cur_scope;
    e->type_id = type_id;
    e->offset = offset;
    e->used = 1;
    return 0;
}

const sym64_entry_t *symtab64_lookup(const symtab64_t *st, const char *name) {
    if (!st || !name) return NULL;
    for (int i = st->count - 1; i >= 0; i--) {
        if (st->entries[i].used && strcmp(st->entries[i].name, name) == 0) {
            return &st->entries[i];
        }
    }
    return NULL;
}
