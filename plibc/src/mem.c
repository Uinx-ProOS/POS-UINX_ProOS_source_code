#include "../include/plibc.h"
#include <sys/mman.h>

void *plibc_mmap_anon(size_t len) {
    void *p = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return (p == MAP_FAILED) ? NULL : p;
}
int plibc_munmap(void *addr, size_t len) {
    return munmap(addr, len);
}
