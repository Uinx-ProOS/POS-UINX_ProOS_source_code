#ifndef _PROEL_KBD64_H
#define _PROEL_KBD64_H
#include <stdint.h>

void kbd64_init(void);
void kbd64_irq_handler(void);
int  kbd64_poll(void);
char kbd64_getc(void);
int  kbd64_has_data(void);

#endif
