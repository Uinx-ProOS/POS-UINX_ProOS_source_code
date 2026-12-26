/* ProOS Interactive Shell (psh) - 64-bit Userland */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/utsname.h>
#include <dirent.h>

#define PSH_MAX_LINE 1024
#define PSH_MAX_ARGS 64

static int split_args(char *line, char **argv, int max_args) {
    int argc = 0;
    char *sp = NULL;
    for (char *tok = strtok_r(line, " \t\r\n", &sp); tok && argc < max_args - 1; tok = strtok_r(NULL, " \t\r\n", &sp)) {
        argv[argc++] = tok;
    }
    argv[argc] = NULL;
    return argc;
}

static int run_builtin(int argc, char **argv) {
    if (argc == 0) return 1;
    if (strcmp(argv[0], "exit") == 0) exit(argc > 1 ? atoi(argv[1]) : 0);
    if (strcmp(argv[0], "help") == 0) {
        puts("psh built-ins: help cd pwd echo clear uname pid ls exit");
        return 1;
    }
    if (strcmp(argv[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))) puts(cwd);
        return 1;
    }
    if (strcmp(argv[0], "cd") == 0) {
        const char *dir = (argc > 1) ? argv[1] : getenv("HOME");
        if (!dir) dir = "/";
        if (chdir(dir) != 0) perror("cd");
        return 1;
    }
    if (strcmp(argv[0], "echo") == 0) {
        for (int i = 1; i < argc; i++) printf("%s%s", i > 1 ? " " : "", argv[i]);
        putchar('\n');
        return 1;
    }
    if (strcmp(argv[0], "clear") == 0) {
        printf("\033[2J\033[H");
        fflush(stdout);
        return 1;
    }
    if (strcmp(argv[0], "pid") == 0) {
        printf("%d\n", (int)getpid());
        return 1;
    }
    if (strcmp(argv[0], "uname") == 0) {
        struct utsname u;
        if (uname(&u) == 0) printf("ProOS (Proel x86_64) %s %s\n", u.release, u.machine);
        else puts("ProOS (Proel x86_64)");
        return 1;
    }
    if (strcmp(argv[0], "ls") == 0) {
        const char *path = (argc > 1) ? argv[1] : ".";
        DIR *d = opendir(path);
        if (!d) { perror("ls"); return 1; }
        struct dirent *e;
        while ((e = readdir(d)) != NULL) {
            if (e->d_name[0] != '.') printf("%s  ", e->d_name);
        }
        putchar('\n');
        closedir(d);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            puts("GNU bash compatible psh (ProOS Shell) 0.4.0-gnu");
            puts("Usage: psh [--help] [--version] [-c command]");
            return 0;
        }
        if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-V") == 0) {
            puts("psh (ProOS GNU-Compatible Shell) 0.4.0-gnu");
            return 0;
        }
    }
    char line[PSH_MAX_LINE];
    char *args[PSH_MAX_ARGS];

    if (argc >= 3 && strcmp(argv[1], "-c") == 0) {
        snprintf(line, sizeof(line), "%s", argv[2]);
        int n = split_args(line, args, PSH_MAX_ARGS);
        if (!run_builtin(n, args) && n > 0) {
            execvp(args[0], args);
            perror(args[0]);
            return 127;
        }
        return 0;
    }

    puts("ProOS Shell (psh) 0.2.0-x64 — type 'help' for built-ins.");
    for (;;) {
        char cwd[512] = "";
        if (!getcwd(cwd, sizeof(cwd))) snprintf(cwd, sizeof(cwd), "?");
        printf("proos:%s$ ", cwd);
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) break;
        int n = split_args(line, args, PSH_MAX_ARGS);
        if (n == 0 || run_builtin(n, args)) continue;
        pid_t p = fork();
        if (p == 0) {
            execvp(args[0], args);
            fprintf(stderr, "psh: %s: command not found\n", args[0]);
            _exit(127);
        } else if (p > 0) {
            int st = 0;
            waitpid(p, &st, 0);
        } else {
            perror("fork");
        }
    }
    return 0;
}
