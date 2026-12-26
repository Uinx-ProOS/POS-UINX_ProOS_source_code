#include <signal.h>
#include <stddef.h>
#include "prinit.h"

volatile int pr_shutdown_req = 0;
volatile int pr_reload_req = 0;

static void on_term(int sig) {
    (void)sig;
    pr_shutdown_req = 1;
}

static void on_hup(int sig) {
    (void)sig;
    pr_reload_req = 1;
}

void pr_setup_signals(void) {
    struct sigaction sa;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = on_term;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    sa.sa_handler = on_hup;
    sigaction(SIGHUP, &sa, NULL);
}
