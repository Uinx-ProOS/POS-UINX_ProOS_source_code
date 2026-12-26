#ifndef PROOS_DRV_PTY64_H
#define PROOS_DRV_PTY64_H

#include <stdint.h>

#define PTY64_SZ 256

typedef struct {
    uint8_t  canon;
    uint8_t  echo;
    uint8_t  m2s[PTY64_SZ];
    uint16_t m2s_len;
    uint8_t  s2m[PTY64_SZ];
    uint16_t s2m_len;
    uint8_t  line[PTY64_SZ];
    uint16_t line_len;
} pty64_t;

void pty64_init(pty64_t *p);
int  pty64_master_write(pty64_t *p, const char *data, uint16_t len);
int  pty64_slave_read(pty64_t *p, char *dst, uint16_t max_len);
int  pty64_master_read(pty64_t *p, char *dst, uint16_t max_len);

#endif
