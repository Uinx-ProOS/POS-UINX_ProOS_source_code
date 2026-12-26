#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "pcc.h"
#include "parser.h"
#include "codegen.h"
#include "preproc.h"
#include "target.h"

#define PCC_VERSION "0.7.0"

static int ends_with(const char *s, const char *suf) {
    size_t ls = strlen(s), lf = strlen(suf);
    return ls >= lf && strcmp(s + ls - lf, suf) == 0;
}
static const char *find_pas(void) {
    if (access("./build/host_tool/pas", X_OK) == 0) return "./build/host_tool/pas";
    if (access("./build/pas", X_OK) == 0) return "./build/pas";
    return "pas";
}
static int is_valid_mode(const char *m) {
    return strcmp(m, "i8086") == 0 || strcmp(m, "i386") == 0 ||
           strcmp(m, "i686") == 0  || strcmp(m, "amd64") == 0 ||
           strcmp(m, "x86_64") == 0 || strcmp(m, "arm32") == 0 ||
           strcmp(m, "arm64") == 0 || strcmp(m, "riscv32") == 0 ||
           strcmp(m, "riscv64") == 0;
}
static int is_x86_mode(const char *m) {
    return strcmp(m, "i8086") == 0 || strcmp(m, "i386") == 0 ||
           strcmp(m, "i686") == 0  || strcmp(m, "amd64") == 0 ||
           strcmp(m, "x86_64") == 0;
}
static void make_obj_name(const char *in_path, char *buf, size_t cap) {
    const char *base = strrchr(in_path, '/');
    base = base ? base + 1 : in_path;
    snprintf(buf, cap, "%s", base);
    char *dot = strrchr(buf, '.');
    if (dot) snprintf(dot, cap - (size_t)(dot - buf), ".o");
    else {
        size_t l = strlen(buf);
        if (l + 3 < cap) { buf[l] = '.'; buf[l+1] = 'o'; buf[l+2] = '\0'; }
    }
}
static void pcc_help(void) {
    puts("Usage: pcc [options] file...");
    puts("Options:");
    puts("  -pass-exit-codes         Exit with highest error code from a phase.");
    puts("  --help                   Display this information.");
    puts("  --target-help            Display target specific command line options.");
    puts("  --version                Display compiler version information.");
    puts("  -dumpspecs               Display all of the built in spec strings.");
    puts("  -dumpversion             Display the version of the compiler.");
    puts("  -dumpmachine             Display the compiler's target processor.");
    puts("  -print-search-dirs       Display the directories in the compiler's search path.");
    puts("  --list-targets           List supported target triples and formats.");
    puts("  --print-target-triple    Print target triple (respects --target=).");
    puts("  --target=<triple>        Select target format/ABI.");
    puts("  --mode=<arch>            Cross-mode: i8086 | i386 | i686 | amd64 | x86_64");
    puts("  -m16 / -m32 / -m64       Shorthand for --mode=i8086 / i386 / amd64.");
    puts("  -std=<standard>          Assume that the input sources are for <standard>.");
    puts("  -v                       Display the programs invoked by the compiler.");
    puts("  -E                       Preprocess only; do not compile, assemble or link.");
    puts("  -S                       Compile only; do not assemble or link.");
    puts("  -c                       Compile and assemble, but do not link.");
    puts("  -o <file>                Place the output into <file>.");
    puts("  -shared                  Create a shared library.");
    puts("  -pipe                    Use pipes rather than intermediate files.");
    puts("");
    puts("For bug reporting instructions, see the ProOS repository.");
}

