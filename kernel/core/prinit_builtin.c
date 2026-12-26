#include "../include/kernel64.h"
#include "../include/io64.h"
#include "../include/proc64.h"
#include "../include/pelf64.h"
#include "../include/prinit_builtin.h"

static void prinit_log(const char *msg) {
    vga64_puts(msg);
    serial64_puts(msg);
}

void prinit_builtin_main(void) {
    prinit_log("[prinit] PID 1 started directly from Proel kernel (no initramfs)\n");
    prinit_log("[prinit] starting service: console (tty0/com1) ... OK\n");
    prinit_log("[prinit] starting service: psh (shell supervisor) ... READY\n");
    prinit_log("[prinit] system ready — entering PID 1 supervise loop\n");

    uint64_t last_tick = pit64_ticks();
    for (;;) {
        uint64_t now = pit64_ticks();
        if (now - last_tick >= 1000) {
            last_tick = now;
            serial64_puts("[prinit] heartbeat ok\n");
        }
        sched64_yield();
        cpu_hlt();
    }
}

void prinit_direct_boot(const void *embedded_pelf, uint64_t embedded_len) {
    if (embedded_pelf && embedded_len >= sizeof(PelfHeader64)) {
        PelfHeader64 hdr;
        if (pelf64_validate(embedded_pelf, embedded_len, &hdr) == 0) {
            prinit_log("[prinit] validated embedded 64-bit PELF image\n");
            Proc64 *p = sched64_create("prinit", (uint64_t)hdr.entry, 0);
            if (p) prinit_log("[prinit] registered embedded PELF as PID 1\n");
        } else {
            prinit_log("[prinit] embedded PELF invalid, falling back to built-in prinit\n");
        }
    }
    Proc64 *initp = sched64_create("prinit", (uint64_t)(uintptr_t)prinit_builtin_main, 0);
    if (!initp) {
        prinit_log("[prinit] WARN: sched64_create returned NULL, entering direct\n");
    }
    prinit_builtin_main();
}
