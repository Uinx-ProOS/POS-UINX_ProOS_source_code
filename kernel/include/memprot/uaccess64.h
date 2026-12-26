#ifndef PROOS_MEMPROT_UACCESS64_H
#define PROOS_MEMPROT_UACCESS64_H
#include <stdint.h>
#include <stddef.h>
#define UACCESS64_USER_MIN 0x0000000000001000ULL
#define UACCESS64_USER_MAX 0x00007FFFFFFFFFFFULL
int uaccess64_valid_range(uint64_t user_addr, size_t len);
int uaccess64_copy_from_user(void *kdst, const void *usrc, size_t len, uint64_t usrc_vaddr);
int uaccess64_copy_to_user(void *udst, const void *ksrc, size_t len, uint64_t udst_vaddr);
#endif
