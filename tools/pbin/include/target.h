#ifndef PCC_TARGET_H
#define PCC_TARGET_H

#include <stdio.h>
#include <string.h>

typedef enum {
    FMT_FLAT = 0,
    FMT_PELF,
    FMT_ELF,
    FMT_MACHO,
    FMT_PE
} TargetFormat;

typedef struct {
    const char *name;
    const char *alias;
    const char *os_label;
    TargetFormat fmt;
    int default_bits;
    const char *syscall_hint;
    int elf_osabi; /* ELF EI_OSABI: 0=SysV, 3=Linux, 9=FreeBSD, 12=OpenBSD, 2=NetBSD */
} TargetSpec;

static const TargetSpec TARGET_TABLE[] = {
    {"uinx-pro-pelf",      "unix-pro-pelf",      "ProOS",          FMT_PELF,  32, "int 0x80", 0},
    {"uinx-pro-x64-pelf",  "unix-pro-x64-pelf",  "ProOS x64",      FMT_PELF,  64, "syscall",  0},
    {"flat",               "bin",                "Raw Binary",     FMT_FLAT,  32, "none",     0},
    {"uinx-none-elf",      "freestanding",       "Bare-Metal ELF", FMT_ELF,   32, "none",     0},
    {"uinx-gnu-linux",     "unix-gnu-linux",     "Linux (glibc)",  FMT_ELF,   64, "syscall",  3},
    {"uinx-musl-linux",    "unix-musl-linux",    "Linux (musl)",   FMT_ELF,   64, "syscall",  3},
    {"uinx-mac-xnu",       "uinx-mac-xun",       "macOS (XNU)",    FMT_MACHO, 64, "syscall",  0},
    {"uinx-bsd-bsdkernel", "unix-bsd-bsdkernel", "BSD Kernel",     FMT_ELF,   64, "syscall",  9},
    {"uinx-freebsd",       "unix-freebsd",       "FreeBSD",        FMT_ELF,   64, "syscall",  9},
    {"uinx-openbsd",       "unix-openbsd",       "OpenBSD",        FMT_ELF,   64, "syscall",  12},
    {"uinx-netbsd",        "unix-netbsd",        "NetBSD",         FMT_ELF,   64, "syscall",  2},
    {"uinx-win-pe",        "windows-pe",         "Windows (PE)",   FMT_PE,    64, "winapi",   0},
    {NULL, NULL, NULL, FMT_FLAT, 0, NULL, 0}
};

static inline const TargetSpec *find_target(const char *name) {
    if (!name) return NULL;
    for (int i = 0; TARGET_TABLE[i].name; i++) {
        if (strcmp(name, TARGET_TABLE[i].name) == 0 ||
            (TARGET_TABLE[i].alias && strcmp(name, TARGET_TABLE[i].alias) == 0))
            return &TARGET_TABLE[i];
    }
    return NULL;
}

static inline const char *target_fmt_name(TargetFormat f) {
    switch (f) {
        case FMT_FLAT:  return "FLAT";
        case FMT_PELF:  return "PELF";
        case FMT_ELF:   return "ELF";
        case FMT_MACHO: return "Mach-O";
        case FMT_PE:    return "PE/COFF";
    }
    return "UNKNOWN";
}

static inline void print_targets(void) {
    printf("%-20s | %-18s | %-7s | %-6s | %-8s | %s\n",
           "TARGET", "ALIAS", "FORMAT", "BITS", "SYSCALL", "OS");
    printf("---------------------+--------------------+---------+--------+----------+----------------\n");
    for (int i = 0; TARGET_TABLE[i].name; i++) {
        const TargetSpec *t = &TARGET_TABLE[i];
        printf("%-20s | %-18s | %-7s | %2d-bit | %-8s | %s\n",
               t->name, t->alias ? t->alias : "-", target_fmt_name(t->fmt),
               t->default_bits, t->syscall_hint, t->os_label);
    }
}

#endif
