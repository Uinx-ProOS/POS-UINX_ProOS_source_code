#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "../include/proel_pelf.h"
#include "../include/proel_syscall.h"

int main(void) {
    const char *msg = "[Proel] x86_64 syscall WRITE OK!\n";
    long w = proel_syscall_dispatch(PROEL_SYS_WRITE, 1, (uintptr_t)msg, strlen(msg));
    printf("Syscall GETPID=%ld | WRITE=%ld | UPTIME=%ld | UNIMPL=%ld\n",
           proel_syscall_dispatch(PROEL_SYS_GETPID, 0, 0, 0),
           w,
           proel_syscall_dispatch(PROEL_SYS_UPTIME, 0, 0, 0),
           proel_syscall_dispatch(999, 0, 0, 0));

    unsigned char img[sizeof(ProelPelfHeader) + 4];
    memset(img, 0, sizeof(img));
    ProelPelfHeader hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.magic     = PROEL_PELF_MAGIC;
    hdr.version   = 1;
    hdr.type      = PROEL_PELF_EXEC;
    hdr.arch      = 64;
    hdr.entry     = 0x1000;
    hdr.code_off  = sizeof(ProelPelfHeader);
    hdr.code_size = 4;
    hdr.sym_count = 0;
    memcpy(img, &hdr, sizeof(hdr));
    img[sizeof(hdr) + 0] = 0x90; /* nop */
    img[sizeof(hdr) + 1] = 0x90;
    img[sizeof(hdr) + 2] = 0x0F; /* syscall */
    img[sizeof(hdr) + 3] = 0x05;

    ProelPelfHeader out;
    int rc = proel_pelf_validate(img, sizeof(img), &out);
    printf("PELF validate rc=%d | magic=0x%08x | arch=%u-bit | entry=0x%x | code=%uB\n",
           rc, out.magic, out.arch, out.entry, out.code_size);
    if (rc != 0) return 1;

    /* Confirm 32-bit OS image is strictly rejected */
    hdr.arch = 32;
    memcpy(img, &hdr, sizeof(hdr));
    int rc32 = proel_pelf_validate(img, sizeof(img), &out);
    printf("PELF 32-bit reject rc=%d (expected -9)\n", rc32);
    return (rc32 == -9) ? 0 : 1;
}
