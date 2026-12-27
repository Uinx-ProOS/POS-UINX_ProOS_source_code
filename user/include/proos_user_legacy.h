#ifndef _PROOS_USER_LEGACY_H
#define _PROOS_USER_LEGACY_H
#include <stdint.h>
int  putchar(int c);
void putnl(void);
void putint(int v);
void puts_raw(const char *s);
int  mem_used(void);
int  mem_avail(void);
int  get_ticks(void);
const char *get_os_version(void);
#endif
