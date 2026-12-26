#ifndef _PROEL_RING3_H
#define _PROEL_RING3_H
#include <stdint.h>

#define GDT_KERNEL_CS  0x08u
#define GDT_KERNEL_DS  0x10u
#define GDT_USER_CS    0x1Bu /* 0x18 | RPL 3 */
#define GDT_USER_DS    0x23u /* 0x20 | RPL 3 */
#define GDT_TSS_SEL    0x28u

void gdt64_set_kernel_stack(uint64_t rsp0);
void ring3_enter(uint64_t user_rip, uint64_t user_rsp);
void ring3_launch_prinit(uint64_t user_rip, uint64_t user_stack_top, uint64_t kstack_top);

#endif
