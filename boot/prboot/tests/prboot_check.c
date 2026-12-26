#include <stdio.h>
#include <string.h>
#include "../include/prboot.h"

int main(void) {
    unsigned char img[sizeof(PrbootPelfHdr) + 16];
    memset(img, 0, sizeof(img));

    PrbootPelfHdr h;
    memset(&h, 0, sizeof(h));
    h.magic     = PELF_MAGIC_VAL;
    h.version   = 1;
    h.type      = PELF_TYPE_KERN;
    h.arch      = 64;
    h.entry     = 0x00100000u;
    h.code_off  = sizeof(PrbootPelfHdr);
    h.code_size = 16;
    memcpy(img, &h, sizeof(h));

    PrbootInfo64 info;
    int rc = prboot_prepare_kernel(img, sizeof(img), 256ULL * 1024ULL * 1024ULL, &info);
    printf("[prboot %s] 64-bit kernel rc=%d | magic=0x%08x | entry=0x%llx | mem=%llu MiB\n",
           PRBOOT_VERSION, rc, info.magic,
           (unsigned long long)info.kernel_entry,
           (unsigned long long)(info.mem_bytes / (1024ULL * 1024ULL)));
    if (rc != 0 || info.magic != PRBOOT_MAGIC) return 1;

    h.arch = 32;
    memcpy(img, &h, sizeof(h));
    int rc32 = prboot_prepare_kernel(img, sizeof(img), 256ULL * 1024ULL * 1024ULL, &info);
    printf("[prboot] 32-bit kernel reject rc=%d (expected -9)\n", rc32);
    return (rc32 == -9) ? 0 : 1;
}
