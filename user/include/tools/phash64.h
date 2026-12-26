#ifndef PROOS_TOOLS_PHASH64_H
#define PROOS_TOOLS_PHASH64_H
#include <stdint.h>
#include <stddef.h>
uint64_t phash64_fnv1a(const void *data, size_t len);
#endif
