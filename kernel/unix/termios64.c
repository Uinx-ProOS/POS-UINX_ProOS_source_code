#include "unix/termios64.h"

static void emit_echo(tty_ldisc_t *ld, char ch) {
    if (ld->echo_len < TTY_OUT_MAX) {
        ld->echo_buf[ld->echo_len++] = ch;
    }
}

static void emit_echo_str(tty_ldisc_t *ld, const char *s) {
    while (*s) emit_echo(ld, *s++);
}

static void ready_push(tty_ldisc_t *ld, char ch) {
    if (ld->ready_count >= TTY_OUT_MAX) return;
    ld->ready_buf[ld->ready_tail] = ch;
    ld->ready_tail = (ld->ready_tail + 1u) % TTY_OUT_MAX;
    ld->ready_count++;
}

static void flush_edit_buf(tty_ldisc_t *ld) {
    for (uint32_t i = 0; i < ld->edit_len; i++) {
        ready_push(ld, ld->edit_buf[i]);
    }
    ld->edit_len = 0;
}

void tty_ldisc_set_canonical(tty_ldisc_t *ld) {
    ld->term.c_iflag = ICRNL;
    ld->term.c_oflag = OPOST | ONLCR;
    ld->term.c_lflag = ISIG | ICANON | ECHO | ECHOE | ECHOK;
    ld->term.vintr   = CTRL_C;
    ld->term.veof    = CTRL_D;
    ld->term.verase  = DEL_CH;
    ld->term.vkill   = CTRL_U;
    ld->term.vwerase = CTRL_W;
}

void tty_ldisc_set_raw(tty_ldisc_t *ld) {
    ld->term.c_iflag = 0;
    ld->term.c_oflag = 0;
    ld->term.c_lflag = 0;
}

void tty_ldisc_init(tty_ldisc_t *ld) {
    ld->edit_len = 0;
    ld->ready_head = 0;
    ld->ready_tail = 0;
    ld->ready_count = 0;
    ld->echo_len = 0;
    ld->pending_sig = 0;
    ld->eof_pending = 0;
    ld->fg_pgid = 1;
    tty_ldisc_set_canonical(ld);
}

int tty_ldisc_input_char(tty_ldisc_t *ld, char ch) {
    if (!ld) return -1;
    if ((ld->term.c_iflag & IGNCR) && ch == '\r') return 0;
    if ((ld->term.c_iflag & ICRNL) && ch == '\r') ch = '\n';

    if ((ld->term.c_lflag & ISIG) && (uint8_t)ch == ld->term.vintr) {
        ld->pending_sig = 2; /* SIGINT */
        ld->edit_len = 0;
        if (ld->term.c_lflag & ECHO) emit_echo_str(ld, "^C\r\n");
        return 1;
    }

    if (!(ld->term.c_lflag & ICANON)) {
        ready_push(ld, ch);
        if (ld->term.c_lflag & ECHO) emit_echo(ld, ch);
        return 0;
    }

    if ((uint8_t)ch == ld->term.veof) {
        if (ld->edit_len > 0) flush_edit_buf(ld);
        else ld->eof_pending = 1;
        return 0;
    }

    if ((uint8_t)ch == ld->term.verase || ch == CTRL_H) {
        if (ld->edit_len > 0) {
            ld->edit_len--;
            if (ld->term.c_lflag & ECHOE) emit_echo_str(ld, "\b \b");
        }
        return 0;
    }

    if ((uint8_t)ch == ld->term.vkill) {
        ld->edit_len = 0;
        if (ld->term.c_lflag & ECHOK) emit_echo_str(ld, "\r\n");
        return 0;
    }

    if ((uint8_t)ch == ld->term.vwerase) {
        while (ld->edit_len > 0 && ld->edit_buf[ld->edit_len - 1] == ' ') {
            ld->edit_len--;
            if (ld->term.c_lflag & ECHOE) emit_echo_str(ld, "\b \b");
        }
        while (ld->edit_len > 0 && ld->edit_buf[ld->edit_len - 1] != ' ') {
            ld->edit_len--;
            if (ld->term.c_lflag & ECHOE) emit_echo_str(ld, "\b \b");
        }
        return 0;
    }

    if (ld->edit_len + 1 < TTY_LINE_MAX) {
        ld->edit_buf[ld->edit_len++] = ch;
    }
    if (ld->term.c_lflag & ECHO) {
        if (ch == '\n' && (ld->term.c_oflag & ONLCR)) emit_echo_str(ld, "\r\n");
        else emit_echo(ld, ch);
    }
    if (ch == '\n') {
        flush_edit_buf(ld);
        return 2; /* complete line ready */
    }
    return 0;
}

int tty_ldisc_read(tty_ldisc_t *ld, char *out, uint32_t max_len) {
    if (!ld || !out || max_len == 0) return -1;
    if (ld->ready_count == 0 && ld->eof_pending) {
        ld->eof_pending = 0;
        return 0;
    }
    uint32_t n = 0;
    while (n < max_len && ld->ready_count > 0) {
        out[n++] = ld->ready_buf[ld->ready_head];
        ld->ready_head = (ld->ready_head + 1u) % TTY_OUT_MAX;
        ld->ready_count--;
    }
    return (int)n;
}

int tty_ldisc_drain_echo(tty_ldisc_t *ld, char *out, uint32_t max_len) {
    if (!ld || !out) return 0;
    uint32_t n = (ld->echo_len < max_len) ? ld->echo_len : max_len;
    for (uint32_t i = 0; i < n; i++) out[i] = ld->echo_buf[i];
    if (n < ld->echo_len) {
        uint32_t rem = ld->echo_len - n;
        for (uint32_t i = 0; i < rem; i++) ld->echo_buf[i] = ld->echo_buf[n + i];
        ld->echo_len = rem;
    } else {
        ld->echo_len = 0;
    }
    return (int)n;
}

int tty_ldisc_take_signal(tty_ldisc_t *ld) {
    if (!ld) return 0;
    int s = ld->pending_sig;
    ld->pending_sig = 0;
    return s;
}
