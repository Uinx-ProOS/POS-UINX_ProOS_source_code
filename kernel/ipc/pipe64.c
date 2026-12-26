#include "ipc/pipe64.h"

static pipe64_t g_pipes[PIPE_MAX];

void pipe64_init(void) {
    uint8_t *p = (uint8_t *)g_pipes;
    for (uint32_t i = 0; i < (uint32_t)sizeof(g_pipes); i++) p[i] = 0;
}

int pipe64_create(int *out_pipe_id) {
    if (!out_pipe_id) return -1;
    for (int i = 0; i < PIPE_MAX; i++) {
        if (!g_pipes[i].used) {
            g_pipes[i].used = 1;
            g_pipes[i].head = 0;
            g_pipes[i].tail = 0;
            g_pipes[i].count = 0;
            g_pipes[i].readers = 1;
            g_pipes[i].writers = 1;
            *out_pipe_id = i;
            return 0;
        }
    }
    return -2;
}

int pipe64_write(int pipe_id, const void *data, uint32_t len) {
    if (pipe_id < 0 || pipe_id >= PIPE_MAX || !g_pipes[pipe_id].used || !data) return -1;
    pipe64_t *p = &g_pipes[pipe_id];
    if (p->readers <= 0) return -SIGPIPE;
    const uint8_t *src = (const uint8_t *)data;
    uint32_t n = 0;
    while (n < len && p->count < PIPE_BUF_SIZE) {
        p->buf[p->tail] = src[n++];
        p->tail = (p->tail + 1u) % PIPE_BUF_SIZE;
        p->count++;
    }
    return (int)n;
}

int pipe64_read(int pipe_id, void *out, uint32_t max_len) {
    if (pipe_id < 0 || pipe_id >= PIPE_MAX || !g_pipes[pipe_id].used || !out) return -1;
    pipe64_t *p = &g_pipes[pipe_id];
    uint8_t *dst = (uint8_t *)out;
    uint32_t n = 0;
    while (n < max_len && p->count > 0) {
        dst[n++] = p->buf[p->head];
        p->head = (p->head + 1u) % PIPE_BUF_SIZE;
        p->count--;
    }
    return (int)n;
}

void pipe64_close_read(int pipe_id) {
    if (pipe_id < 0 || pipe_id >= PIPE_MAX || !g_pipes[pipe_id].used) return;
    if (g_pipes[pipe_id].readers > 0) g_pipes[pipe_id].readers--;
    if (g_pipes[pipe_id].readers == 0 && g_pipes[pipe_id].writers == 0) g_pipes[pipe_id].used = 0;
}

void pipe64_close_write(int pipe_id) {
    if (pipe_id < 0 || pipe_id >= PIPE_MAX || !g_pipes[pipe_id].used) return;
    if (g_pipes[pipe_id].writers > 0) g_pipes[pipe_id].writers--;
    if (g_pipes[pipe_id].readers == 0 && g_pipes[pipe_id].writers == 0) g_pipes[pipe_id].used = 0;
}

void sigstate_init(sigstate_t *st) {
    if (!st) return;
    st->pending = 0;
    st->blocked = 0;
    for (int i = 0; i < SIG_MAX; i++) st->handlers[i] = 0;
}

int sig_send(sigstate_t *st, int sig) {
    if (!st || sig <= 0 || sig >= SIG_MAX) return -1;
    st->pending |= (1u << (uint32_t)sig);
    return 0;
}

int sig_pop_pending(sigstate_t *st) {
    if (!st) return 0;
    uint32_t deliverable = st->pending & ~st->blocked;
    if (st->pending & (1u << SIGKILL)) deliverable |= (1u << SIGKILL);
    if (!deliverable) return 0;
    for (int s = 1; s < SIG_MAX; s++) {
        if (deliverable & (1u << (uint32_t)s)) {
            st->pending &= ~(1u << (uint32_t)s);
            return s;
        }
    }
    return 0;
}
