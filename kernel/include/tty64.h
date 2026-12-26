#ifndef _PROEL_TTY64_H
#define _PROEL_TTY64_H
#include <stdint.h>

void tty64_init(void);
void tty64_puts(const char *s);
void tty64_putc(char c);
void tty64_shell_loop(void);

#endif
