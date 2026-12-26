#ifndef _PROOS_PSEC_H
#define _PROOS_PSEC_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Constant-time memory wipe resistant to dead-store elimination */
static inline void psec_zero(void *ptr, size_t len) {
    if (!ptr || len == 0) return;
    volatile uint8_t *p = (volatile uint8_t *)ptr;
    while (len--) *p++ = 0;
}

/* Checked unsigned addition (returns 0 on overflow, 1 on success) */
static inline int psec_checked_add(size_t a, size_t b, size_t *out) {
    if (!out || a > SIZE_MAX - b) return 0;
    *out = a + b;
    return 1;
}

/* Checked unsigned multiplication (returns 0 on overflow, 1 on success) */
static inline int psec_checked_mul(size_t a, size_t b, size_t *out) {
    if (!out) return 0;
    if (a != 0 && b > SIZE_MAX / a) return 0;
    *out = a * b;
    return 1;
}

/* Bounded memory copy (returns 0 on invalid/overflowing args, 1 on success) */
static inline int psec_memcpy(void *dst, size_t dst_cap, const void *src, size_t n) {
    if (!dst || !src || n > dst_cap) return 0;
    if (n > 0) memmove(dst, src, n);
    return 1;
}

/* Safe NUL-terminated string copy (always terminates if dst_cap > 0) */
static inline size_t psec_strlcpy(char *dst, const char *src, size_t dst_cap) {
    if (!dst || !src || dst_cap == 0) return 0;
    size_t slen = strlen(src);
    size_t copy = (slen >= dst_cap) ? (dst_cap - 1) : slen;
    memcpy(dst, src, copy);
    dst[copy] = '\0';
    return slen;
}

/* Safe NUL-terminated string append (never overflows dst_cap) */
static inline size_t psec_strlcat(char *dst, const char *src, size_t dst_cap) {
    if (!dst || !src || dst_cap == 0) return 0;
    size_t dlen = strnlen(dst, dst_cap);
    size_t slen = strlen(src);
    if (dlen >= dst_cap) return dst_cap + slen;
    size_t rem = dst_cap - dlen - 1;
    size_t copy = (slen > rem) ? rem : slen;
    memcpy(dst + dlen, src, copy);
    dst[dlen + copy] = '\0';
    return dlen + slen;
}

/* Validate relative path against directory traversal ("..") */
static inline int psec_is_safe_path(const char *path) {
    if (!path || path[0] == '\0') return 0;
    if (strstr(path, "..") != NULL) return 0;
    return 1;
}

#endif
