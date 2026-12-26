#include "typecheck64.h"

pcc_type_t tc64_primitive(pcc_type_kind_t kind, int is_unsigned) {
    pcc_type_t t = {kind, is_unsigned, 0, 0, 1};
    switch (kind) {
        case TY_VOID:  t.size = 0; t.align = 1; break;
        case TY_CHAR:  t.size = 1; t.align = 1; break;
        case TY_SHORT: t.size = 2; t.align = 2; break;
        case TY_INT:   t.size = 4; t.align = 4; break;
        case TY_LONG:  t.size = 8; t.align = 8; break;
        case TY_PTR:   t.size = 8; t.align = 8; break;
        default:       t.size = 8; t.align = 8; break;
    }
    return t;
}

pcc_type_t tc64_pointer_to(pcc_type_t base) {
    pcc_type_t t = {TY_PTR, 1, base.ptr_level + 1, 8, 8};
    return t;
}

pcc_type_t tc64_common_type(pcc_type_t a, pcc_type_t b) {
    if (a.kind == TY_PTR || b.kind == TY_PTR) return tc64_primitive(TY_PTR, 1);
    if (a.size >= b.size) return a;
    return b;
}

int tc64_is_compatible(pcc_type_t a, pcc_type_t b) {
    if (a.kind == b.kind && a.ptr_level == b.ptr_level) return 1;
    if (a.kind != TY_VOID && b.kind != TY_VOID && a.kind != TY_STRUCT && b.kind != TY_STRUCT) return 1;
    return 0;
}
