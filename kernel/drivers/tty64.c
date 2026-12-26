/*
 * tty64.c - Interactive TTY & built-in kernel rescue shell for Proel 1.0
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../include/kernel64.h"
#include "../include/kbd64.h"
#include "../include/tty64.h"
#include "../include/profs64.h"
#include "../include/proc64.h"
#include "../include/ata64.h"

#define TTY_LINE_MAX 128

static int tty_streq(const char *a, const char *b) {
    while (*a && *b) { if (*a != *b) return 0; a++; b++; }
    return *a == *b;
}

static int tty_starts(const char *s, const char *pfx) {
    while (*pfx) { if (*s++ != *pfx++) return 0; }
    return 1;
}

static uint32_t tty_strlen(const char *s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

void tty64_putc(char c) {
    serial64_putc(c);
    char s[2] = { c, '\0' };
    vga64_puts(s);
}

void tty64_puts(const char *s) {
    serial64_puts(s);
    vga64_puts(s);
}

static void ls_cb(const char *name, uint32_t size) {
    tty64_puts("  ");
    tty64_puts(name);
    tty64_puts(" (");
    vga64_put_dec(size);
    tty64_puts(" bytes)\n");
}

static void tty_readline(char *buf, int max_len) {
    int pos = 0;
    for (;;) {
        char c = kbd64_getc();
        if (c == '\r' || c == '\n') {
            tty64_putc('\n');
            buf[pos] = '\0';
            return;
        }
        if (c == '\b' || c == 127) {
            if (pos > 0) {
                pos--;
                tty64_puts("\b \b");
            }
            continue;
        }
        if (pos + 1 < max_len && c >= 32 && c < 127) {
            buf[pos++] = c;
            tty64_putc(c);
        }
    }
}

static void tty_exec(const char *line) {
    if (!line[0]) return;
    if (tty_streq(line, "help")) {
        tty64_puts("Commands: help uname mem ls cat <f> write <f> <txt> rm <f> halt\n");
    } else if (tty_streq(line, "uname")) {
        tty64_puts("ProOS Proel 1.0.0-x64 x86_64 GPL-3.0-or-later\n");
    } else if (tty_streq(line, "mem")) {
        tty64_puts("PMM free frames: ");
        vga64_put_dec(pmm64_free_count());
        tty64_puts("\n");
    } else if (tty_streq(line, "disk")) {
        tty64_puts(ata64_present() ? "ATA PIO primary master: ONLINE\n" : "ATA PIO: memory-backed fallback\n");
    } else if (tty_streq(line, "ls")) {
        int n = profs64_list(ls_cb);
        if (n == 0) tty64_puts("  (empty)\n");
    } else if (tty_starts(line, "cat ")) {
        char data[513];
        int n = profs64_read(line + 4, data, 512);
        if (n < 0) tty64_puts("cat: file not found\n");
        else { data[n] = '\0'; tty64_puts(data); tty64_putc('\n'); }
    } else if (tty_starts(line, "write ")) {
        const char *p = line + 6;
        char name[32];
        int ni = 0;
        while (*p && *p != ' ' && ni + 1 < 32) name[ni++] = *p++;
        name[ni] = '\0';
        if (*p == ' ') p++;
        if (profs64_create(name, p, tty_strlen(p)) == 0) tty64_puts("OK\n");
        else tty64_puts("write: failed\n");
    } else if (tty_starts(line, "rm ")) {
        if (profs64_unlink(line + 3) == 0) tty64_puts("removed\n");
        else tty64_puts("rm: not found\n");
    } else if (tty_streq(line, "halt")) {
        tty64_puts("System halted.\n");
        for (;;) __asm__ volatile("cli; hlt");
    } else {
        tty64_puts("unknown command: ");
        tty64_puts(line);
        tty64_putc('\n');
    }
}

void tty64_init(void) {
    kbd64_init();
}

void tty64_shell_loop(void) {
    char line[TTY_LINE_MAX];
    tty64_puts("\nProOS 1.0 TTY ready. Type 'help'.\n");
    for (;;) {
        tty64_puts("proos# ");
        tty_readline(line, TTY_LINE_MAX);
        tty_exec(line);
    }
}
