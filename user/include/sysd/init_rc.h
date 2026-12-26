#ifndef PROOS_SYSD_INIT_RC_H
#define PROOS_SYSD_INIT_RC_H

#define INIT_MAX_UNITS 24

typedef enum { SVC_STOPPED = 0, SVC_RUNNING, SVC_FAILED } svc_state_t;

typedef struct {
    int         used;
    char        name[24];
    int         dep_idx; /* -1 if none */
    svc_state_t state;
} init_unit_t;

typedef struct {
    init_unit_t units[INIT_MAX_UNITS];
    int         count;
} init_rc_t;

void init_rc_init(init_rc_t *rc);
int  init_rc_register(init_rc_t *rc, const char *name, int dep_idx);
int  init_rc_start(init_rc_t *rc, int idx);
int  init_rc_running_count(const init_rc_t *rc);

#endif
