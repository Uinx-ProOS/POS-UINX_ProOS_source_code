#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pas.h"
#include "symtab.h"
#include "pelf.h"
#include "writers.h"

static void put16(uint8_t *p, uint16_t v) { p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; }
static void put32(uint8_t *p, uint32_t v) {
    p[0] = v & 0xFF; p[1] = (v >> 8) & 0xFF; p[2] = (v >> 16) & 0xFF; p[3] = (v >> 24) & 0xFF;
}
static void put64(uint8_t *p, uint64_t v) {
    put32(p, (uint32_t)(v & 0xFFFFFFFFULL)); put32(p + 4, (uint32_t)(v >> 32));
}

void write_pelf_file(const char *path, uint32_t type) {
    FILE *out = fopen(path, "wb");
    if (!out) { perror(path); exit(1); }
    uint32_t exp_count = 0;
    for (int i = 0; i < sym_count(); i++) {
        const char *name = NULL; uint32_t addr = 0;
        sym_get(i, &name, &addr);
        if (name[0] != '.') exp_count++;
    }
    uint32_t entry = g_asm.org_addr;
    sym_find("main", &entry);
    PelfHeader hdr = { PELF_MAGIC, 1, type, (uint32_t)g_asm.bits, entry,
                       (uint32_t)sizeof(PelfHeader), g_asm.out_len, exp_count };
    fwrite(&hdr, 1, sizeof(hdr), out);
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);
    for (int i = 0; i < sym_count(); i++) {
        const char *name = NULL; uint32_t addr = 0;
        sym_get(i, &name, &addr);
        if (name[0] == '.') continue;
        PelfSym sym; memset(&sym, 0, sizeof(sym));
        strncpy(sym.name, name, PELF_NAME_MAX - 1);
        sym.value = addr; sym.flags = 1;
        fwrite(&sym, 1, sizeof(sym), out);
    }
    fclose(out);
    printf("pas: [PELF] %u bytes code, %u syms, arch=%u, type=%u -> %s\n",
           g_asm.out_len, exp_count, hdr.arch, hdr.type, path);
}

void write_elf_file(const char *path, int bits, int osabi) {
    FILE *out = fopen(path, "wb");
    if (!out) { perror(path); exit(1); }
    uint32_t main_off = 0;
    sym_find("main", &main_off);

    if (bits == 64) {
        uint8_t eh[64], ph[56];
        memset(eh, 0, sizeof(eh)); memset(ph, 0, sizeof(ph));
        uint64_t base = 0x400000ULL, hdr_sz = 64 + 56, entry = base + hdr_sz + main_off;
        uint64_t total = hdr_sz + g_asm.out_len;
        eh[0] = 0x7F; eh[1] = 'E'; eh[2] = 'L'; eh[3] = 'F';
        eh[4] = 2; /* ELF64 */ eh[5] = 1; /* LE */ eh[6] = 1; eh[7] = (uint8_t)osabi;
        put16(eh + 16, 2);      /* ET_EXEC */
        put16(eh + 18, 62);     /* EM_X86_64 */
        put32(eh + 20, 1);
        put64(eh + 24, entry);
        put64(eh + 32, 64);     /* e_phoff */
        put16(eh + 52, 64);     /* e_ehsize */
        put16(eh + 54, 56);     /* e_phentsize */
        put16(eh + 56, 1);      /* e_phnum */

        put32(ph + 0, 1);       /* PT_LOAD */
        put32(ph + 4, 5);       /* PF_R | PF_X */
        put64(ph + 8, 0);
        put64(ph + 16, base);
        put64(ph + 24, base);
        put64(ph + 32, total);
        put64(ph + 40, total);
        put64(ph + 48, 0x1000);

        fwrite(eh, 1, sizeof(eh), out);
        fwrite(ph, 1, sizeof(ph), out);
    } else {
        uint8_t eh[52], ph[32];
        memset(eh, 0, sizeof(eh)); memset(ph, 0, sizeof(ph));
        uint32_t base = 0x08048000U, hdr_sz = 52 + 32, entry = base + hdr_sz + main_off;
        uint32_t total = hdr_sz + g_asm.out_len;
        eh[0] = 0x7F; eh[1] = 'E'; eh[2] = 'L'; eh[3] = 'F';
        eh[4] = 1; /* ELF32 */ eh[5] = 1; /* LE */ eh[6] = 1; eh[7] = (uint8_t)osabi;
        put16(eh + 16, 2);      /* ET_EXEC */
        put16(eh + 18, 3);      /* EM_386 */
        put32(eh + 20, 1);
        put32(eh + 24, entry);
        put32(eh + 28, 52);     /* e_phoff */
        put16(eh + 40, 52);     /* e_ehsize */
        put16(eh + 42, 32);     /* e_phentsize */
        put16(eh + 44, 1);      /* e_phnum */

        put32(ph + 0, 1);       /* PT_LOAD */
        put32(ph + 4, 0);
        put32(ph + 8, base);
        put32(ph + 12, base);
        put32(ph + 16, total);
        put32(ph + 20, total);
        put32(ph + 24, 5);      /* PF_R | PF_X */
        put32(ph + 28, 0x1000);

        fwrite(eh, 1, sizeof(eh), out);
        fwrite(ph, 1, sizeof(ph), out);
    }
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);
    fclose(out);
    printf("pas: [ELF%d osabi=%d] %u bytes code -> %s\n", bits, osabi, g_asm.out_len, path);
}

