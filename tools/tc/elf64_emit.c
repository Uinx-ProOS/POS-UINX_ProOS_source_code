#include "tc/elf64_emit.h"
#include <string.h>

int elf64_emit_header(elf64_ehdr_min_t *h, uint16_t type, uint64_t entry) {
    if (!h) return -1;
    memset(h, 0, sizeof(*h));
    h->e_ident[0] = 0x7Fu; h->e_ident[1] = 'E'; h->e_ident[2] = 'L'; h->e_ident[3] = 'F';
    h->e_ident[4] = 2; /* ELFCLASS64 */
    h->e_ident[5] = 1; /* ELFDATA2LSB */
    h->e_ident[6] = 1; /* EV_CURRENT */
    h->e_type = type;
    h->e_machine = 62; /* EM_X86_64 */
    h->e_version = 1;
    h->e_entry = entry;
    h->e_ehsize = (uint16_t)sizeof(*h);
    return 0;
}

int elf64_verify_magic(const elf64_ehdr_min_t *h) {
    if (!h) return -1;
    if (h->e_ident[0] != 0x7Fu || h->e_ident[1] != 'E' || h->e_ident[2] != 'L' || h->e_ident[3] != 'F') return -1;
    return (h->e_ident[4] == 2 && h->e_machine == 62) ? 0 : -1;
}
