#include "memprot/uaccess64.h"
#include <string.h>

int uaccess64_valid_range(uint64_t user_addr, size_t len) {
    if (len == 0) return 1;
    if (user_addr < UACCESS64_USER_MIN || user_addr > UACCESS64_USER_MAX) return 0;
    uint64_t end = user_addr + (uint64_t)len - 1ULL;
    if (end < user_addr || end > UACCESS64_USER_MAX) return 0;
    return 1;
}

int uaccess64_copy_from_user(void *kdst, const void *usrc, size_t len, uint64_t usrc_vaddr) {
    if (!kdst || !usrc || !uaccess64_valid_range(usrc_vaddr, len)) return -1;
    memcpy(kdst, usrc, len);
    return 0;
}

int uaccess64_copy_to_user(void *udst, const void *ksrc, size_t len, uint64_t udst_vaddr) {
    if (!udst || !ksrc || !uaccess64_valid_range(udst_vaddr, len)) return -1;
    memcpy(udst, ksrc, len);
    return 0;
}
