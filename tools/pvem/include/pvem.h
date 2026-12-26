#ifndef PROOS_PVEM_H
#define PROOS_PVEM_H

#include <stdint.h>
#include <stddef.h>

#define PVEM_VERSION "0.1.0"
#define PVEM_DEFAULT_RAM_KB 1024u
#define PVEM_SECTOR_SIZE 512u
#define PVEM_UART_PORT 0x3F8u
#define PVEM_UART_LSR  0x3FDu
#define PVEM_PORT_EXIT 0x501u

/* x86-64 GPR indices */
enum {
    REG_RAX = 0, REG_RCX, REG_RDX, REG_RBX,
    REG_RSP, REG_RBP, REG_RSI, REG_RDI,
    REG_R8,  REG_R9,  REG_R10, REG_R11,
    REG_R12, REG_R13, REG_R14, REG_R15
};

/* CPU flags */
#define PVEM_FLAG_CF (1ULL << 0)
#define PVEM_FLAG_ZF (1ULL << 6)
#define PVEM_FLAG_SF (1ULL << 7)
#define PVEM_FLAG_IF (1ULL << 9)
#define PVEM_FLAG_OF (1ULL << 11)

/* Fault codes */
typedef enum {
    PVEM_OK = 0,
    PVEM_HALTED = 1,
    PVEM_FAULT_OOB = -1,
    PVEM_FAULT_UD = -2,
    PVEM_FAULT_DIV0 = -3,
    PVEM_FAULT_STACK = -4,
    PVEM_FAULT_STEP_LIMIT = -5
} pvem_status_t;

typedef struct {
    uint8_t  out_buf[1024];
    size_t   out_len;
    int      echo_stdout;
    uint8_t  in_buf[256];
    size_t   in_head;
    size_t   in_tail;
    uint64_t tx_bytes;
} pvem_uart_t;

typedef struct {
    uint8_t *data;
    uint32_t sectors;
    uint64_t reads;
    uint64_t writes;
} pvem_disk_t;

typedef struct {
    uint64_t    regs[16];
    uint64_t    rip;
    uint64_t    rflags;
    uint64_t    steps;
    uint64_t    max_steps;
    int         halted;
    int         exit_code;
    int         trace;
    int         fault;
    uint8_t    *ram;
    size_t      ram_size;
    pvem_uart_t uart;
    pvem_disk_t disk;
} pvem_vm_t;

/* Memory */
int  pvem_mem_init(pvem_vm_t *vm, size_t ram_bytes);
void pvem_mem_free(pvem_vm_t *vm);
int  pvem_mem_read8(const pvem_vm_t *vm, uint64_t addr, uint8_t *out);
int  pvem_mem_write8(pvem_vm_t *vm, uint64_t addr, uint8_t val);
int  pvem_mem_read32(const pvem_vm_t *vm, uint64_t addr, uint32_t *out);
int  pvem_mem_read64(const pvem_vm_t *vm, uint64_t addr, uint64_t *out);
int  pvem_mem_write64(pvem_vm_t *vm, uint64_t addr, uint64_t val);
int  pvem_mem_load(pvem_vm_t *vm, uint64_t addr, const uint8_t *src, size_t len);

/* Devices */
void pvem_uart_init(pvem_uart_t *u, int echo_stdout);
void pvem_port_out8(pvem_vm_t *vm, uint16_t port, uint8_t val);
uint8_t pvem_port_in8(pvem_vm_t *vm, uint16_t port);
int  pvem_disk_init(pvem_disk_t *d, uint32_t sectors);
void pvem_disk_free(pvem_disk_t *d);
int  pvem_disk_read(pvem_disk_t *d, uint32_t lba, uint8_t out[PVEM_SECTOR_SIZE]);
int  pvem_disk_write(pvem_disk_t *d, uint32_t lba, const uint8_t in[PVEM_SECTOR_SIZE]);

/* CPU */
void pvem_vm_init(pvem_vm_t *vm);
int  pvem_vm_setup(pvem_vm_t *vm, size_t ram_kb, int echo_stdout);
void pvem_vm_destroy(pvem_vm_t *vm);
int  pvem_cpu_step(pvem_vm_t *vm);
int  pvem_cpu_run(pvem_vm_t *vm);
void pvem_dump_regs(const pvem_vm_t *vm);

/* Loader */
int  pvem_load_file(pvem_vm_t *vm, const char *path, uint64_t load_addr);
int  pvem_selftest(int trace, int dump_regs);

#endif
