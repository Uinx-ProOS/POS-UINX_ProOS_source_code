#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "prinit.h"

const char *pr_state_str(SvcState st) {
    switch (st) {
        case SVC_STARTING: return "STARTING";
        case SVC_RUNNING:  return "RUNNING";
        case SVC_STOPPING: return "STOPPING";
        case SVC_FAILED:   return "FAILED";
        default:           return "STOPPED";
    }
}

static void write_pidfile(const Service *s) {
    if (!s->pidfile[0]) return;
    FILE *f = fopen(s->pidfile, "w");
    if (f) { fprintf(f, "%d\n", (int)s->pid); fclose(f); }
}

int pr_start_service(Service *s) {
    if (!s) return 1;
    if (s->state == SVC_RUNNING && s->pid > 0) return 0;
    s->state = SVC_STARTING;
    pid_t pid = fork();
    if (pid < 0) {
        s->state = SVC_FAILED;
        pr_log("ERR", "fork failed for '%s'", s->name);
        return 1;
    }
    if (pid == 0) {
        if (s->workdir[0] && chdir(s->workdir) != 0) _exit(126);
        execl("/bin/sh", "sh", "-c", s->cmd, (char *)NULL);
        _exit(127);
    }
    s->pid = pid;
    s->state = SVC_RUNNING;
    write_pidfile(s);
    pr_log("INFO", "started %-12s (pid=%d, rl=%d)", s->name, (int)pid, s->runlevel);
    return 0;
}

int pr_stop_service(Service *s, int timeout_sec) {
    if (!s || s->pid <= 0) return 0;
    s->state = SVC_STOPPING;
    kill(s->pid, SIGTERM);
    int waited = 0, st = 0;
    while (waited < timeout_sec * 10) {
        pid_t r = waitpid(s->pid, &st, WNOHANG);
        if (r == s->pid || r < 0) break;
        usleep(100000);
        waited++;
    }
    if (waited >= timeout_sec * 10) {
        pr_log("WARN", "force killing '%s' (pid=%d)", s->name, (int)s->pid);
        kill(s->pid, SIGKILL);
        waitpid(s->pid, &st, 0);
    }
    if (s->pidfile[0]) unlink(s->pidfile);
    pr_log("INFO", "stopped %-12s (pid=%d)", s->name, (int)s->pid);
    s->pid = -1;
    s->state = SVC_STOPPED;
    return 0;
}

int pr_restart_service(Service *s) {
    if (!s) return 1;
    pr_stop_service(s, 2);
    return pr_start_service(s);
}

void pr_shutdown_all(void) {
    pr_log("INFO", "shutting down all running services...");
    for (int i = pr_nsvcs - 1; i >= 0; i--) {
        if (pr_svcs[i].state == SVC_RUNNING && pr_svcs[i].pid > 0)
            pr_stop_service(&pr_svcs[i], 2);
    }
}

void pr_print_status(void) {
    printf("%-12s %-5s %-5s %-4s %-9s %-6s %s\n",
           "SERVICE", "EN", "RST", "RL", "STATE", "RESTS", "COMMAND");
    for (int i = 0; i < pr_nsvcs; i++) {
        Service *s = &pr_svcs[i];
        printf("%-12s %-5s %-5s %-4d %-9s %-6d %s\n",
               s->name, s->enabled ? "yes" : "no", s->restart ? "yes" : "no",
               s->runlevel, pr_state_str(s->state), s->restart_count, s->cmd);
    }
}

static void start_with_deps(Service *s, int visited[], int idx, int target_rl) {
    if (visited[idx] || !s->enabled || s->runlevel > target_rl) return;
    visited[idx] = 1;
    for (int d = 0; d < s->dep_count; d++) {
        Service *dep = pr_find_service(s->after[d]);
        if (dep) {
            int didx = (int)(dep - pr_svcs);
            start_with_deps(dep, visited, didx, target_rl);
        }
    }
    pr_start_service(s);
}

int pr_boot(const char *conf_path, int target_rl) {
    pr_setup_signals();
    pr_log("INFO", "ProOS Init %s booting (runlevel=%d, conf=%s)", PRINIT_VERSION, target_rl, conf_path);
    if (pr_load_config(conf_path) != 0) return 1;

    int visited[MAX_SVCS] = {0};
    for (int i = 0; i < pr_nsvcs; i++) start_with_deps(&pr_svcs[i], visited, i, target_rl);

    int status = 0;
    for (;;) {
        if (pr_shutdown_req) { pr_shutdown_all(); break; }
        if (pr_reload_req) {
            pr_reload_req = 0;
            pr_log("INFO", "reloading config from %s", conf_path);
            pr_load_config(conf_path);
        }
        pid_t pid = waitpid(-1, &status, 0);
        if (pid < 0) {
            if (errno == EINTR) continue;
            break;
        }
        for (int i = 0; i < pr_nsvcs; i++) {
            Service *s = &pr_svcs[i];
            if (s->pid != pid) continue;
            int code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
            s->last_exit_code = code;
            s->pid = -1;
            s->state = (code == 0) ? SVC_STOPPED : SVC_FAILED;
            pr_log(code == 0 ? "INFO" : "WARN", "service %-12s exited (code=%d)", s->name, code);
            if (s->restart && s->restart_count < s->max_restarts && !pr_shutdown_req) {
                s->restart_count++;
                pr_log("INFO", "respawning '%s' (%d/%d)", s->name, s->restart_count, s->max_restarts);
                pr_start_service(s);
            }
        }
    }
    pr_log("INFO", "all started services finished.");
    return 0;
}