static int compile_one(const char *in_path, const char *out_path,
                       const char *mode, const char *target,
                       int is_shared, int asm_only, int compile_only, int verbose) {
    if (access(in_path, R_OK) != 0) {
        fprintf(stderr, "pcc: error: %s: No such file or directory\n", in_path);
        return 1;
    }
    int want_asm = asm_only;
    const char *eff_target = target;
    if (!want_asm && !eff_target) {
        if (compile_only || ends_with(out_path, ".pelf") || ends_with(out_path, ".o") || ends_with(out_path, ".so")) {
            eff_target = (strcmp(mode, "amd64") == 0 || strcmp(mode, "x86_64") == 0)
                         ? "uinx-pro-x64-pelf" : "uinx-pro-pelf";
        } else {
            want_asm = 1;
        }
    }
    if (verbose) fprintf(stderr, "Target: %s\npcc version %s (%s -> %s)\n",
                         eff_target ? eff_target : "x86_64-proos-pelf", PCC_VERSION, in_path, out_path);
    char *src = preprocess_file(in_path);
    Func *funcs = parse_program(src);
    const char *tmpd = getenv("TMPDIR");
    if (!tmpd) tmpd = "/tmp";
    char stage[512];
    snprintf(stage, sizeof(stage), "%s/pcc_stage_%ld.asm", tmpd, (long)getpid());
    const char *asm_path = want_asm ? out_path : stage;
    FILE *out = fopen(asm_path, "w");
    if (!out) { perror(asm_path); free(src); return 1; }
    codegen_set_compile_only(compile_only);
    codegen_program_mode(funcs, out, mode, is_shared);
    fclose(out);
    free(src);
    if (want_asm) return 0;
    if (!is_x86_mode(mode)) {
        fprintf(stderr, "pcc: error: binary encoding for --mode=%s is not implemented in pas yet (use -S)\n", mode);
        unlink(stage);
        return 1;
    }
    char mode_arg[64], tgt_arg[128];
    snprintf(mode_arg, sizeof(mode_arg), "--mode=%s", mode);
    snprintf(tgt_arg, sizeof(tgt_arg), "--target=%s", eff_target);
    const char *pas_bin = find_pas();
    pid_t pid = fork();
    if (pid == 0) {
        char *args[] = {(char *)pas_bin, mode_arg, tgt_arg, (char *)asm_path, (char *)out_path, NULL};
        execvp(pas_bin, args);
        _exit(127);
    }
    int st = 0;
    int fail = (pid < 0 || waitpid(pid, &st, 0) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0);
    unlink(stage);
    if (fail) {
        fprintf(stderr, "pcc: error: assembler stage failed for %s\n", in_path);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    int is_shared = 0, asm_only = 0, preproc_only = 0, compile_only = 0, print_triple = 0, verbose = 0;
    const char *target = NULL, *mode = NULL, *out_path = NULL;
    const char *inputs[64];
    int in_count = 0;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0 || strcmp(a, "--target-help") == 0) { pcc_help(); return 0; }
        else if (strcmp(a, "--version") == 0 || strcmp(a, "-version") == 0) {
            puts("pcc (ProOS) " PCC_VERSION);
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This is free software; see the source for copying conditions.  There is NO");
            puts("warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.");
            return 0;
        }
        else if (strcmp(a, "-v") == 0) {
            verbose = 1;
            if (argc == 2) {
                fputs("Using built-in specs.\n", stderr);
                fputs("Target: x86_64-proos-pelf\n", stderr);
                fputs("Thread model: posix\n", stderr);
                fputs("pcc version " PCC_VERSION " (ProOS)\n", stderr);
                return 0;
            }
        }
        else if (strcmp(a, "-dumpversion") == 0 || strcmp(a, "-dumpfullversion") == 0) { puts(PCC_VERSION); return 0; }
        else if (strcmp(a, "-dumpmachine") == 0 || strcmp(a, "--print-target-triple") == 0) { print_triple = 1; }
        else if (strcmp(a, "-dumpspecs") == 0) { puts("*cc1:\n-m64 -target x86_64-proos-pelf"); return 0; }
        else if (strcmp(a, "-print-search-dirs") == 0) {
            puts("install: /usr/local/lib/pcc/" PCC_VERSION "/");
            puts("programs: =./build/host_tool/:/usr/local/bin/");
            puts("libraries: =./plibc/:/usr/local/lib/");
            return 0;
        }
        else if (strcmp(a, "--list-targets") == 0) { print_targets(); return 0; }
        else if (strcmp(a, "-shared") == 0) is_shared = 1;
        else if (strcmp(a, "-c") == 0) compile_only = 1;
        else if (strcmp(a, "-fPIC") == 0 || strcmp(a, "-fpic") == 0 || strcmp(a, "-g") == 0 || strcmp(a, "-pipe") == 0 || strcmp(a, "-pass-exit-codes") == 0) continue;
        else if (strcmp(a, "-E") == 0) preproc_only = 1;
        else if (strcmp(a, "--assembly") == 0 || strcmp(a, "-S") == 0) asm_only = 1;
        else if (strcmp(a, "-m16") == 0) mode = "i8086";
        else if (strcmp(a, "-m32") == 0) mode = "i386";
        else if (strcmp(a, "-m64") == 0) mode = "amd64";
        else if (strncmp(a, "--target=", 9) == 0) target = a + 9;
        else if (strncmp(a, "--mode=", 7) == 0)   mode = a + 7;
        else if (strcmp(a, "-o") == 0 && i + 1 < argc) out_path = argv[++i];
        else if ((strcmp(a, "-I") == 0 || strcmp(a, "-L") == 0 || strcmp(a, "-l") == 0 || strcmp(a, "-D") == 0 || strcmp(a, "-x") == 0) && i + 1 < argc) { i++; continue; }
        else if (strncmp(a, "-I", 2) == 0 || strncmp(a, "-L", 2) == 0 || strncmp(a, "-l", 2) == 0 ||
                 strncmp(a, "-D", 2) == 0 || strncmp(a, "-O", 2) == 0 || strncmp(a, "-W", 2) == 0 ||
                 strncmp(a, "-std=", 5) == 0 || strncmp(a, "-Wl,", 4) == 0 ||
                 strncmp(a, "-Wa,", 4) == 0 || strncmp(a, "-Wp,", 4) == 0 ||
                 strncmp(a, "-U", 2) == 0 || strcmp(a, "-ffreestanding") == 0 ||
                 strcmp(a, "-nostdlib") == 0 || strcmp(a, "-nostdinc") == 0 ||
                 strcmp(a, "-fno-pie") == 0 || strcmp(a, "-no-pie") == 0 ||
                 strcmp(a, "-static") == 0 || strncmp(a, "-fstack-protector", 17) == 0 ||
                 strncmp(a, "-fvisibility=", 13) == 0) continue;
        else if (a[0] == '-' && a[1] != '\0') { fprintf(stderr, "pcc: error: unrecognized command-line option '%s'\n", a); return 1; }
        else if (in_count < 64) inputs[in_count++] = a;
    }

    if (print_triple) {
        const TargetSpec *pts = target ? find_target(target) : find_target("uinx-pro-x64-pelf");
        if (!pts) { fprintf(stderr, "pcc: error: unknown --target=%s\n", target); return 1; }
        puts(target_triple(pts));
        return 0;
    }
    if (in_count == 0) {
        fprintf(stderr, "pcc: fatal error: no input files\ncompilation terminated.\n");
        return 1;
    }
    if (compile_only && out_path && in_count > 1) {
        fprintf(stderr, "pcc: fatal error: cannot specify '-o' with '-c', '-S' or '-E' with multiple files\ncompilation terminated.\n");
        return 1;
    }
    if (preproc_only) {
        char *pp = preprocess_file(inputs[0]);
        if (out_path && strcmp(out_path, "-") != 0) {
            FILE *fp = fopen(out_path, "w");
            if (!fp) { perror(out_path); free(pp); return 1; }
            fputs(pp, fp); fclose(fp);
        } else fputs(pp, stdout);
        free(pp); return 0;
    }
    const TargetSpec *ts = NULL;
    if (target) {
        ts = find_target(target);
        if (!ts) { fprintf(stderr, "pcc: error: unknown --target=%s\n", target); return 1; }
    }
    if (!mode) mode = (ts && ts->default_bits != 0 && ts->default_bits != 64) ? "i386" : "amd64";
    if (!is_valid_mode(mode)) { fprintf(stderr, "pcc: error: unrecognized argument in option '--mode=%s'\n", mode); return 1; }

    /* Legacy two-positional form: pcc in.c out.asm */
    if (!out_path && !compile_only && in_count == 2 && !ends_with(inputs[1], ".c")) {
        return compile_one(inputs[0], inputs[1], mode, target, is_shared, asm_only, 0, verbose);
    }

    for (int i = 0; i < in_count; i++) {
        char auto_out[256];
        const char *op = out_path;
        if (!op) {
            if (compile_only) {
                make_obj_name(inputs[i], auto_out, sizeof(auto_out));
                op = auto_out;
            } else {
                op = asm_only ? "a.s" : "a.pelf";
            }
        }
        if (compile_one(inputs[i], op, mode, target, is_shared, asm_only, compile_only, verbose) != 0)
            return 1;
    }
    return 0;
}
