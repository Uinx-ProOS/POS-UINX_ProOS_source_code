#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "prinit.h"

Service pr_svcs[MAX_SVCS];
int pr_nsvcs = 0;

char *pr_trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    return s;
}

int pr_write_default_config(const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) { fprintf(stderr, "prinit: cannot write '%s'\n", path); return 1; }
    fprintf(f,
        "# ProOS Init Configuration (prinit v%s)\n"
        "[banner]\n"
        "desc=Print ProOS boot banner\n"
        "cmd=echo [banner] Welcome to ProOS userspace\n"
        "enabled=1\n"
        "restart=0\n"
        "runlevel=3\n\n"
        "[syslog]\n"
        "desc=System event logger daemon\n"
        "cmd=echo [syslog] logger online && sleep 1\n"
        "enabled=1\n"
        "restart=0\n"
        "max_restarts=3\n"
        "after=banner\n"
        "runlevel=3\n\n"
        "[shell]\n"
        "desc=Interactive ProOS console shell\n"
        "cmd=/bin/sh\n"
        "enabled=0\n"
        "restart=1\n"
        "max_restarts=5\n"
        "after=syslog\n"
        "runlevel=3\n",
        PRINIT_VERSION);
    fclose(f);
    pr_log("INFO", "wrote default config to %s", path);
    return 0;
}

static Service *new_service(const char *name) {
    if (pr_nsvcs >= MAX_SVCS) return NULL;
    Service *sv = &pr_svcs[pr_nsvcs++];
    memset(sv, 0, sizeof(*sv));
    snprintf(sv->name, sizeof(sv->name), "%s", name);
    sv->pid = -1;
    sv->runlevel = 3;
    sv->max_restarts = 3;
    sv->state = SVC_STOPPED;
    return sv;
}

int pr_load_config(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "prinit: cannot open config '%s'\n", path); return 1; }
    pr_nsvcs = 0;
    Service *cur = NULL;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char *s = pr_trim(line);
        if (*s == '\0' || *s == '#') continue;
        if (s[0] == '[') {
            char *end = strchr(s, ']');
            if (!end) continue;
            *end = '\0';
            cur = new_service(pr_trim(s + 1));
            continue;
        }
        /* Legacy pipe format support: name|enabled|restart|cmd */
        if (strchr(s, '|') && !strchr(s, '=')) {
            char *sp = NULL; char *name = strtok_r(s, "|", &sp), *en = strtok_r(NULL, "|", &sp), *rst = strtok_r(NULL, "|", &sp), *cmd = strtok_r(NULL, "", &sp);
            if (name && en && rst && cmd) {
                Service *sv = new_service(pr_trim(name));
                if (sv) {
                    sv->enabled = atoi(pr_trim(en)) ? 1 : 0;
                    sv->restart = atoi(pr_trim(rst)) ? 1 : 0;
                    snprintf(sv->cmd, sizeof(sv->cmd), "%s", pr_trim(cmd));
                }
            }
            continue;
        }
        if (!cur) continue;
        char *eq = strchr(s, '=');
        if (!eq) continue;
        *eq = '\0';
        char *k = pr_trim(s), *v = pr_trim(eq + 1);
        if (strcmp(k, "desc") == 0) snprintf(cur->desc, sizeof(cur->desc), "%s", v);
        else if (strcmp(k, "cmd") == 0) snprintf(cur->cmd, sizeof(cur->cmd), "%s", v);
        else if (strcmp(k, "workdir") == 0) snprintf(cur->workdir, sizeof(cur->workdir), "%s", v);
        else if (strcmp(k, "pidfile") == 0) snprintf(cur->pidfile, sizeof(cur->pidfile), "%s", v);
        else if (strcmp(k, "enabled") == 0) cur->enabled = atoi(v) ? 1 : 0;
        else if (strcmp(k, "restart") == 0) cur->restart = atoi(v) ? 1 : 0;
        else if (strcmp(k, "max_restarts") == 0) cur->max_restarts = atoi(v);
        else if (strcmp(k, "runlevel") == 0) cur->runlevel = atoi(v);
        else if (strcmp(k, "after") == 0) {
            char copy[256]; snprintf(copy, sizeof(copy), "%s", v);
            char *sp2 = NULL; for (char *tok = strtok_r(copy, ", ", &sp2); tok && cur->dep_count < MAX_DEPS; tok = strtok_r(NULL, ", ", &sp2))
                snprintf(cur->after[cur->dep_count++], 64, "%s", tok);
        }
    }
    fclose(f);
    return 0;
}

int pr_save_config(const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) { fprintf(stderr, "prinit: cannot save '%s'\n", path); return 1; }
    fprintf(f, "# ProOS Init Configuration (prinit v%s)\n", PRINIT_VERSION);
    for (int i = 0; i < pr_nsvcs; i++) {
        Service *s = &pr_svcs[i];
        fprintf(f, "\n[%s]\n", s->name);
        if (s->desc[0]) fprintf(f, "desc=%s\n", s->desc);
        fprintf(f, "cmd=%s\n", s->cmd);
        if (s->workdir[0]) fprintf(f, "workdir=%s\n", s->workdir);
        if (s->pidfile[0]) fprintf(f, "pidfile=%s\n", s->pidfile);
        fprintf(f, "enabled=%d\nrestart=%d\nmax_restarts=%d\nrunlevel=%d\n",
                s->enabled, s->restart, s->max_restarts, s->runlevel);
        if (s->dep_count > 0) {
            fprintf(f, "after=");
            for (int d = 0; d < s->dep_count; d++) fprintf(f, "%s%s", d ? "," : "", s->after[d]);
            fprintf(f, "\n");
        }
    }
    fclose(f);
    return 0;
}

int pr_validate_config(const char *path) {
    if (pr_load_config(path) != 0) return 1;
    int errs = 0;
    for (int i = 0; i < pr_nsvcs; i++) {
        Service *s = &pr_svcs[i];
        if (!s->cmd[0]) { fprintf(stderr, "error: service '%s' has empty cmd\n", s->name); errs++; }
        for (int d = 0; d < s->dep_count; d++) {
            if (!pr_find_service(s->after[d])) {
                fprintf(stderr, "error: service '%s' depends on unknown service '%s'\n", s->name, s->after[d]);
                errs++;
            }
        }
    }
    printf("prinit: config '%s' checked (%d services, %d error(s))\n", path, pr_nsvcs, errs);
    return errs ? 1 : 0;
}

Service *pr_find_service(const char *name) {
    for (int i = 0; i < pr_nsvcs; i++)
        if (strcmp(pr_svcs[i].name, name) == 0) return &pr_svcs[i];
    return NULL;
}
