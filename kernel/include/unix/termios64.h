#ifndef PROOS_TERMIOS64_H
#define PROOS_TERMIOS64_H

#include <stdint.h>

#define TTY_LINE_MAX   256u
#define TTY_OUT_MAX    1024u

/* c_iflag */
#define ICRNL   0x0001u
#define IGNCR   0x0002u

/* c_oflag */
#define OPOST   0x0001u
#define ONLCR   0x0002u

/* c_lflag */
#define ISIG    0x0001u
#define ICANON  0x0002u
#define ECHO    0x0004u
#define ECHOE   0x0008u
#define ECHOK   0x0010u

/* Control characters */
#define CTRL_C  0x03
#define CTRL_D  0x04
#define CTRL_H  0x08
#define CTRL_U  0x15
#define CTRL_W  0x17
#define DEL_CH  0x7F

typedef struct {
    uint32_t c_iflag;
    uint32_t c_oflag;
    uint32_t c_lflag;
    uint8_t  vintr;
    uint8_t  veof;
    uint8_t  verase;
    uint8_t  vkill;
    uint8_t  vwerase;
} termios64_t;

typedef struct {
    termios64_t term;
    char        edit_buf[TTY_LINE_MAX];
    uint32_t    edit_len;
    char        ready_buf[TTY_OUT_MAX];
    uint32_t    ready_head;
    uint32_t    ready_tail;
    uint32_t    ready_count;
    char        echo_buf[TTY_OUT_MAX];
    uint32_t    echo_len;
    int         pending_sig;
    int         eof_pending;
    int32_t     fg_pgid;
} tty_ldisc_t;

void tty_ldisc_init(tty_ldisc_t *ld);
void tty_ldisc_set_raw(tty_ldisc_t *ld);
void tty_ldisc_set_canonical(tty_ldisc_t *ld);
int  tty_ldisc_input_char(tty_ldisc_t *ld, char ch);
int  tty_ldisc_read(tty_ldisc_t *ld, char *out, uint32_t max_len);
int  tty_ldisc_drain_echo(tty_ldisc_t *ld, char *out, uint32_t max_len);
int  tty_ldisc_take_signal(tty_ldisc_t *ld);

#endif
