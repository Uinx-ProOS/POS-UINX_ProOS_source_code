#ifndef _PTLIBC_STDINT_H
#define _PTLIBC_STDINT_H

/* ProOS x86_64 LP64 fundamental types */
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long               int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long      uint64_t;

typedef int64_t            intptr_t;
typedef uint64_t           uintptr_t;
typedef uint64_t           size_t;
typedef int64_t            ssize_t;
typedef int64_t            off_t;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif
