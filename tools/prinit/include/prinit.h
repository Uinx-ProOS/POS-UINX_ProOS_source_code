#ifndef PRINIT_H
#define PRINIT_H

#include <sys/types.h>

#define PRINIT_VERSION "0.2.0"
#define MAX_SVCS       64
#define MAX_DEPS       8
#define DEFAULT_CONF   "tools/prinit/prinit.conf"
#define DEFAULT_LOG    "/tmp/prinit.log"

typedef enum {
    SVC_STOPPED = 0,
    SVC_STARTING,
    SVC_RUNNING,
    SVC_STOPPING,
    SVC_FAILED
} SvcState;

typedef struct {
    char name[64];
    char desc[128];
    char cmd[256];
    char workdir[256];
    char pidfile[256];
    char after[MAX_DEPS][64];
    int dep_count;
    int enabled;
    int restart;
    int max_restarts;
    int restart_count;
    int runlevel;
    pid_t pid;
    SvcState state;
    int last_exit_code;
} Service;

extern Service pr_svcs[MAX_SVCS];
extern int pr_nsvcs;
extern volatile int pr_shutdown_req;
extern volatile int pr_reload_req;

/* log.c */
void pr_log_init(const char *path);
void pr_log(const char *level, const char *fmt, ...);
void pr_log_tail(const char *path, int lines);

/* signals.c */
void pr_setup_signals(void);

/* config.c */
char *pr_trim(char *s);
int pr_load_config(const char *path);
int pr_save_config(const char *path);
int pr_write_default_config(const char *path);
int pr_validate_config(const char *path);
Service *pr_find_service(const char *name);

/* service.c */
const char *pr_state_str(SvcState st);
int pr_start_service(Service *s);
int pr_stop_service(Service *s, int timeout_sec);
int pr_restart_service(Service *s);
int pr_boot(const char *conf_path, int target_runlevel);
void pr_shutdown_all(void);
void pr_print_status(void);

#endif
