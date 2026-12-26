#ifndef PROOS_TYPECHECK64_H
#define PROOS_TYPECHECK64_H

#include <stdint.h>

typedef enum {
    TY_VOID = 0,
    TY_CHAR,
    TY_SHORT,
    TY_INT,
    TY_LONG,
    TY_PTR,
    TY_ARRAY,
    TY_STRUCT
} pcc_type_kind_t;

typedef struct pcc_type {
    pcc_type_kind_t kind;
    int             is_unsigned;
    int             ptr_level;
    uint32_t        size;
    uint32_t        align;
} pcc_type_t;

pcc_type_t tc64_primitive(pcc_type_kind_t kind, int is_unsigned);
pcc_type_t tc64_pointer_to(pcc_type_t base);
pcc_type_t tc64_common_type(pcc_type_t a, pcc_type_t b);
int        tc64_is_compatible(pcc_type_t a, pcc_type_t b);

#endif