void write_macho64_file(const char *path) {
    FILE *out = fopen(path, "wb");
    if (!out) { perror(path); exit(1); }
    uint8_t mh[32], seg[72];
    memset(mh, 0, sizeof(mh)); memset(seg, 0, sizeof(seg));
    uint64_t code_off = 32 + 72;
    uint64_t total = code_off + g_asm.out_len;

    put32(mh + 0,  0xFEEDFACFU); /* MH_MAGIC_64 */
    put32(mh + 4,  0x01000007U); /* CPU_TYPE_X86_64 */
    put32(mh + 8,  3);           /* CPU_SUBTYPE_X86_64_ALL */
    put32(mh + 12, 2);           /* MH_EXECUTE */
    put32(mh + 16, 1);           /* ncmds */
    put32(mh + 20, 72);          /* sizeofcmds */

    put32(seg + 0, 0x19);        /* LC_SEGMENT_64 */
    put32(seg + 4, 72);
    memcpy(seg + 8, "__TEXT", 6);
    put64(seg + 24, 0x100000000ULL);
    put64(seg + 32, total);
    put64(seg + 40, 0);
    put64(seg + 48, total);
    put32(seg + 56, 5);          /* maxprot R|X */
    put32(seg + 60, 5);          /* initprot R|X */

    fwrite(mh, 1, sizeof(mh), out);
    fwrite(seg, 1, sizeof(seg), out);
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);
    fclose(out);
    printf("pas: [Mach-O 64] %u bytes code -> %s\n", g_asm.out_len, path);
}

void write_pe64_file(const char *path) {
    FILE *out = fopen(path, "wb");
    if (!out) { perror(path); exit(1); }
    uint8_t dos[64], pe_sig[4] = {'P','E',0,0}, coff[20], opt[112], sec[40];
    memset(dos, 0, sizeof(dos)); memset(coff, 0, sizeof(coff));
    memset(opt, 0, sizeof(opt)); memset(sec, 0, sizeof(sec));

    dos[0] = 'M'; dos[1] = 'Z';
    put32(dos + 60, 64); /* e_lfanew */

    put16(coff + 0, 0x8664); /* IMAGE_FILE_MACHINE_AMD64 */
    put16(coff + 2, 1);      /* NumberOfSections */
    put16(coff + 16, 112);   /* SizeOfOptionalHeader */
    put16(coff + 18, 0x0022);/* EXECUTABLE_IMAGE | LARGE_ADDRESS_AWARE */

    put16(opt + 0, 0x020B);  /* PE32+ */
    put32(opt + 16, 0x1000); /* AddressOfEntryPoint */
    put64(opt + 24, 0x140000000ULL);
    put32(opt + 32, 0x1000); /* SectionAlignment */
    put32(opt + 36, 0x200);  /* FileAlignment */
    put32(opt + 56, 0x2000); /* SizeOfImage */
    put32(opt + 60, 0x200);  /* SizeOfHeaders */
    put16(opt + 68, 3);      /* IMAGE_SUBSYSTEM_WINDOWS_CUI */

    memcpy(sec, ".text", 5);
    put32(sec + 8,  g_asm.out_len);
    put32(sec + 12, 0x1000);
    put32(sec + 16, 0x200);
    put32(sec + 20, 0x200);
    put32(sec + 36, 0x60000020U);

    fwrite(dos, 1, sizeof(dos), out);
    fwrite(pe_sig, 1, 4, out);
    fwrite(coff, 1, sizeof(coff), out);
    fwrite(opt, 1, sizeof(opt), out);
    fwrite(sec, 1, sizeof(sec), out);

    uint8_t pad[512]; memset(pad, 0, sizeof(pad));
    size_t used = 64 + 4 + 20 + 112 + 40;
    if (used < 0x200) fwrite(pad, 1, 0x200 - used, out);
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);
    if (g_asm.out_len < 0x200) fwrite(pad, 1, 0x200 - g_asm.out_len, out);
    fclose(out);
    printf("pas: [PE/COFF 64] %u bytes code -> %s\n", g_asm.out_len, path);
}
