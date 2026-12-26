/*
 * kernel64.c - Proel 1.0.0-x64 Main Kernel Entry
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../include/kernel64.h"
#include "../include/io64.h"
#include "../include/paging64.h"
#include "../include/proc64.h"
#include "../include/pelf64.h"
#include "../include/prinit_builtin.h"
#include "../include/ring3.h"
#include "../include/kbd64.h"
#include "../include/ata64.h"
#include "../include/profs64.h"
#include "../include/tty64.h"

extern uint8_t _kernel_end[];
extern void syscall64_entry(void);

void syscall64_init(void) {
    wrmsr(0xC0000081, ((uint64_t)0x0010ULL << 48) | ((uint64_t)0x0008ULL << 32));
    wrmsr(0xC0000082, (uint64_t)(uintptr_t)syscall64_entry);
    wrmsr(0xC0000084, 0x200ULL);
}

int64_t syscall64_dispatch(uint64_t num, uint64_t a1, uint64_t a2, uint64_t a3,
                           uint64_t a4, uint64_t a5, uint64_t a6) {
    (void)a4; (void)a5; (void)a6;
    switch (num) {
        case 2:  return sched64_exit((int)a1);
        case 3:  return sched64_fork();
        case 4:  return sched64_exec((const char *)(uintptr_t)a1, a2);
        case 5:  return sched64_waitpid((int)a1, (int *)(uintptr_t)a2);
        case 6:  return sched64_kill((int)a1);
        case 11: return sched64_getpid();
        case 14: return (int64_t)pit64_ticks();
        case 15: {
            if (a1 == 0) {
                char *dst = (char *)(uintptr_t)a2;
                if (a3 > 0) { dst[0] = kbd64_getc(); return 1; }
                return 0;
            }
            return -1;
        }
        case 16: {
            if (a1 == 1 || a1 == 2) {
                const char *s = (const char *)(uintptr_t)a2;
                for (uint64_t i = 0; i < a3; i++) tty64_putc(s[i]);
                return (int64_t)a3;
            }
            return -1;
        }
        default: return -38; /* ENOSYS */
    }
}

void kmain64(uint64_t mb_magic, uint64_t mb_info) {
    (void)mb_magic; (void)mb_info;
    serial64_init();
    vga64_clear();
    tty64_puts("Proel 1.0.0-x64 [Long Mode | Ring3 TSS | ProFS | GPLv3]\n");
    serial64_puts("[Proel] Booting x86_64 kernel 1.0.0-x64\n");

    gdt64_init();
    idt64_init();
    pic64_remap();
    pit64_init(100);
    pmm64_init(128ULL * 1024ULL * 1024ULL, (uint64_t)(uintptr_t)_kernel_end);
    vmm64_init();
    syscall64_init();
    sched64_init();
    ata64_init();
    profs64_mount();
    tty64_init();

    profs64_create("README", "Welcome to ProOS 1.0 (ProFS persistent storage)", 49);

    tty64_puts("PMM free frames: ");
    vga64_put_dec(pmm64_free_count());
    tty64_puts("\n[Proel] initializing direct prinit...\n");
    prinit_direct_boot(0, 0);
    tty64_shell_loop();
}
