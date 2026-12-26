#ifndef PROOS_PIPE64_H
#define PROOS_PIPE64_H

#include <stdint.h>

#define PIPE_BUF_SIZE 4096u
#define PIPE_MAX      16

#define SIG_MAX       32
#define SIGHUP        1
#define SIGINT        2
#define SIGQUIT       3
#define SIGKILL       9
#define SIGSEGV       11
#define SIGPIPE       13
#define SIGTERM       15
#define SIGCHLD       17

typedef void (*sig_handler_t)(int sig);

typedef struct {
    uint8_t  buf[PIPE_BUF_SIZE];
    uint32_t head;
    uint32_t tail;
    uint32_t count;
    int      readers;
    int      writers;
    int      used;
} pipe64_t;

typedef struct {
    uint32_t      pending;
    uint32_t      blocked;
    sig_handler_t handlers[SIG_MAX];
} sigstate_t;

void pipe64_init(void);
int  pipe64_create(int *out_pipe_id);
int  pipe64_write(int pipe_id, const void *data, uint32_t len);
int  pipe64_read(int pipe_id, void *out, uint32_t max_len);
void pipe64_close_read(int pipe_id);
void pipe64_close_write(int pipe_id);

void sigstate_init(sigstate_t *st);
int  sig_send(sigstate_t *st, int sig);
int  sig_pop_pending(sigstate_t *st);

#endif
