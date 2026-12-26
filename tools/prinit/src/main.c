#include "prinit_banner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prinit.h"

static void usage(void) {
    printf("prinit %s - ProOS Init & Service Manager\n"
           "usage:\n"
           "  prinit boot [conf] [--runlevel=N]\n"
           "  prinit status [conf]\n"
           "  prinit start <service> [conf]\n"
           "  prinit restart <service> [conf]\n"
           "  prinit enable <service> [conf]\n"
           "  prinit disable <service> [conf]\n"
           "  prinit check [conf]\n"
           "  prinit logs [lines] [logfile]\n"
           "  prinit init-config [conf]\n",
           PRINIT_VERSION);
}

int main(int argc, char **argv) {
    prinit_print_welcome();

    pr_log_init(DEFAULT_LOG);
    if (argc < 2) { usage(); return 0; }
    const char *cmd = argv[1];
    const char *conf = DEFAULT_CONF;
    int rl = 3;

    for (int i = 2; i < argc; i++) {
        if (strncmp(argv[i], "--runlevel=", 11) == 0) rl = atoi(argv[i] + 11);
    }

    if (strcmp(cmd, "--version") == 0 || strcmp(cmd, "-V") == 0) { printf("prinit %s\n", PRINIT_VERSION); return 0; }
    if (strcmp(cmd, "--help") == 0 || strcmp(cmd, "-h") == 0) { usage(); return 0; }
    if (strcmp(cmd, "init-config") == 0) return pr_write_default_config((argc > 2) ? argv[2] : conf);
    if (strcmp(cmd, "check") == 0) return pr_validate_config((argc > 2) ? argv[2] : conf);
    if (strcmp(cmd, "logs") == 0) {
        int n = (argc > 2) ? atoi(argv[2]) : 25;
        pr_log_tail((argc > 3) ? argv[3] : DEFAULT_LOG, n > 0 ? n : 25);
        return 0;
    }
    if (strcmp(cmd, "boot") == 0) {
        if (argc > 2 && argv[2][0] != '-') conf = argv[2];
        return pr_boot(conf, rl);
    }
    if (strcmp(cmd, "status") == 0) {
        if (pr_load_config((argc > 2) ? argv[2] : conf) != 0) return 1;
        pr_print_status();
        return 0;
    }
    if ((strcmp(cmd, "start") == 0 || strcmp(cmd, "restart") == 0 ||
         strcmp(cmd, "enable") == 0 || strcmp(cmd, "disable") == 0) && argc > 2) {
        if (argc > 3) conf = argv[3];
        if (pr_load_config(conf) != 0) return 1;
        Service *s = pr_find_service(argv[2]);
        if (!s) { fprintf(stderr, "prinit: unknown service '%s'\n", argv[2]); return 1; }
        if (strcmp(cmd, "start") == 0) return pr_start_service(s);
        if (strcmp(cmd, "restart") == 0) return pr_restart_service(s);
        s->enabled = (strcmp(cmd, "enable") == 0) ? 1 : 0;
        if (pr_save_config(conf) != 0) return 1;
        printf("prinit: service '%s' %s\n", s->name, s->enabled ? "enabled" : "disabled");
        return 0;
    }
    usage();
    return 1;
}
