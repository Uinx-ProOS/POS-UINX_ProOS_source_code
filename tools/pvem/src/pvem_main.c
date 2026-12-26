#include "pvem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *prog) {
    fprintf(stderr,
        "PVEM v%s - Pro Virtual Emulator (x86-64 subset, GPL-3.0-or-later)\n"
        "Usage: %s [options] [flat_binary.bin]\n"
        "  --selftest    Run built-in x86-64 execution & UART test\n"
        "  -d            Trace every instruction\n"
        "  -r            Dump registers on exit\n"
        "  -m <kb>       Guest RAM size in KiB (default 1024)\n"
        "  -l <hexaddr>  Load address in hex (default 0x1000)\n",
        PVEM_VERSION, prog);
}

int main(int argc, char **argv) {
    int trace = 0, dump = 0, selftest = 0;
    size_t ram_kb = PVEM_DEFAULT_RAM_KB;
    uint64_t load_addr = 0x1000u;
    const char *bin_path = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--selftest") == 0) selftest = 1;
        else if (strcmp(argv[i], "-d") == 0) trace = 1;
        else if (strcmp(argv[i], "-r") == 0) dump = 1;
        else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) ram_kb = (size_t)strtoul(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "-l") == 0 && i + 1 < argc) load_addr = strtoull(argv[++i], NULL, 16);
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) { print_usage(argv[0]); return 0; }
        else bin_path = argv[i];
    }

    if (selftest) return pvem_selftest(trace, dump) == 0 ? 0 : 1;
    if (!bin_path) { print_usage(argv[0]); return 1; }

    pvem_vm_t vm;
    if (pvem_vm_setup(&vm, ram_kb, 1) != 0) {
        fprintf(stderr, "pvem: failed to allocate %zu KiB RAM\n", ram_kb);
        return 1;
    }
    vm.trace = trace;
    if (pvem_load_file(&vm, bin_path, load_addr) != 0) {
        fprintf(stderr, "pvem: failed to load '%s' at 0x%llx\n", bin_path, (unsigned long long)load_addr);
        pvem_vm_destroy(&vm);
        return 1;
    }
    int rc = pvem_cpu_run(&vm);
    if (dump || rc != PVEM_OK) pvem_dump_regs(&vm);
    int exit_code = (rc == PVEM_OK) ? vm.exit_code : 255;
    pvem_vm_destroy(&vm);
    return exit_code;
}
