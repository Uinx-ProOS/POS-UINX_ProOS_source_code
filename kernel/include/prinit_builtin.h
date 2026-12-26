#ifndef _PROEL_PRINIT_BUILTIN_H
#define _PROEL_PRINIT_BUILTIN_H

#include <stdint.h>

void prinit_builtin_main(void);
void prinit_direct_boot(const void *embedded_pelf, uint64_t embedded_len);

#endif
