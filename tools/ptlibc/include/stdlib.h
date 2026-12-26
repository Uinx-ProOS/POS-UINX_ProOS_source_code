#ifndef _PTLIBC_STDLIB_H
#define _PTLIBC_STDLIB_H
#include "stdint.h"
int atoi(const char *s);
char *itoa(int v, char *buf, int base);
int abs(int v);
void *malloc(size_t size);
void *calloc(size_t n, size_t size);
void free(void *ptr);
#endif
