#include "../include/plibc.h"

const char *plibc_version(void) { return PLIBC_VERSION; }
int plibc_abi_check(int expected) { return (expected == PLIBC_ABI_VERSION) ? 0 : -1; }
